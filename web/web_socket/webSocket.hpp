#pragma once

#include <iostream>
#include <string>
#include <memory>
#include <mutex>
#include <thread>

#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/thread.hpp>
#include <boost/system/error_code.hpp>

#include <nlohmann/json.hpp>

namespace beast = boost::beast;
namespace ssl = boost::asio::ssl;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = boost::asio::ip::tcp;

class WebSocketManager {
public:
    // Инициализация статического класса
    static void Init(const std::string& token);

    static void startWebSocketConnection();
    static void stopWebSocket();
    static void sendMessage(const std::string& message);
    static bool isConnected() { return is_websocket_connected; }

private:

    static bool Reconnect();
    static void StartPingThread();
    static bool WebsocketConnect();

    static void listenForMessages();
    static void handleType(const nlohmann::json& json_);
    static void handleMatchType(const nlohmann::json& json_);
    static void handleDraftSubType(const nlohmann::json& json_);

    static void handleEnemyPick(const nlohmann::json& json_);
    static void handleDraftPrepare(const nlohmann::json& json_);

    static void sendPing();

    static bool is_websocket_connected;

    static std::string LINK_TO_SERVER;
    static std::string PORT_TO_SERVER;
    static std::string session_token;

    static net::io_context ioc;
    static boost::asio::ssl::context ctx;
    static std::shared_ptr<websocket::stream<boost::asio::ssl::stream<tcp::socket>>> ws;
    static boost::thread websocket_thread;
    static std::thread ping_thread;
};
