#include "app.hpp"
#include "../gui/mainWindow.hpp"
#include "../gui/resources/resourceManager.hpp"
#include "data_manager/dataManager.hpp"

wxIMPLEMENT_APP(MyApp);

bool MyApp::OnInit() {

    std::string jsonString = R"({
        "match_id": "niggers",
        "first_player": "PlayerOne",
        "second_player": "PlayerTwo",
        "characters": {
            "first_player": [
                {"name": "CharacterA", "constellations": 6, "level": 90, "rarity": 5, "element": "cryo"},
                {"name": "CharacterB", "constellations": 3, "level": 80, "rarity": 5, "element": "cryo"},
                {"name": "CharacterC", "constellations": 1, "level": 70, "rarity": 5, "element": "cryo"}
            ],
            "second_player": [
                {"name": "CharacterX", "constellations": 5, "level": 85, "rarity": 5, "element": "cryo"},
                {"name": "CharacterY", "constellations": 2, "level": 75, "rarity": 5, "element": "cryo"},
                {"name": "CharacterZ", "constellations": 0, "level": 60, "rarity": 5, "element": "cryo"}
            ]
        }
    })";
    nlohmann::json jsonData = nlohmann::json::parse(jsonString);

    wxInitAllImageHandlers();
    ResourceManager::Initialize();
    DraftDataManager::Initialize(jsonData);

    MainFrame* frame = new MainFrame("AbyssLeague draft");
    return true;
}
