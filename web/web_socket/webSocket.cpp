#include "webSocket.hpp"

#include <boost/beast/core.hpp>
#include <boost/beast/ssl.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/version.hpp>
#include <boost/beast.hpp>

#include "../../core/script_manager/scriptManager.hpp"
#include "../../core/data_manager/dataManager.hpp"

#include "../../gui/handler/ui_refresh.hpp"

#include "../../core/logs/logs.h"

#include "../include/endpoints.h"

#ifdef DEBUG_MY_OWN
const std::string LINK_TO_SERVER_CONST = "api.abyssleague.cc";
#else
const std::string LINK_TO_SERVER_CONST = "api.abyssleague.cc";
#endif DEBUG_MY_OWN
const std::string PORT_TO_SERVER_CONST = "443";

// Статические переменные
bool WebSocketManager::is_websocket_connected = false;
std::string WebSocketManager::LINK_TO_SERVER;
std::string WebSocketManager::PORT_TO_SERVER;
std::string WebSocketManager::session_token;

boost::asio::ssl::context WebSocketManager::ctx = boost::asio::ssl::context(boost::asio::ssl::context::tlsv12_client);
net::io_context WebSocketManager::ioc;
std::shared_ptr<websocket::stream<boost::asio::ssl::stream<tcp::socket>>> WebSocketManager::ws;

boost::thread WebSocketManager::websocket_thread;
std::thread WebSocketManager::ping_thread;

void WebSocketManager::Init(const std::string& token)
{

    std::cout << "Initing websocket" << std::endl;
    WebSocketManager::LINK_TO_SERVER = LINK_TO_SERVER;
    WebSocketManager::PORT_TO_SERVER = PORT_TO_SERVER;
    session_token = token;
    ctx.set_verify_mode(boost::asio::ssl::verify_none);

    ws = std::make_shared<websocket::stream<boost::asio::ssl::stream<tcp::socket>>>(ioc, ctx);

}

void WebSocketManager::startWebSocketConnection() {
    try {

        if (!WebsocketConnect()) {
            LOG_ERROR("Failed to establish WebSocket connection");
            return;
        }

        websocket_thread = boost::thread([]() {
            WebSocketManager::listenForMessages();
            });

        websocket_thread.detach();

        StartPingThread();
    }
    catch (const std::exception& e) {
        std::cerr << "Error in WebSocket: " << e.what() << std::endl;
    }
}

void WebSocketManager::stopWebSocket()
{

    is_websocket_connected = false;

    if (ws && ws->is_open()) {
        boost::system::error_code ec;
        ws->close(websocket::close_code::normal, ec);
        if (ec) {
            std::cerr << "Error closing WebSocket: " << ec.message() << std::endl;
        }
        std::cout << "WebSocket connection closed\n";
    }

}

void WebSocketManager::sendMessage(const std::string& message) {
    if (!ws || !ws->is_open()) {
        std::cerr << "WebSocket is not open\n";
        return;
    }

    boost::system::error_code ec;
    ws->write(net::buffer(message), ec);
    if (ec) {
        std::cerr << "Error sending message: " << ec.message() << std::endl;
        return;
    }

    std::cout << "Message sent: " << message << std::endl;
}

void WebSocketManager::sendPing() {
    boost::system::error_code ec;
    ws->ping({}, ec);  // Отправляем пинг
    if (ec) {
        std::cerr << "Ping error: " << ec.message() << std::endl;
    }
    else {
        std::cout << "Ping sent successfully\n";
    }
}

