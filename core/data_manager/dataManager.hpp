#pragma once 

#include <string>
#include <vector>
#include <set>
#include <nlohmann/json.hpp>

enum class DraftMode {
    EDIT,
    DRAFT
};

class DraftDataManager {
public:
    struct CharacterData {
        std::string name;
        int constellations; // Консты
        int level;          // Уровень
        std::string element;
        int rarity;
    };

    struct PlayerData {
        std::string nickname;
        std::vector<CharacterData> charactersList;
        std::vector<std::string> pickedCharacters;
        std::vector<std::string> bannedCharacters;
    };

    static void Initialize(const nlohmann::json& jsonData);

    static void InitGame(const nlohmann::json& jsonData);
    static void InitCostChangeMode(const nlohmann::json& jsonData);

    static DraftMode GetModeType() { return m_draftMode; }

    static void setPlayerData(int playerNum, const std::string& nickname, const std::vector<CharacterData>& characters);
    static void setPlayerPick(int playerNum, const std::string& char_name);
    static void setPlayerBan(int playerNum, const std::string& char_name);
    static void setDraftEnd(bool state);

    static std::string getPlayerPick(int playerNum);
    static std::string getPlayerBan(int playerNum);

    static const PlayerData& getPlayerData(int playerNum);

    static std::string getNickname(int playerNum);
    static std::vector<CharacterData> getCharacterList(int playerNum);
    static const std::vector<std::string>& getCharacterPickList(int playerNum);
    static const std::vector<std::string>& getCharacterBanList(int playerNum);

    static std::string getJwt() { return jwt; }
    static std::string getTypeOfDraft() { return type_of_draft; }
    static std::string getMatchID();
    static bool isDraftEnded() { return m_draftEnded; }

    static int getCharacterConstellations(int playerNum, const std::string& characterName);

    static bool isCharacterAvailable(const std::string& char_name);

private:

    static std::set<std::string> combinedPool;
    static std::string type_of_draft;
    static std::string jwt;
    static std::string match_id;
    static PlayerData player1;
    static PlayerData player2;
    static PlayerData player1perm;
    static PlayerData player2perm;
    static bool m_draftEnded;
    static DraftMode m_draftMode;
};
