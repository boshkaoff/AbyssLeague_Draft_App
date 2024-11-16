#include "ServerCommunicator.hpp"
#include <boost/beast/core.hpp>
#include <boost/beast/ssl.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/version.hpp>
#include <boost/asio/connect.hpp>
#include <boost/beast.hpp>
#include <wx/log.h>
#include <iostream>
#include <sstream>
#include <string>

const std::string APP_VERSION = "v1.0.0-beta";

ServerCommunicator::ServerCommunicator()
    : io_context(), socket(io_context), ssl_context(boost::asio::ssl::context::tlsv12_client) {
    ssl_context.set_default_verify_paths();  // Установка пути проверки по умолчанию для SSL
}

bool ServerCommunicator::connectToServer(const std::string& address, int port) {
    try {
        boost::asio::ip::tcp::resolver resolver(io_context);
        auto endpoints = resolver.resolve(address, std::to_string(port));
        boost::asio::connect(socket, endpoints);
        return true;
    }
    catch (std::exception& e) {
        std::cerr << "Connection failed: " << e.what() << std::endl;
        return false;
    }
}

void ServerCommunicator::sendRequest(const std::string& request) {
    boost::asio::write(socket, boost::asio::buffer(request + "\n"));
}

std::string ServerCommunicator::receiveResponse() {
    boost::asio::streambuf buffer;
    boost::asio::read_until(socket, buffer, "\n");
    return boost::asio::buffer_cast<const char*>(buffer.data());
}