bool WebSocketManager::Reconnect()
{
    int max_attempts = 5;
    int attempt = 0;

    while (attempt < max_attempts) {

        stopWebSocket();

        ws.reset();
        ws = std::make_shared<websocket::stream<boost::asio::ssl::stream<tcp::socket>>>(ioc, ctx);

        attempt++;
        LOG_INFO(std::string("Reconnect attempt ") << attempt << std::string(" of ") << max_attempts);
        try {
            WebsocketConnect();
            if (is_websocket_connected) {
                LOG_INFO("Reconnected successfully");
                StartPingThread();
                return true;
            }
        }
        catch (const std::exception& e) {
            LOG_ERROR("Reconnect attempt failed: " << e.what());
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return false;
}

void WebSocketManager::StartPingThread()
{
    if (ping_thread.joinable())
    {
        ping_thread.join();
        ping_thread = std::thread();
    }

    ping_thread = std::thread([]()
        {
            int ping_counter = 0;
            while (WebSocketManager::is_websocket_connected)
            {
                std::this_thread::sleep_for(std::chrono::seconds(5));
                ping_counter++;
                if (ping_counter >= 10)
                {
                    WebSocketManager::sendPing();
                    std::cout << "Pinged server\n";
                    ping_counter = 0;
                }
            }
        });

    ping_thread.detach();
}

bool WebSocketManager::WebsocketConnect()
{
    try {

        tcp::resolver resolver(ioc);
        auto const results = resolver.resolve(LINK_TO_SERVER_CONST, PORT_TO_SERVER_CONST);
        if (results.empty()) {
            std::cerr << "Error: no results from resolver\n";
            return false;
        }

        boost::system::error_code ec;
        // Установка TCP соединения
        auto ep = boost::asio::connect(ws->next_layer().next_layer(), results, ec);
        if (ec) {
            std::cerr << "Connection failed: " << ec.message() << std::endl;
            return false;
        }

        std::cout << "TCP connection established\n";

        // Выполнение SSL handshake
        ws->next_layer().handshake(boost::asio::ssl::stream_base::client, ec);
        if (ec) {
            std::cerr << "SSL handshake failed: " << ec.message() << std::endl;
            return false;
        }

        std::cout << "SSL handshake complete\n";

        // Установка токена авторизации
        std::cout << "Token for websocket: " << session_token << std::endl;
        std::string token = session_token;
        ws->set_option(websocket::stream_base::decorator([token](websocket::request_type& req) {
            req.set(beast::http::field::authorization, token);
            }));

        // Выполнение WebSocket handshake
        ws->handshake(LINK_TO_SERVER_CONST, ENDPOINT_WEBSOCKET_CONNECT, ec);
        if (ec) {
            std::cerr << "WebSocket handshake failed: " << ec.message() << std::endl;
            return false;
        }

        std::cout << "WebSocket handshake complete\n";
        is_websocket_connected = true;

        return true;
    }
    catch (const std::exception& e) {
        std::cerr << "Error in WebSocket: " << e.what() << std::endl;
        return false;
    }
}

void WebSocketManager::listenForMessages() {
    beast::flat_buffer buffer;
    boost::system::error_code ec;

    while (true) {

        ws->read(buffer, ec);

        if (ec == websocket::error::closed) {
            LOG_ERROR("WebSocket closed by peer. Attempting to reconnect...");
            is_websocket_connected = false;
            if (!Reconnect()) {
                LOG_ERROR("Failed to reconnect. Exiting listener");
                std::exit(0);
                break;
            }
            continue;
        }
        else if (ec) {
            LOG_ERROR(std::string("WebSocket error: ") + ec.message());
            is_websocket_connected = false;
            if (!Reconnect()) {
                LOG_ERROR("Failed to reconnect. Exiting listener");
                std::exit(0);
                break;
            }
            continue;
        }

        // Преобразование буфера в строку
        auto response = std::string(boost::asio::buffer_cast<const char*>(buffer.data()), buffer.size());
        std::cout << "Received: " << response << std::endl;

        try {
            auto response_json = nlohmann::json::parse(response);
            handleType(response_json);
        }
        catch (const nlohmann::json::exception& e) {
            std::cerr << "JSON parsing error: " << e.what() << std::endl;
        }

        buffer.consume(buffer.size());
        std::this_thread::sleep_for(std::chrono::seconds(1)); // Ожидание 30 секунд перед следующей операцией
    }
}

void WebSocketManager::handleType(const nlohmann::json& json_)
{
    if (json_["type"] == "match") {
        handleMatchType(json_);
    }
    else {
        std::cout << "There is no type\nReceived message from server: " << json_.dump() << "\n";
    }
}

void WebSocketManager::handleMatchType(const nlohmann::json& json_) {
    if (json_["subtype"] == "draft") {
        handleDraftSubType(json_);
    }
    else if (json_["subtype"] == "banned_character") {
        handleEnemyPick(json_);
    }
    else {
        std::cout << "There is no message\nReceived message from server: " << json_.dump() << "\n";
    }
}

void WebSocketManager::handleDraftSubType(const nlohmann::json& json_)
{
    if (json_["message"] == "draft prepared") {
        handleDraftPrepare(json_);
    }
    else if (json_["message"] == "opponent picked character") {
        handleEnemyPick(json_);
    }
    else {
        std::cout << "There is no message\nReceived message from server: " << json_.dump() << "\n";
    }
}

void WebSocketManager::handleEnemyPick(const nlohmann::json& json_)
{
    ScriptManager::EnemyPick(json_["character"].get<std::string>());
}

void WebSocketManager::handleDraftPrepare(const nlohmann::json& json_)
{
    RefreshUI::RefreshPanel(al_id_panel::MAIN_PANEL, al_id::MAIN_PANEL_DRAFT_PREPARED);
}
