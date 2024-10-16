#include "app.hpp"
#include "../gui/mainWindow.hpp"
#include "../gui/resources/resourceManager.hpp"

wxIMPLEMENT_APP(MyApp);

bool MyApp::OnInit() {

    wxInitAllImageHandlers();
    ResourceManager::Initialize();

    MainFrame* frame = new MainFrame("AbyssLeague draft");
    return true;
}
