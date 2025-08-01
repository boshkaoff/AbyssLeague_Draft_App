#include "dataManager.hpp"

#include <iostream>

DraftDataManager::PlayerData DraftDataManager::player1;
DraftDataManager::PlayerData DraftDataManager::player2;
DraftDataManager::PlayerData DraftDataManager::player1perm;
DraftDataManager::PlayerData DraftDataManager::player2perm;
std::string DraftDataManager::match_id;
std::string DraftDataManager::jwt;
DraftMode DraftDataManager::m_draftMode;
std::string DraftDataManager::type_of_draft;
bool DraftDataManager::m_draftEnded = false;
std::set<std::string> DraftDataManager::combinedPool;

// Метод Init для инициализации данных через JSON
void DraftDataManager::Initialize(const nlohmann::json& jsonData) {
    try {

        if (jsonData["mode"].get<std::string>() == "edit_cost") {
            InitCostChangeMode(jsonData);
        }
        else {
            InitGame(jsonData);
        }

    }
    catch (const std::exception& e) {
        std::cerr << "Error parsing JSON: " << e.what() << std::endl;
    }
}

void DraftDataManager::InitGame(const nlohmann::json& jsonData)
{
    try {

        m_draftMode = DraftMode::DRAFT;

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

        setPlayerData(1, firstPlayerNickname, firstPlayerCharacters);
        setPlayerData(2, secondPlayerNickname, secondPlayerCharacters);

        for (const auto& charData : player1.charactersList) {
            combinedPool.insert(charData.name);
        }
        for (const auto& charData : player2.charactersList) {
            combinedPool.insert(charData.name);
        }

    }
    catch (const std::exception& e) {
        std::cerr << "Error parsing JSON: " << e.what() << std::endl;
    }
}

void DraftDataManager::InitCostChangeMode(const nlohmann::json& jsonData)
{
    try {

        m_draftMode = DraftMode::EDIT;

        if (jsonData.contains("jwt") && jsonData["jwt"].is_string()) {
            jwt = jsonData["jwt"].get<std::string>();
        }
        else {
            throw std::runtime_error("Missing or invalid 'jwt'.");
        }

        std::string playerNickname;
        if (jsonData.contains("first_player") && jsonData["first_player"].is_string()) {
            playerNickname = jsonData["first_player"].get<std::string>();
        }
        else {
            throw std::runtime_error("Missing or invalid 'first_player' field");
        }

        std::vector<CharacterData> playerCharacters;

        for (const auto& charData : jsonData["characters"]) {
            CharacterData character;
            character.name = charData["name"].get<std::string>();
            character.constellations = charData["constellations"].get<int>();
            character.level = charData["level"].get<int>();
            character.element = charData["element"].get<std::string>();
            character.rarity = charData["rarity"].get<int>();
            playerCharacters.push_back(character);
        }

        setPlayerData(1, playerNickname, playerCharacters);

        std::vector<CharacterData> secondPlayerCharacters;
        setPlayerData(2, "", secondPlayerCharacters);

        for (const auto& charData : player1.charactersList) {
            combinedPool.insert(charData.name);
        }
        for (const auto& charData : player2.charactersList) {
            combinedPool.insert(charData.name);
        }

    }
    catch (const std::exception& e) {
        std::cerr << "Error parsing JSON: " << e.what() << std::endl;
    }
}


void DraftDataManager::setPlayerData(int playerNum, const std::string& nickname, const std::vector<CharacterData>& characters) {
    if (playerNum == 1) {
        player1.nickname = nickname;
        player1.charactersList = characters;
        player1perm.nickname = nickname;
        player1perm.charactersList = characters;

    }
    else if (playerNum == 2) {
        player2.nickname = nickname;
        player2.charactersList = characters;
        player2perm.nickname = nickname;
        player2perm.charactersList = characters;
    }
}

void DraftDataManager::setPlayerPick(int playerNum, const std::string& char_name)
{
    PlayerData* player = (playerNum == 1) ? &player1 : &player2;

    player->pickedCharacters.push_back(char_name);

    auto it = std::find_if(player->charactersList.begin(), player->charactersList.end(),
        [&char_name](const CharacterData& charData) {
            return charData.name == char_name;
        });

    if (it != player->charactersList.end()) {
        player->charactersList.erase(it);
    }

    PlayerData* otherPlayer = (playerNum == 1) ? &player2 : &player1;
    auto otherIt = std::find_if(otherPlayer->charactersList.begin(), otherPlayer->charactersList.end(),
        [&char_name](const CharacterData& charData) {
            return charData.name == char_name;
        });

    if (otherIt != otherPlayer->charactersList.end()) {
        otherPlayer->charactersList.erase(otherIt);
    }

    combinedPool.erase(char_name);
}

void DraftDataManager::setPlayerBan(int playerNum, const std::string& char_name) {
    PlayerData* player = (playerNum == 1) ? &player1 : &player2;

    player->bannedCharacters.push_back(char_name);

    auto it = std::find_if(player->charactersList.begin(), player->charactersList.end(),
        [&char_name](const CharacterData& charData) {
            return charData.name == char_name;
        });

    if (it != player->charactersList.end()) {
        player->charactersList.erase(it);
    }

    PlayerData* otherPlayer = (playerNum == 1) ? &player2 : &player1;
    auto otherIt = std::find_if(otherPlayer->charactersList.begin(), otherPlayer->charactersList.end(),
        [&char_name](const CharacterData& charData) {
            return charData.name == char_name;
        });

    if (otherIt != otherPlayer->charactersList.end()) {
        otherPlayer->charactersList.erase(otherIt);
    }

    combinedPool.erase(char_name);
}


void DraftDataManager::setDraftEnd(bool state)
{
    m_draftEnded = state;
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
    return (playerNum == 1) ? player1perm.charactersList : player2perm.charactersList;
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

    return -1;
}

bool DraftDataManager::isCharacterAvailable(const std::string& char_name)
{
    return combinedPool.find(char_name) != combinedPool.end();
}
