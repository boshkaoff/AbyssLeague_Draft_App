// serverCommunicator.cpp

#include "serverCommunicator.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
#include <filesystem>

#include <boost/beast/core.hpp>
#include <boost/beast/ssl.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/version.hpp>
#include <boost/beast.hpp>
#include <boost/asio/connect.hpp>

#include <wx/log.h>

#include "../../core/version.h"    

ServerCommunicator::ServerCommunicator()
    : io_context(), socket(io_context), ssl_context(boost::asio::ssl::context::tlsv12_client)
{

    ssl_context.set_verify_mode(boost::asio::ssl::verify_none);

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
        req.set(boost::beast::http::field::version, AL_DRAFT_VERSION);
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

std::string ServerCommunicator::send_post_request(
    const std::string& server,
    const std::string& port,
    const std::string& target,
    const std::string& body
)
{

    try {
        // Создаем SSL-поток (stream) с использованием уже настроенных io_context и ssl_context
        boost::beast::ssl_stream<boost::beast::tcp_stream> stream(io_context, ssl_context);

        // Настраиваем SNI (Server Name Indication)
        if (!SSL_set_tlsext_host_name(stream.native_handle(), server.c_str())) {
            throw std::runtime_error("Error setting SNI hostname");
        }

        // Резолвим DNS и подключаемся
        boost::asio::ip::tcp::resolver resolver(io_context);
        auto const results = resolver.resolve(server, port);
        boost::beast::get_lowest_layer(stream).connect(results);

        // Выполняем SSL рукопожатие
        stream.handshake(boost::asio::ssl::stream_base::client);

        // Формируем HTTP POST запрос
        boost::beast::http::request<boost::beast::http::string_body> req{ boost::beast::http::verb::post, target, 11 };
        req.set(boost::beast::http::field::host, server);
        req.set(boost::beast::http::field::content_type, "application/json");
        req.set(boost::beast::http::field::user_agent, BOOST_BEAST_VERSION_STRING);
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
        stream.shutdown(ec);

        // Игнорируем EOF и stream_truncated
        if (ec == boost::asio::error::eof || ec == boost::asio::ssl::error::stream_truncated) {
            ec = {};
        }
        if (ec) {
            throw boost::beast::system_error{ ec };
        }

        return res.body();
    }
    catch (const std::exception& e) {
        std::cerr << "Error during HTTPS POST request: " << e.what() << std::endl;
        return "";
    }
}

std::string ServerCommunicator::send_post_request_with_token(
    const std::string& server,
    const std::string& port,
    const std::string& target,
    const std::string& body,
    const std::string& token
)
{

    try {
        // Создаем SSL-поток (stream) с использованием уже настроенных io_context и ssl_context
        boost::beast::ssl_stream<boost::beast::tcp_stream> stream(io_context, ssl_context);

        // Настраиваем SNI (Server Name Indication)
        if (!SSL_set_tlsext_host_name(stream.native_handle(), server.c_str())) {
            throw std::runtime_error("Error setting SNI hostname");
        }

        // Резолвим DNS и подключаемся
        boost::asio::ip::tcp::resolver resolver(io_context);
        auto const results = resolver.resolve(server, port);
        boost::beast::get_lowest_layer(stream).connect(results);

        // Выполняем SSL рукопожатие
        stream.handshake(boost::asio::ssl::stream_base::client);

        // Формируем HTTP POST запрос
        boost::beast::http::request<boost::beast::http::string_body> req{ boost::beast::http::verb::post, target, 11 };
        req.set(boost::beast::http::field::host, server);
        req.set(boost::beast::http::field::content_type, "application/json");
        req.set(boost::beast::http::field::authorization, token);
        req.set(boost::beast::http::field::user_agent, BOOST_BEAST_VERSION_STRING);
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
        stream.shutdown(ec);

        // Игнорируем EOF и stream_truncated
        if (ec == boost::asio::error::eof || ec == boost::asio::ssl::error::stream_truncated) {
            ec = {};
        }
        if (ec) {
            throw boost::beast::system_error{ ec };
        }

        return res.body();
    }
    catch (const std::exception& e) {
        std::cerr << "Error during HTTPS POST request: " << e.what() << std::endl;
        return "";
    }

}

std::string ServerCommunicator::send_patch_request_with_token(
    const std::string& server,
    const std::string& port,
    const std::string& target,
    const std::string& body,
    const std::string& token
)
{

    try {
        // Создаем SSL-поток (stream) с использованием уже настроенных io_context и ssl_context
        boost::beast::ssl_stream<boost::beast::tcp_stream> stream(io_context, ssl_context);

        // Настраиваем SNI (Server Name Indication)
        if (!SSL_set_tlsext_host_name(stream.native_handle(), server.c_str())) {
            throw std::runtime_error("Error setting SNI hostname");
        }

        // Резолвим DNS и подключаемся
        boost::asio::ip::tcp::resolver resolver(io_context);
        auto const results = resolver.resolve(server, port);
        boost::beast::get_lowest_layer(stream).connect(results);

        // Выполняем SSL рукопожатие
        stream.handshake(boost::asio::ssl::stream_base::client);

        // Формируем HTTP POST запрос
        boost::beast::http::request<boost::beast::http::string_body> req{ boost::beast::http::verb::patch, target, 11 };
        req.set(boost::beast::http::field::host, server);
        req.set(boost::beast::http::field::content_type, "application/json");
        req.set(boost::beast::http::field::authorization, token);
        req.set(boost::beast::http::field::user_agent, BOOST_BEAST_VERSION_STRING);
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
        stream.shutdown(ec);

        // Игнорируем EOF и stream_truncated
        if (ec == boost::asio::error::eof || ec == boost::asio::ssl::error::stream_truncated) {
            ec = {};
        }
        if (ec) {
            throw boost::beast::system_error{ ec };
        }

        return res.body();
    }
    catch (const std::exception& e) {
        std::cerr << "Error during HTTPS POST request: " << e.what() << std::endl;
        return "";
    }

}

std::string ServerCommunicator::send_get_request_with_token(
    const std::string& server,
    const std::string& port,
    const std::string& target,
    const std::string& token
)
{

    try {
        // Создаем SSL-поток (stream) с использованием уже настроенных io_context и ssl_context
        boost::beast::ssl_stream<boost::beast::tcp_stream> stream(io_context, ssl_context);

        // Настраиваем SNI (Server Name Indication)
        if (!SSL_set_tlsext_host_name(stream.native_handle(), server.c_str())) {
            throw std::runtime_error("Error setting SNI hostname");
        }

        // Резолвим DNS и подключаемся
        boost::asio::ip::tcp::resolver resolver(io_context);
        auto const results = resolver.resolve(server, port);
        boost::beast::get_lowest_layer(stream).connect(results);

        // Выполняем SSL рукопожатие
        stream.handshake(boost::asio::ssl::stream_base::client);

        // Создаем HTTP GET запрос с токеном
        boost::beast::http::request<boost::beast::http::empty_body> req{ boost::beast::http::verb::get, target, 11 };
        req.set(boost::beast::http::field::host, server);
        req.set(boost::beast::http::field::authorization, token); // Добавляем токен
        req.set(boost::beast::http::field::user_agent, BOOST_BEAST_VERSION_STRING);

        // Отправляем запрос
        boost::beast::http::write(stream, req);

        // Читаем ответ
        boost::beast::flat_buffer buffer;
        boost::beast::http::response<boost::beast::http::string_body> res;
        boost::beast::http::read(stream, buffer, res);

        // Закрываем соединение
        boost::beast::error_code ec;
        stream.shutdown(ec);

        // Игнорируем EOF и stream_truncated
        if (ec == boost::asio::error::eof || ec == boost::asio::ssl::error::stream_truncated) {
            ec = {};
        }
        if (ec) {
            throw boost::beast::system_error{ ec };
        }

        return res.body();
    }
    catch (const std::exception& e) {
        wxLogError("Network Error");
        std::cerr << "Error during HTTPS GET request: " << e.what() << std::endl;
        return "";
    }

}

std::vector<char> ServerCommunicator::send_get_request_with_content_type(
    const std::string& server,
    const std::string& port,
    const std::string& target,
    const std::string& token,
    const std::string& content_type)
{

    try {
        // Создаем SSL-поток (stream) с использованием настроенных io_context и ssl_context
        boost::beast::ssl_stream<boost::beast::tcp_stream> stream(io_context, ssl_context);

        // Настраиваем SNI (Server Name Indication)
        if (!SSL_set_tlsext_host_name(stream.native_handle(), server.c_str())) {
            throw std::runtime_error("Error setting SNI hostname");
        }

        // Разрешаем DNS и подключаемся
        boost::asio::ip::tcp::resolver resolver(io_context);
        auto const results = resolver.resolve(server, port);
        boost::beast::get_lowest_layer(stream).connect(results);

        // Выполняем SSL рукопожатие
        stream.handshake(boost::asio::ssl::stream_base::client);

        // Формируем GET-запрос с токеном и ожидаемым Content-Type
        boost::beast::http::request<boost::beast::http::empty_body> req{ boost::beast::http::verb::get, target, 11 };
        req.set(boost::beast::http::field::host, server);
        req.set(boost::beast::http::field::authorization, token);
        req.set(boost::beast::http::field::accept, content_type);
        req.set(boost::beast::http::field::user_agent, BOOST_BEAST_VERSION_STRING);

        // Отправляем запрос
        boost::beast::http::write(stream, req);

        // Читаем ответ
        boost::beast::flat_buffer buffer;
        boost::beast::http::response<boost::beast::http::vector_body<char>> res;
        boost::beast::http::read(stream, buffer, res);

        // Закрываем соединение
        boost::beast::error_code ec;
        stream.shutdown(ec);

        // Игнорируем EOF и stream_truncated
        if (ec == boost::asio::error::eof || ec == boost::asio::ssl::error::stream_truncated) {
            ec = {};
        }
        if (ec) {
            throw boost::beast::system_error{ ec };
        }

        // Проверяем успешный статус ответа
        if (res.result() != boost::beast::http::status::ok) {
            throw std::runtime_error("Failed to retrieve resource: " + std::to_string(res.result_int()));
        }

        // Возвращаем тело ответа
        return res.body();
    }
    catch (const std::exception& e) {
        std::cerr << "Error during HTTPS GET request with content type: " << e.what() << std::endl;
        return {};
    }

}

bool ServerCommunicator::download_large_file(
    const std::string& server,
    const std::string& port,
    const std::string& target,
    const std::string& token,
    const std::string& content_type,
    const std::string& file_name)
{
    try {
        // Создаем SSL-поток
        boost::beast::ssl_stream<boost::beast::tcp_stream> stream(io_context, ssl_context);

        // Настраиваем SNI (Server Name Indication)
        if (!SSL_set_tlsext_host_name(stream.native_handle(), server.c_str())) {
            throw std::runtime_error("Error setting SNI hostname");
        }

        // Разрешаем DNS и подключаемся
        boost::asio::ip::tcp::resolver resolver(io_context);
        auto const results = resolver.resolve(server, port);
        boost::beast::get_lowest_layer(stream).connect(results);

        // Выполняем SSL handshake
        stream.handshake(boost::asio::ssl::stream_base::client);

        // Формируем GET-запрос
        boost::beast::http::request<boost::beast::http::empty_body> req{ boost::beast::http::verb::get, target, 11 };
        req.set(boost::beast::http::field::host, server);
        req.set(boost::beast::http::field::authorization, token);
        req.set(boost::beast::http::field::accept, content_type);
        req.set(boost::beast::http::field::user_agent, BOOST_BEAST_VERSION_STRING);

        // Отправляем запрос
        boost::beast::http::write(stream, req);

        // Определяем путь для сохранения файла
        std::string output_file_path = file_name;
        std::cout << "Output file path: " << output_file_path << std::endl;

        // Создаем директорию, если путь не пустой и её нет
        auto parent_path = std::filesystem::path(output_file_path).parent_path();
        if (!parent_path.empty() && !std::filesystem::exists(parent_path)) {
            std::filesystem::create_directories(parent_path);
            std::cout << "Created directory for file: " << parent_path << std::endl;
        }
        else if (parent_path.empty()) {
            std::cout << "No parent directory to create for: " << output_file_path << std::endl;
        }

        // Удаляем файл, если он существует
        if (std::filesystem::exists(output_file_path)) {
            std::filesystem::remove(output_file_path);
            std::cout << "Removed existing file: " << output_file_path << std::endl;
        }

        boost::beast::error_code ec;
        boost::beast::http::response_parser<boost::beast::http::file_body> parser;
        parser.body_limit(std::numeric_limits<std::uint64_t>::max()); // Снимаем ограничение на размер тела

        parser.get().body().open(output_file_path.c_str(), boost::beast::file_mode::write, ec);
        if (ec) {
            throw std::runtime_error("Failed to open file for writing: " + ec.message());
        }

        boost::beast::flat_buffer buffer;
        std::size_t total_bytes_read = 0;

        auto const& res = parser.get();

        auto content_length_iter = res.find(boost::beast::http::field::content_length);
        std::size_t total_size = 0;
        if (content_length_iter != res.end()) {
            total_size = std::stoul(content_length_iter->value());
        }

        while (!parser.is_done()) {
            std::size_t bytes_transferred = boost::beast::http::read_some(stream, buffer, parser);
            total_bytes_read += bytes_transferred;

            if (total_size > 0) {
                float progress = static_cast<float>(total_bytes_read) / total_size * 100.0f;
                std::cout << "Progress: " << progress << "%\r";
                std::cout.flush();
            }
        }

        if (res.result() != boost::beast::http::status::ok) {
            throw std::runtime_error("Failed to download file, HTTP status: " + std::to_string(res.result_int()));
        }

        std::cout << "File downloaded successfully: " << output_file_path << std::endl;

        // Закрываем соединение
        stream.shutdown(ec);
        if (ec == boost::asio::error::eof || ec == boost::asio::ssl::error::stream_truncated) {
            ec = {};
        }
        if (ec) {
            throw boost::beast::system_error{ ec };
        }

        return true;
    }
    catch (const std::exception& e) {
        std::cerr << "Error during file download: " << e.what() << std::endl;
        return false;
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

std::string ServerCommunicator::get_current_executable_path() {
    char buffer[MAX_PATH];
    if (GetModuleFileNameA(NULL, buffer, MAX_PATH) == 0) {
        throw std::runtime_error("Failed to get the executable path.");
    }
    return std::string(buffer);
}