void ServerCommunicator::send_secure_request(const std::string& host, const std::string& port, const std::string& target, const std::string& body) {
    try {
        boost::asio::ssl::stream<boost::asio::ip::tcp::socket> ssl_socket(io_context, ssl_context);
        if (!SSL_set_tlsext_host_name(ssl_socket.native_handle(), host.c_str())) {
            throw std::runtime_error("Error setting SNI hostname");
        }

        boost::asio::ip::tcp::resolver resolver(io_context);
        auto const results = resolver.resolve(host, port);
        boost::asio::connect(ssl_socket.next_layer(), results.begin(), results.end());
        ssl_socket.handshake(boost::asio::ssl::stream_base::client);

        boost::beast::http::request<boost::beast::http::string_body> req{ boost::beast::http::verb::post, target, 11 };
        req.set(boost::beast::http::field::host, host);
        req.set(boost::beast::http::field::user_agent, BOOST_BEAST_VERSION_STRING);
        req.set(boost::beast::http::field::version, APP_VERSION);
        req.body() = body;
        req.prepare_payload();

        boost::beast::http::write(ssl_socket, req);

        boost::beast::flat_buffer buffer;
        boost::beast::http::response<boost::beast::http::dynamic_body> res;
        boost::beast::http::read(ssl_socket, buffer, res);

        std::cout << res << std::endl;

        boost::system::error_code ec;
        ssl_socket.shutdown(ec);
        if (ec == boost::asio::error::eof) {
            ec.assign(0, ec.category());
        }
        if (ec) throw boost::system::system_error{ ec };
    }
    catch (std::exception const& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

std::string ServerCommunicator::send_post_request(const std::string& server, const std::string& port, const std::string& target, const std::string& body)
{
    try {
        boost::asio::io_context ioc;
        boost::asio::ip::tcp::resolver resolver(ioc);
        boost::beast::tcp_stream stream(ioc);

        // Решаем DNS и соединяемся с сервером
        auto const results = resolver.resolve(server, port);
        stream.connect(results);

        // Создаем HTTP запрос
        boost::beast::http::request<boost::beast::http::string_body> req{ boost::beast::http::verb::post, target, 11 };
        req.set(boost::beast::http::field::host, server);
        req.set(boost::beast::http::field::content_type, "application/json");
        req.set(boost::beast::http::field::version, APP_VERSION);
        req.body() = body;
        req.prepare_payload();

        // Отправляем запрос
        boost::beast::http::write(stream, req);

        // Читаем ответ
        boost::beast::flat_buffer buffer;
        boost::beast::http::response<boost::beast::http::string_body> res;
        boost::beast::http::read(stream, buffer, res);

        // Закрываем соединение
        boost::beast::error_code ec;
        stream.socket().shutdown(boost::asio::ip::tcp::socket::shutdown_both, ec);

        if (ec && ec != boost::beast::errc::not_connected) {
            throw boost::beast::system_error{ ec };
        }

        return res.body();
    }
    catch (const std::exception& e) {
        std::cerr << "Error during request: " << e.what() << std::endl;
        return "";
    }
}

std::string ServerCommunicator::send_post_request_with_token(const std::string& server, const std::string& port, const std::string& target, const std::string& body, const std::string& token)
{
    try {
        boost::asio::io_context ioc;
        boost::asio::ip::tcp::resolver resolver(ioc);
        boost::beast::tcp_stream stream(ioc);

        // Решаем DNS и соединяемся с сервером
        auto const results = resolver.resolve(server, port);
        stream.connect(results);

        // Создаем HTTP запрос с токеном
        boost::beast::http::request<boost::beast::http::string_body> req{ boost::beast::http::verb::post, target, 11 };
        req.set(boost::beast::http::field::host, server);
        req.set(boost::beast::http::field::content_type, "application/json");
        req.set(boost::beast::http::field::authorization, token); 
        req.set(boost::beast::http::field::version, APP_VERSION);
        req.body() = body;
        req.prepare_payload();

        // Отправляем запрос
        boost::beast::http::write(stream, req);

        // Читаем ответ
        boost::beast::flat_buffer buffer;
        boost::beast::http::response<boost::beast::http::string_body> res;
        boost::beast::http::read(stream, buffer, res);

        // Закрываем соединение
        boost::beast::error_code ec;
        stream.socket().shutdown(boost::asio::ip::tcp::socket::shutdown_both, ec);

        if (ec && ec != boost::beast::errc::not_connected) {
            throw boost::beast::system_error{ ec };
        }

        return res.body();
    }
    catch (const std::exception& e) {
        wxLogError("Network Error");
        std::cerr << "Error during request: " << e.what() << std::endl;
        return "";
    }
}

std::string ServerCommunicator::send_get_request_with_token(const std::string& server, const std::string& port, const std::string& target, const std::string& token)
{
    try {
        boost::asio::io_context ioc;
        boost::asio::ip::tcp::resolver resolver(ioc);
        boost::beast::tcp_stream stream(ioc);

        // Решаем DNS и соединяемся с сервером
        auto const results = resolver.resolve(server, port);
        stream.connect(results);

        // Создаем HTTP GET запрос с токеном
        boost::beast::http::request<boost::beast::http::empty_body> req{ boost::beast::http::verb::get, target, 11 };
        req.set(boost::beast::http::field::host, server);
        req.set(boost::beast::http::field::authorization, "Bearer " + token);  // Добавляем токен
        req.set(boost::beast::http::field::version, APP_VERSION);

        // Отправляем запрос
        boost::beast::http::write(stream, req);

        // Читаем ответ
        boost::beast::flat_buffer buffer;
        boost::beast::http::response<boost::beast::http::string_body> res;
        boost::beast::http::read(stream, buffer, res);

        // Закрываем соединение
        boost::beast::error_code ec;
        stream.socket().shutdown(boost::asio::ip::tcp::socket::shutdown_both, ec);

        if (ec && ec != boost::beast::errc::not_connected) {
            throw boost::beast::system_error{ ec };
        }

        return res.body();
    }
    catch (const std::exception& e) {
        wxLogError("Network Error");
        std::cerr << "Error during GET request: " << e.what() << std::endl;
        return "";
    }
}

std::vector<char> ServerCommunicator::send_get_request_with_content_type(const std::string& server, const std::string& port, const std::string& target, const std::string& token, const std::string& content_type) {
    try {
        boost::asio::io_context ioc;
        boost::asio::ip::tcp::resolver resolver(ioc);
        boost::beast::tcp_stream stream(ioc);

        // Разрешаем DNS и соединяемся с сервером
        auto const results = resolver.resolve(server, port);
        stream.connect(results);

        // Формируем GET-запрос
        boost::beast::http::request<boost::beast::http::empty_body> req{ boost::beast::http::verb::get, target, 11 };
        req.set(boost::beast::http::field::host, server);
        req.set(boost::beast::http::field::authorization, token);
        req.set(boost::beast::http::field::accept, content_type);
        req.set(boost::beast::http::field::version, APP_VERSION);

        // Отправляем запрос
        boost::beast::http::write(stream, req);

        // Читаем ответ
        boost::beast::flat_buffer buffer;
        boost::beast::http::response<boost::beast::http::vector_body<char>> res;
        boost::beast::http::read(stream, buffer, res);

        // Закрываем соединение
        boost::beast::error_code ec;
        stream.socket().shutdown(boost::asio::ip::tcp::socket::shutdown_both, ec);

        if (ec && ec != boost::beast::errc::not_connected) {
            throw boost::beast::system_error{ ec };
        }

        // Проверяем успешный ответ
        if (res.result() != boost::beast::http::status::ok) {
            throw std::runtime_error("Failed to retrieve avatar: " + std::to_string(res.result_int()));
        }

        // Возвращаем данные изображения и его тип
        return res.body();
    }
    catch (const std::exception& e) {
        std::cerr << "Error during avatar retrieval: " << e.what() << std::endl;
        return {};
    }
}

std::vector<std::vector<char>> ServerCommunicator::parseMultipartData(const std::vector<char>& data) {
    std::vector<std::vector<char>> avatars; // Массив для хранения каждого аватара
    std::string content(data.begin(), data.end()); // Преобразуем данные в строку

    // Ищем первый boundary
    size_t firstBoundaryPos = content.find("--");
    if (firstBoundaryPos == std::string::npos) {
        std::cerr << "First boundary not found in the response." << std::endl;
        return avatars;
    }

    // Находим конец первого boundary
    size_t endFirstBoundary = content.find("\r\n", firstBoundaryPos);
    std::string boundary = content.substr(firstBoundaryPos, endFirstBoundary - firstBoundaryPos);

    std::cout << "Boundary detected: " << boundary << std::endl;

    // Находим следующий boundary (закрывающий)
    size_t closingBoundaryPos = content.find(boundary + "--", endFirstBoundary);
    if (closingBoundaryPos == std::string::npos) {
        std::cerr << "Closing boundary not found in the response." << std::endl;
        return avatars;
    }

    // Извлекаем данные между ними
    size_t dataStartPos = content.find("\r\n\r\n", endFirstBoundary);
    if (dataStartPos == std::string::npos) {
        std::cerr << "Data section not found after headers." << std::endl;
        return avatars;
    }
    dataStartPos += 4; // Пропускаем \r\n\r\n

    // Извлекаем данные аватара до закрывающего boundary
    size_t dataEndPos = closingBoundaryPos - 2; // Чтобы пропустить \r\n перед closing boundary
    std::string avatarDataStr = content.substr(dataStartPos, dataEndPos - dataStartPos);

    // Логируем извлечённые данные для проверки
    std::cout << "Extracted avatar data size: " << avatarDataStr.size() << std::endl;

    // Преобразуем данные аватара в вектор char
    std::vector<char> avatarData(avatarDataStr.begin(), avatarDataStr.end());
    avatars.push_back(avatarData);

    std::cout << "Total avatars extracted: " << avatars.size() << std::endl;
    return avatars;
}
