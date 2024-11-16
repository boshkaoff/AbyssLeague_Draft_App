#pragma once

#include <boost/asio.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/thread.hpp>
#include <boost/system/error_code.hpp>
#include <iostream>
#include <string>
#include <memory>
#include <mutex>
#include <nlohmann/json.hpp>

namespace beast = boost::beast;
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
    static void listenForMessages();
    static void handleType(const nlohmann::json& json_);
    static void handleMatchSubtype(const nlohmann::json& json_);

    static void handleEnemyPick(const nlohmann::json& json_);
    static void handleEnemyBan(const nlohmann::json& json_);

    static void sendPing();

    static bool is_websocket_connected;

    static std::string LINK_TO_SERVER;
    static std::string PORT_TO_SERVER;
    static std::string session_token;

    static net::io_context ioc;
    static std::shared_ptr<websocket::stream<tcp::socket>> ws;
    static boost::thread websocket_thread;
    static boost::thread ping_thread;
};
