#include "app.hpp"
#include "../gui/mainWindow.hpp"
#include "../gui/resources/resourceManager.hpp"
#include "data_manager/dataManager.hpp"
#include "script_manager/scriptManager.hpp"
#include "../web/draft_cummunicator/draftCommunicator.hpp"
#include "../web/web_socket/webSocket.hpp"

#include "../debug/DebugWindow.hpp"

#include <fstream>

wxIMPLEMENT_APP(MyApp);

void SetupConsole() {
    AllocConsole();
    FILE* stream;
    freopen_s(&stream, "CONOUT$", "w", stdout);
    freopen_s(&stream, "CONOUT$", "w", stderr);
    freopen_s(&stream, "CONIN$", "r", stdin);
    std::ios::sync_with_stdio();
}

bool MyApp::OnInit() {

    SetupConsole();

#ifndef DEBUG_MY_OWN
    if (argc > 1) {
        std::string tempFilePath = static_cast<std::string>(argv[1]);  // You can use this argument as the JSON string
        std::cout << "Received temp file path: " << tempFilePath << std::endl;

        nlohmann::json jsonData;
        try {
            // Чтение JSON из файла
            std::ifstream inFile(tempFilePath);
            if (!inFile.is_open()) {
                throw std::runtime_error("Failed to open temporary file.");
            }
            inFile >> jsonData; // Чтение и парсинг JSON
            inFile.close();
        }
        catch (const std::exception& e) {
            std::cerr << "Error reading JSON from file: " << e.what() << std::endl;
            return false;
        }

        std::cout << "JSON: " << jsonData.dump(4) << std::endl;

        // Удаление временного файла после чтения
        if (std::remove(tempFilePath.c_str()) != 0) {
            std::cerr << "Warning: Failed to delete temporary file." << std::endl;
        }
        else {
            std::cout << "Temporary file deleted successfully." << std::endl;
        }
#endif
#ifdef DEBUG_MY_OWN

        std::string jsonString = R"({
        "jwt": "...",
        "state": "first_pick",
        "match_id": "match123",
        "first_player": "PlayerOne",
        "second_player": "PlayerTwo",
        "characters": {
            "first_player": [
                {"name": "Albedo", "constellations": 0, "level": 85, "rarity": 5, "element": "geo"},
                {"name": "Alhaitam", "constellations": 1, "level": 90, "rarity": 5, "element": "dendro"},
                {"name": "Aloy", "constellations": 0, "level": 80, "rarity": 5, "element": "cryo"},
                {"name": "Alre", "constellations": 2, "level": 70, "rarity": 4, "element": "geo"},
                {"name": "Amber", "constellations": 4, "level": 60, "rarity": 4, "element": "pyro"},
                {"name": "Baizhu", "constellations": 3, "level": 90, "rarity": 5, "element": "dendro"},
                {"name": "Barbara", "constellations": 6, "level": 70, "rarity": 4, "element": "hydro"},
                {"name": "Beidou", "constellations": 2, "level": 80, "rarity": 4, "element": "electro"},
                {"name": "Bennet", "constellations": 6, "level": 80, "rarity": 4, "element": "pyro"},
                {"name": "Candace", "constellations": 3, "level": 70, "rarity": 4, "element": "hydro"},
                {"name": "Charlotte", "constellations": 0, "level": 60, "rarity": 4, "element": "cryo"},
                {"name": "Chongun", "constellations": 5, "level": 80, "rarity": 4, "element": "cryo"},
                {"name": "Clorinde", "constellations": 1, "level": 90, "rarity": 5, "element": "electro"},
                {"name": "Collei", "constellations": 4, "level": 70, "rarity": 4, "element": "dendro"},
                {"name": "Cyno", "constellations": 2, "level": 90, "rarity": 5, "element": "electro"},
                {"name": "Dehya", "constellations": 1, "level": 80, "rarity": 5, "element": "pyro"},
                {"name": "Diona", "constellations": 6, "level": 70, "rarity": 4, "element": "cryo"},
                {"name": "Dori", "constellations": 3, "level": 60, "rarity": 4, "element": "electro"},
                {"name": "Eula", "constellations": 0, "level": 90, "rarity": 5, "element": "cryo"},
                {"name": "Faruzan", "constellations": 1, "level": 70, "rarity": 4, "element": "anemo"},
                {"name": "Itto", "constellations": 2, "level": 90, "rarity": 5, "element": "geo"},
                {"name": "Miko", "constellations": 4, "level": 80, "rarity": 5, "element": "electro"},
                {"name": "Qiqi", "constellations": 3, "level": 70, "rarity": 5, "element": "cryo"},
                {"name": "Yanfei", "constellations": 5, "level": 80, "rarity": 4, "element": "pyro"},
                {"name": "Yaoyao", "constellations": 2, "level": 70, "rarity": 4, "element": "dendro"},
                {"name": "Yelan", "constellations": 1, "level": 90, "rarity": 5, "element": "hydro"},
                {"name": "Yomiya", "constellations": 4, "level": 90, "rarity": 5, "element": "pyro"},
                {"name": "Yunjin", "constellations": 3, "level": 80, "rarity": 4, "element": "geo"},
                {"name": "Zhongli", "constellations": 1, "level": 90, "rarity": 5, "element": "geo"},
                {"name": "Diluc", "constellations": 5, "level": 90, "rarity": 5, "element": "geo"}
                ],
            "second_player": [
                {"name": "Xiao", "constellations": 1, "level": 90, "rarity": 5, "element": "anemo"},
                {"name": "Qiqi", "constellations": 3, "level": 75, "rarity": 5, "element": "cryo"},
                {"name": "Zhongli", "constellations": 1, "level": 90, "rarity": 5, "element": "geo"},
                {"name": "Fischl", "constellations": 6, "level": 70, "rarity": 4, "element": "electro"},
                {"name": "Venti", "constellations": 0, "level": 80, "rarity": 5, "element": "anemo"},
                {"name": "Noelle", "constellations": 6, "level": 60, "rarity": 4, "element": "geo"},
                {"name": "Beidou", "constellations": 3, "level": 70, "rarity": 4, "element": "electro"},
                {"name": "Chongyun", "constellations": 2, "level": 80, "rarity": 4, "element": "cryo"},
                {"name": "Razor", "constellations": 2, "level": 60, "rarity": 4, "element": "electro"},
                {"name": "Albedo", "constellations": 0, "level": 85, "rarity": 5, "element": "geo"},
                {"name": "Mona", "constellations": 4, "level": 90, "rarity": 5, "element": "hydro"},
                {"name": "Diluc", "constellations": 1, "level": 90, "rarity": 5, "element": "geo"}
            ]
        }
    })";

        nlohmann::json jsonData = nlohmann::json::parse(jsonString);

        DebugWindow* debug_window = new DebugWindow("Debug");
        debug_window->Show();

#endif // DEBUG_MY_OWN

        wxInitAllImageHandlers();

        ResourceManager::Initialize();
        DraftDataManager::Initialize(jsonData);
        DraftCommunicator::Init(DraftDataManager::getJwt());
        WebSocketManager::Init(DraftDataManager::getJwt());
#ifndef DEBUG_MY_OWN
        WebSocketManager::startWebSocketConnection();
#endif
        auto draft_type = DraftDataManager::getTypeOfDraft();
        ScriptState state;
        if (draft_type == "first_pick") {
            state = ScriptState::First;
        }
        else
        {
            state = ScriptState::Second;
        }

        ScriptManager::StartScript(state);
        MainFrame* frame = new MainFrame("AbyssLeague draft");
#ifndef  DEBUG_MY_OWN
        }
    else {
        wxLogError("Run draft app only with AbyssLeague!");
        return false;  // Handle the case when no arguments are passed.
    }
#endif // ! DEBUG_MY_OW

    return true;
}
