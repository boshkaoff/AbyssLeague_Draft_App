#include "app.hpp"
#include "../gui/mainWindow.hpp"
#include "../gui/resources/resourceManager.hpp"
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
        InitializeMutexInstanse();
#endif
#ifdef DEBUG_MY_OWN

        nlohmann::json jsonData;
        try {
            // Чтение JSON из файла
            std::ifstream inFile("test.json");
            if (!inFile.is_open()) {
                throw std::runtime_error("Failed to open test file.");
            }
            inFile >> jsonData; // Чтение и парсинг JSON
            inFile.close();
        }
        catch (const std::exception& e) {
            std::cerr << "Error reading JSON from file: " << e.what() << std::endl;
            return false;
        }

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

        StartApp(DraftDataManager::GetModeType());

        MainFrame* m_mainWindow = new MainFrame("AbyssLeagueDraft");
        wxIcon icon("IDI_APP_ICON", wxBITMAP_TYPE_ICO_RESOURCE);
        m_mainWindow->SetIcon(icon);
#ifndef  DEBUG_MY_OWN
        }
    else {
        wxLogError("Run draft app only with AbyssLeague!");
        return false;  // Handle the case when no arguments are passed.
    }
#endif // ! DEBUG_MY_OW

    return true;
}

void MyApp::StartApp(DraftMode mode)
{
    if (mode == DraftMode::DRAFT) {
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
    }
    else {

    }
}

void MyApp::InitializeMutexInstanse()
{
    m_hMutex = CreateMutexA(NULL, FALSE, "AbyssLeagueInstanseDraftI");

    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        wxMessageDialog dlg(
            nullptr,
            "AbyssLeague Draft is already running on this PC.\n"
            "Please close the other instance before starting a new one.",
            "AbyssLeague Draft Already Running",
            wxOK | wxICON_ERROR | wxCENTRE
        );
        dlg.ShowModal();
        wxTheApp->Exit();
    }
}