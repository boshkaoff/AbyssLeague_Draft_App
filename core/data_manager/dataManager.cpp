#include "dataManager.hpp"

#include <iostream>

// Инициализация статических переменных
DraftDataManager::PlayerData DraftDataManager::player1;
DraftDataManager::PlayerData DraftDataManager::player2;
std::string DraftDataManager::match_id;
std::string DraftDataManager::jwt;
std::string DraftDataManager::type_of_draft;

// Метод Init для инициализации данных через JSON
void DraftDataManager::Initialize(const nlohmann::json& jsonData) {
    try {

        // Проверяем наличие ключей и извлекаем данные
        if (jsonData.contains("jwt") && jsonData["jwt"].is_string()) {
            jwt = jsonData["jwt"].get<std::string>();
        }
        else {
            throw std::runtime_error("Missing or invalid 'jwt'.");
        }

        if (jsonData.contains("state") && jsonData["state"].is_string()) {
            type_of_draft = jsonData["state"].get<std::string>();
        }
        else {
            throw std::runtime_error("Missing or invalid 'state'.");
        }

        if (jsonData.contains("match_id") && jsonData["match_id"].is_string()) {
            match_id = jsonData["match_id"].get<std::string>();
        }
        else {
            throw std::runtime_error("Missing or invalid 'match_id'.");
        }

        // Обработка первого игрока
        std::string firstPlayerNickname;
        std::vector<CharacterData> firstPlayerCharacters;

        if (jsonData.contains("first_player") && jsonData["first_player"].is_string()) {
            firstPlayerNickname = jsonData["first_player"].get<std::string>();
        }
        else {
            throw std::runtime_error("Missing or invalid 'first_player'.");
        }

        for (const auto& charData : jsonData["characters"]["first_player"]) {
            CharacterData character;
            character.name = charData["name"].get<std::string>();
            character.constellations = charData["constellations"].get<int>();
            character.level = charData["level"].get<int>();
            character.element = charData["element"].get<std::string>();
            character.rarity = charData["rarity"].get<int>();
            firstPlayerCharacters.push_back(character);
        }

        // Обработка второго игрока
        std::string secondPlayerNickname;
        std::vector<CharacterData> secondPlayerCharacters;

        if (jsonData.contains("second_player") && jsonData["second_player"].is_string()) {
            secondPlayerNickname = jsonData["second_player"].get<std::string>();
        }

        for (const auto& charData : jsonData["characters"]["second_player"]) {
            CharacterData character;
            character.name = charData["name"].get<std::string>();
            character.constellations = charData["constellations"].get<int>();
            character.level = charData["level"].get<int>();
            character.element = charData["element"].get<std::string>();
            character.rarity = charData["rarity"].get<int>();
            secondPlayerCharacters.push_back(character);
        }

        // Устанавливаем данные в DraftDataManager
        setPlayerData(1, firstPlayerNickname, firstPlayerCharacters);
        setPlayerData(2, secondPlayerNickname, secondPlayerCharacters);

    }
    catch (const std::exception& e) {
        std::cerr << "Error parsing JSON: " << e.what() << std::endl;
    }
}


void DraftDataManager::setPlayerData(int playerNum, const std::string& nickname, const std::vector<CharacterData>& characters) {
    if (playerNum == 1) {
        player1.nickname = nickname;
        player1.charactersList = characters;
    }
    else if (playerNum == 2) {
        player2.nickname = nickname;
        player2.charactersList = characters;
    }
}

void DraftDataManager::setPlayerPick(int playerNum, const std::string& char_name)
{
    if (playerNum == 1) {
        player1.pickedCharacters.push_back(char_name);
    }
    else if (playerNum == 2) {
        player2.pickedCharacters.push_back(char_name);
    }
}

void DraftDataManager::setPlayerBan(int playerNum, const std::string& char_name)
{
    std::cout << "Banning char in data " << char_name << std::endl;
    if (playerNum == 1) {
        player1.bannedCharacters.push_back(char_name);
        std::cout << "Ok\n";
    }
    else if (playerNum == 2) {
        player2.bannedCharacters.push_back(char_name);
        std::cout << "Ok2\n";
    }
}

std::string DraftDataManager::getPlayerPick(int playerNum)
{
    const auto& pickedCharacters = (playerNum == 1) ? player1.pickedCharacters : player2.pickedCharacters;
    return !pickedCharacters.empty() ? pickedCharacters.back() : ""; // Возвращаем последний элемент или пустую строку
}

std::string DraftDataManager::getPlayerBan(int playerNum)
{
    const auto& bannedCharacters = (playerNum == 1) ? player1.bannedCharacters : player2.bannedCharacters;
    return !bannedCharacters.empty() ? bannedCharacters.back() : ""; // Возвращаем последний элемент или пустую строку
}


const DraftDataManager::PlayerData& DraftDataManager::getPlayerData(int playerNum) {
    return (playerNum == 1) ? player1 : player2;
}

std::string DraftDataManager::getNickname(int playerNum) {
    return (playerNum == 1) ? player1.nickname : player2.nickname;
}

std::vector<DraftDataManager::CharacterData> DraftDataManager::getCharacterList(int playerNum) {
    return (playerNum == 1) ? player1.charactersList : player2.charactersList;
}

const std::vector<std::string>& DraftDataManager::getCharacterPickList(int playerNum)
{
    return (playerNum == 1) ? player1.pickedCharacters : player2.pickedCharacters;
}

const std::vector<std::string>& DraftDataManager::getCharacterBanList(int playerNum)
{
    return (playerNum == 1) ? player1.bannedCharacters : player2.bannedCharacters;
}

std::string DraftDataManager::getMatchID() {
    return match_id;  
}

int DraftDataManager::getCharacterConstellations(int playerNum, const std::string& characterName) {
    const auto& characterList = getCharacterList(playerNum);

    for (const auto& character : characterList) {
        if (character.name == characterName) {
            return character.constellations;
        }
    }

    // Если персонаж не найден, возвращаем -1 (или любое другое значение по умолчанию)
    return -1;
}
