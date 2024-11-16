#pragma once

#include <string>
#include <vector>
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>

#ifdef DEBUG_MY_OWN
const std::string LINK_TO_SERVER = "31.129.43.202";
#else
const std::string LINK_TO_SERVER = "31.129.43.202";
#endif DEBUG_MY_OWN
const std::string PORT_TO_SERVER = "80";

class ServerCommunicator {
public:
    ServerCommunicator();
    bool connectToServer(const std::string& address, int port);
    void sendRequest(const std::string& request);
    std::string receiveResponse();
    void send_secure_request(const std::string& host, const std::string& port, const std::string& target, const std::string& body);  // Новый метод
    std::string send_post_request(const std::string& server, const std::string& port,
        const std::string& target, const std::string& body
    );
    std::string send_post_request_with_token(const std::string& server,
        const std::string& port, const std::string& target,
        const std::string& body, const std::string& token
    );
    std::string send_get_request_with_token(const std::string& server,
        const std::string& port,
        const std::string& target,
        const std::string& token
    );

    std::string send_post_request_with_file(const std::string& server, 
        const std::string& port, 
        const std::string& target, 
        const std::vector<char>& file_data, 
        const std::string& token, 
        const std::string& file_name
    );

    std::vector<char> send_get_request_with_content_type(const std::string& server,
        const std::string& port, 
        const std::string& target, 
        const std::string& token,
        const std::string& content_type
    );

    std::vector<std::vector<char>> parseMultipartData(const std::vector<char>& data);

private:
    boost::asio::io_context io_context;
    boost::asio::ip::tcp::socket socket;
    boost::asio::ssl::context ssl_context;  // SSL контекст для безопасного соединения
};
