#include "draftCommunicator.hpp"

#include <boost/thread/thread.hpp>

#include "../server_communicator/serverCommunicator.hpp"

#include "../include/endpoints.h"

#include "../../core/logs/logs.h"

using json = nlohmann::json;

std::string DraftCommunicator::jwt = "null";

void DraftCommunicator::Init(std::string jwt)
{
    DraftCommunicator::jwt = jwt;
}

bool DraftCommunicator::SendPick(const std::string& char_name, TypeOfPick type) {
    
    ServerCommunicator communicator;

    // Создаем JSON объект для отправки
    nlohmann::json request_body;
    request_body["character"] = char_name;

    std::string type_of_action = (type == TypeOfPick::Ban) ? "ban" : "pick";

    std::promise<std::string> responsePromise;
    std::future<std::string> responseFuture = responsePromise.get_future();

    // Запуск асинхронного потока для выполнения запроса
    boost::thread([&communicator, &responsePromise, request_body, type_of_action]() {
        try {
            std::string response = communicator.send_post_request_with_token(
                LINK_TO_SERVER, PORT_TO_SERVER, ENDPOINT_DRAFT_PICK, request_body.dump(), jwt);
            responsePromise.set_value(response);
        }
        catch (const std::exception& e) {
            responsePromise.set_exception(std::current_exception());
        }
        }).detach();

        // Ожидание ответа с тайм-аутом 5 секунд
        auto status = responseFuture.wait_for(std::chrono::seconds(5));
        std::string response = responseFuture.get();
        if (status == std::future_status::ready) {
            try {
                // Парсим JSON-ответ
                auto response_json = nlohmann::json::parse(response);

                if (response_json.contains("message") && response_json["message"] == "success") {
                    std::cout << "Characters sent successfully. Server responded with success.\n";
                    return true;
                }
                else {
                    std::cerr << "Failed to send characters. Server response: " << response << std::endl;
                    return false;
                }
            }
            catch (const nlohmann::json::exception& e) {
                std::cerr << "Failed to parse server response: " << e.what() << response << std::endl;
                return false;
            }
        }
        else {
            std::cerr << "Request timeout. No response from server.\n";
            return false;
        }
}


bool DraftCommunicator::SendPing()
{

    ServerCommunicator communicator;

    std::string response = communicator.send_get_request_with_token(
        LINK_TO_SERVER, PORT_TO_SERVER, ENDPOINT_DRAFT_PING, jwt);

    try {
        auto response_json = nlohmann::json::parse(response);
        if (response_json["message"] != "success") {
            LOG_INFO("Characters sent successfully. Server responded with success");
            return false;
        }
    }
    catch (const nlohmann::json::exception& e) {
        LOG_ERROR("Failed to parse server response: " << e.what());
        return false;
    }

    return true;
}