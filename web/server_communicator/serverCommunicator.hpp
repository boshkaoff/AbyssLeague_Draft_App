// ===============================================================
//  AbyssLeague - Proprietary Software
//  Copyright (c) 2024 AbyssLeague Inc. All rights reserved.
// ===============================================================
//
//  This file is part of the AbyssLeagueDraft software suite.
//
//  Unauthorized copying, modification, distribution, or use of this file,
//  via any medium, is strictly prohibited without prior written consent
//  from AbyssLeague Inc.
//
//  This software and its source code contain confidential and proprietary
//  information of AbyssLeague Inc. Any disclosure, reproduction,
//  reverse engineering, or use of this file, in whole or in part, without
//  explicit authorization, is a violation of applicable laws and will be
//  prosecuted to the fullest extent.
//
//  For licensing inquiries or additional information, please contact:
//  abyssleague.corp@gmail.com
//
// ===============================================================

#ifndef SERVER_COMMUNICATOR_HPP
#define SERVER_COMMUNICATOR_HPP

#include <string>
#include <vector>

#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>

#include <memory>

#ifdef DEBUG_MY_OWN
const std::string LINK_TO_SERVER = "api.abyssleague.cc";
#else
const std::string LINK_TO_SERVER = "api.abyssleague.cc";
#endif DEBUG_MY_OWN
const std::string PORT_TO_SERVER = "443";

class ServerCommunicator {
public:
    ServerCommunicator();

    bool connectToServer(
        const std::string&
        address, int port
    );
    void sendRequest(
        const std::string&
        request
    );

    std::string receiveResponse();

    void send_secure_request(
        const std::string& host,
        const std::string& port,
        const std::string& target,
        const std::string& body
    );

    std::string send_post_request(
        const std::string& server,
        const std::string& port,
        const std::string& target,
        const std::string& body
    );

    std::string send_post_request_with_token(
        const std::string& server,
        const std::string& port,
        const std::string& target,
        const std::string& body,
        const std::string& token
    );

    std::string send_patch_request_with_token(
        const std::string& server,
        const std::string& port,
        const std::string& target,
        const std::string& body,
        const std::string& token
    );

    std::string send_get_request_with_token(
        const std::string& server,
        const std::string& port,
        const std::string& target,
        const std::string& token
    );

    std::vector<char> send_get_request_with_content_type(
        const std::string& server,
        const std::string& port,
        const std::string& target,
        const std::string& token,
        const std::string& content_type
    );

    bool download_large_file(
        const std::string& server,
        const std::string& port,
        const std::string& target,
        const std::string& token,
        const std::string& content_type,
        const std::string& file_name
    );

    std::vector<std::vector<char>> parseMultipartData(
        const std::vector<char>& data
    );

private:

    std::string get_current_executable_path();

    boost::asio::io_context io_context;
    boost::asio::ip::tcp::socket socket;
    boost::asio::ssl::context ssl_context;
};

#endif // !SERVER_COMMUNICATOR_HPP
