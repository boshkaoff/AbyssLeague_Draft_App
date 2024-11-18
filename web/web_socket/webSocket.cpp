#include "webSocket.hpp"

#include "../../core/script_manager/scriptManager.hpp"

#ifdef DEBUG_MY_OWN
const std::string LINK_TO_SERVER_CONST = "31.129.43.202";
#else
const std::string LINK_TO_SERVER_CONST = "31.129.43.202";
#endif DEBUG_MY_OWN
const std::string PORT_TO_SERVER_CONST = "80";

// Статические переменные
bool WebSocketManager::is_websocket_connected = false;
std::string WebSocketManager::LINK_TO_SERVER;
std::string WebSocketManager::PORT_TO_SERVER;
std::string WebSocketManager::session_token;
net::io_context WebSocketManager::ioc;
std::shared_ptr<websocket::stream<tcp::socket>> WebSocketManager::ws;
boost::thread WebSocketManager::websocket_thread;
boost::thread WebSocketManager::ping_thread;

void WebSocketManager::Init(const std::string& token) {
    std::cout << "Initing websocket" << std::endl;
    WebSocketManager::LINK_TO_SERVER = LINK_TO_SERVER;
    WebSocketManager::PORT_TO_SERVER = PORT_TO_SERVER;
    session_token = token;
    ws = std::make_shared<websocket::stream<tcp::socket>>(ioc);
}

void WebSocketManager::startWebSocketConnection() {
    try {
        std::cout << "Starting WebSocket connection\n";
        tcp::resolver resolver(ioc);

        std::cout << "Link to server cnst " << LINK_TO_SERVER_CONST << std::endl << "Link to PORT cnst " << PORT_TO_SERVER_CONST << std::endl;
        std::cout << "Link to server " << LINK_TO_SERVER << std::endl << "Link to PORT " << PORT_TO_SERVER << std::endl;
        auto const results = resolver.resolve(LINK_TO_SERVER_CONST, PORT_TO_SERVER_CONST);
        if (results.empty()) {
            std::cerr << "Error: no results from resolver\n";
            return;
        }

        boost::system::error_code ec;
        auto ep = net::connect(ws->next_layer(), results, ec);
        if (ec) {
            std::cerr << "Connection failed: " << ec.message() << std::endl;
            return;
        }

        std::cout << "TCP connection established\n";

        std::cout << "Token for websocket: " << session_token << std::endl;
        std::string token = session_token;
        ws->set_option(websocket::stream_base::decorator([token](websocket::request_type& req) {
            req.set(beast::http::field::authorization, token);
            }));


        ws->handshake(LINK_TO_SERVER_CONST, "/websocket/draft", ec);
        if (ec) {
            std::cerr << "Handshake failed: " << ec.message() << std::endl;
            return;
        }

        std::cout << "WebSocket handshake complete\n";
        is_websocket_connected = true;

        websocket_thread = boost::thread([]() {
            WebSocketManager::listenForMessages();
            });

        ping_thread = boost::thread([]() {
            int ping_counter = 0;
            while (WebSocketManager::is_websocket_connected) {
                std::this_thread::sleep_for(std::chrono::seconds(5));
                ping_counter++;
                if (ping_counter >= 10) {
                    WebSocketManager::sendPing();
                    std::cout << "Pinged server\n";
                    ping_counter = 0;
                }
            }
            });

        websocket_thread.detach();
        ping_thread.detach();
    }
    catch (const std::exception& e) {
        std::cerr << "Error in WebSocket: " << e.what() << std::endl;
    }
}

void WebSocketManager::stopWebSocket() {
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

void WebSocketManager::listenForMessages() {
    beast::flat_buffer buffer;
    boost::system::error_code ec;

    while (true) {

        ws->read(buffer, ec);

        if (ec == websocket::error::closed) {
            std::cout << "WebSocket closed by peer\n";
            is_websocket_connected = false;
            break;
        }
        else if (ec) {
            std::cerr << "WebSocket error: " << ec.message() << "\n";
            is_websocket_connected = false;
            break;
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
        handleMatchSubtype(json_);
    }
    else {
        std::cout << "There is no type\nReceived message from server: " << json_.dump() << "\n";
    }
}

void WebSocketManager::handleMatchSubtype(const nlohmann::json& json_) {
    if (json_["subtype"] == "draft") {
        handleEnemyPick(json_);
        std::cout << "Handling opponent pick" << json_["character"].get<std::string>() << std::endl;
    }
    else if (json_["subtype"] == "banned_character") {
        handleEnemyBan(json_);
    }
    else {
        std::cout << "There is no message\nReceived message from server: " << json_.dump() << "\n";
    }
}

void WebSocketManager::handleEnemyPick(const nlohmann::json& json_)
{
    ScriptManager::EnemyPick(json_["character"].get<std::string>());
}

void WebSocketManager::handleEnemyBan(const nlohmann::json& json_)
{
    ScriptManager::EnemyPick(json_["character"].get<std::string>());
}

