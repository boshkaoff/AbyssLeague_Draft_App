#include "mainPanel.hpp"

#include "wx/dcbuffer.h"
#include <wx/graphics.h>
#include <wx/wx.h>

#include "../ui_consts.h"
#include "../ui_colors.h"
#include "../methods_id.h"
#include "../panels_id.h"

#include "../../core/data_manager/dataManager.hpp"
#include "../../core/script_manager/scriptManager.hpp"

#include "../resources/resourceManager.hpp"

wxBEGIN_EVENT_TABLE(MainPanel, wxPanel)
EVT_PAINT(MainPanel::OnPaint)
EVT_BUTTON(ID_CLOSE_BUTTON, MainPanel::OnCloseButton)
EVT_BUTTON(ID_MINIMIZE_BUTTON, MainPanel::OnMinimizeButton)
EVT_SIZE(MainPanel::OnSize)
EVT_LEFT_UP(MainPanel::OnMouseLeftDown)
EVT_TIMER(ID_PLAYER_ONE_TIMER, MainPanel::OnPlayerOneTimer)
EVT_TIMER(ID_PLAYER_TWO_TIMER, MainPanel::OnPlayerTwoTimer)
wxEND_EVENT_TABLE()

MainPanel::MainPanel(wxWindow* parent)
    : wxPanel(parent, al_id_panel::MAIN_PANEL, wxDefaultPosition, wxSize(al_consts::SCREEN_WEIGHT, al_consts::SCREEN_HEIGHT), wxBORDER_NONE)
{
    background_bitmap = ResourceManager::GetBackground();
    SetBackgroundStyle(wxBG_STYLE_PAINT);
    SetBackgroundColour(al_colors::BACKGROUND_COLOR);
    InitUI();
    InitTimers();

    UpdateActivePlayers();
    UpdateActivePickBox();
    Bind(wxEVT_LEFT_DOWN, &MainPanel::OnMouseLeftDown, this);
    Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainPanel::RefreshPanel, this, al_id::MAIN_PANEL_REFRESH);
    Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainPanel::UpdateActiveElements, this, al_id::MAIN_PANEL_UPDATE_PLAYERS_ACTIVE);
    Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainPanel::EnemyPickAccept, this, al_id::MAIN_PANEL_ENEMY_PICK_ACCEPT);
}

MainPanel::~MainPanel()
{

}

void MainPanel::InitUI()
{
    close_button    =   new MiniButton(this, ID_CLOSE_BUTTON, true, wxPoint(al_consts::SCREEN_WEIGHT - 312, 10), wxSize(25, 25));    close_button->Bind(wxEVT_BUTTON, &MainPanel::OnCloseButton, this);
    minimaze_button =   new MiniButton(this, ID_MINIMIZE_BUTTON, false, wxPoint(al_consts::SCREEN_WEIGHT - 347, 10), wxSize(25, 25));    minimaze_button->Bind(wxEVT_BUTTON, &MainPanel::OnMinimizeButton, this);

    player_one = new PlayerBadge();
    player_two = new PlayerBadge2();

    pick_ban_panel = new PickBanPanel(this);
    confirm_action = new CustomButton(this, wxID_ANY, "Confirm", wxPoint(300, 100), wxSize(117, 33), wxColour(48, 49, 71), wxColour(229, 231, 255), 11, wxColour(19, 21, 27));
    Connect(confirm_action->GetId(), wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(MainPanel::OnConfirmAction));

    for (int i = 0; i < 8; ++i) {
        player_box_vector.push_back(new PickBox());  
        enemy_box_vector.push_back(new PickBox());
        enemy_box_vector[i]->IsRight();
    }

    for (int i = 0; i < 3; ++i) {
        player_box_ban_vector.push_back(new PickBox());
        player_box_ban_vector[i]->IsBan();
        enemy_box_ban_vector.push_back(new PickBox());
        enemy_box_ban_vector[i]->IsBan();
    }

    wxBitmap pyroIcon = ResourceManager::GetIcon(       "Pyro");
    wxBitmap cryoIcon = ResourceManager::GetIcon(       "Cryo");
    wxBitmap electroIcon = ResourceManager::GetIcon(    "Electro");
    wxBitmap hydroIcon = ResourceManager::GetIcon(      "Hydro");
    wxBitmap geoIcon = ResourceManager::GetIcon(        "Geo");
    wxBitmap anemoIcon = ResourceManager::GetIcon(      "Anemo");
    wxBitmap dendroIcon = ResourceManager::GetIcon(     "Dendro");

    active_group = -2;
    wxSize section_size = wxSize(40, 40);
    section_buttons.push_back(new SectionButton(pyroIcon, wxDefaultPosition,     section_size, ELEMENT_PYRO));
    section_buttons.push_back(new SectionButton(cryoIcon, wxDefaultPosition,     section_size, ELEMENT_CRYO));
    section_buttons.push_back(new SectionButton(electroIcon, wxDefaultPosition,  section_size, ELEMENT_ELECTRO));
    section_buttons.push_back(new SectionButton(hydroIcon, wxDefaultPosition,    section_size, ELEMENT_HYDRO));
    section_buttons.push_back(new SectionButton(geoIcon, wxDefaultPosition,      section_size, ELEMENT_GEO));
    section_buttons.push_back(new SectionButton(anemoIcon, wxDefaultPosition,    section_size, ELEMENT_ANEMO));
    section_buttons.push_back(new SectionButton(dendroIcon, wxDefaultPosition,   section_size, ELEMENT_DENDRO));

    player_section_buttons.push_back(new SectionButton(wxBitmap(), wxDefaultPosition, section_size, PLAYER_ONE));
    player_section_buttons.push_back(new SectionButton(wxBitmap(), wxDefaultPosition,   section_size, PLAYER_TWO));

    wxSize size = GetSize();
    double size_x = size.GetWidth();
    double size_y = size.GetHeight();

    int section_posX = size_x / 2 - 470, section_posY = 130;
    for (size_t i = 0; i <= 6; i++)
    {
        wxPoint section_point = wxPoint(section_posX, section_posY);
        section_buttons[i]->SetPos(section_point);
        section_posX += 50;
    }

    section_posX += 30;
    for (size_t i = 0; i < 2; i++)
    {
        wxPoint section_point = wxPoint(section_posX, section_posY);
        player_section_buttons[i]->SetPos(section_point);
        section_posX += 50;
    }

}

void MainPanel::OnSize(wxSizeEvent& event)
{
    if (!IsBeingResized()) {
        wxSize size = GetSize();
        close_button->SetPosition(wxPoint(size.GetWidth() - 42, 15));
        minimaze_button->SetPosition(wxPoint(size.GetWidth() - 77, 15));
        Refresh(); 
        event.Skip(); 
    }
}

void MainPanel::InitTimers()
{
    player_one_time_left = 90;
    player_two_time_left = 90;

    player_one_timer.SetOwner(this, ID_PLAYER_ONE_TIMER);
    player_two_timer.SetOwner(this, ID_PLAYER_TWO_TIMER);

    player_one_timer.Start(1000);
    player_two_timer.Start(1000);
}

void MainPanel::OnPlayerOneTimer(wxTimerEvent& event)
{

}

void MainPanel::OnPlayerTwoTimer(wxTimerEvent& event)
{

}

bool MainPanel::IsBeingResized() {
    return wxGetKeyState(WXK_LEFT) || wxGetKeyState(WXK_RIGHT) || wxGetKeyState(WXK_UP) || wxGetKeyState(WXK_DOWN);
}


void MainPanel::OnPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();

    wxGraphicsContext* gc = wxGraphicsContext::Create(dc);
    if (!gc)
    {
        wxLogError("Failed to create wxGraphicsContext");
        return;
    }

    wxSize size = GetSize();
    double width = size.GetWidth();
    double height = size.GetHeight();
    double radius = 20;

    gc->SetBrush(wxBrush(al_colors::BACKGROUND_COLOR));
    gc->DrawRoundedRectangle(0, 0, width, height, radius);

    if (background_bitmap.IsOk())
    {
        gc->DrawBitmap(background_bitmap, 0, 11, width, height);
    }

    gc->DrawRectangle(0, 0, 237, height);
    gc->DrawRectangle(width - 235, 0, 237, height);

    player_one->Render(dc, wxPoint(-10, -10), wxSize(280, 54), DraftDataManager::getNickname(1));
    player_two->Render(dc, wxPoint(width - 270, -10), wxSize(280, 54), DraftDataManager::getNickname(2));

    for (auto el_b : section_buttons)
    {
        el_b->Render(gc);
    }

    for (auto el_b : player_section_buttons)
    {
        el_b->Render(gc);
    }

    int yOffset = 60; 
    for (int i = 0; i < player_box_vector.size(); ++i) {
        wxPoint position(-10, yOffset);  
        player_box_vector[i]->Render(dc, position, wxSize(240, 112));  
        yOffset += 112 + 6;
    }

    yOffset = 60;
    for (int i = 0; i < enemy_box_vector.size(); ++i) {
        wxPoint position(width - 230, yOffset);  
        enemy_box_vector[i]->Render(dc, position, wxSize(240, 112));  
        yOffset += 112 + 6;
    }

    int xOffset = 480;
    for (int i = 0; i < player_box_ban_vector.size(); ++i) {
        wxPoint position(xOffset, 10);
        player_box_ban_vector[i]->Render(dc, position, wxSize(60, 60));
        xOffset += 60 + 20;
    }

    xOffset = width - 700;
    for (int i = 0; i < enemy_box_ban_vector.size(); ++i) {
        wxPoint position(xOffset, 10);
        enemy_box_ban_vector[i]->Render(dc, position, wxSize(60, 60));
        xOffset += 60 + 20;
    }

    gc->SetBrush(wxBrush(wxColour(0, 0, 0, 0)));
    gc->SetPen(wxPen(wxColour(30, 37, 49), 2));
    gc->DrawRoundedRectangle(0, 0, width - 1, height - 1, radius);

    delete gc;

    event.Skip();
}

void MainPanel::OnCloseButton(wxCommandEvent& event)
{
    wxTopLevelWindow* parentFrame = dynamic_cast<wxTopLevelWindow*>(GetParent());
    if (parentFrame)
    {
        parentFrame->Close(true); 
    }
    std::exit(1);
}

void MainPanel::OnConfirmAction(wxCommandEvent& event)
{
    if (!ScriptManager::isOurPick()) { return; }

    TypeOfPick type_of_pick = ScriptManager::getCurrentActionType();
    int uiQueueIndex = ScriptManager::getCurrentPlayerUIQueue(type_of_pick);

    std::string char_name = pick_ban_panel->ConfirmSelection();
    if (char_name.empty()) { return; }

    if (!ScriptManager::Pick(char_name)) { return; }

    bool isSecondPick = (DraftDataManager::getTypeOfDraft() == "second_pick");

    if (type_of_pick == TypeOfPick::Ban) {
        auto& targetVector = isSecondPick ? enemy_box_ban_vector : player_box_ban_vector;
        int player_num = isSecondPick ? 1 : 2;
        if (uiQueueIndex < targetVector.size()) {  // Проверка выхода за границы
            targetVector[uiQueueIndex]->SetState(PickBoxState::Active);
            targetVector[uiQueueIndex]->SetCharacterBitmap(char_name);
            targetVector[uiQueueIndex]->SetConstalations(DraftDataManager::getCharacterConstellations(player_num, char_name));
        }
    }
    else if (type_of_pick == TypeOfPick::Pick) {
        auto& targetVector = isSecondPick ? enemy_box_vector : player_box_vector;
        int player_num = isSecondPick ? 2 : 1;
        if (uiQueueIndex < targetVector.size()) {  // Проверка выхода за границы
            targetVector[uiQueueIndex]->SetState(PickBoxState::Active);
            targetVector[uiQueueIndex]->SetCharacterBitmap(char_name);
            targetVector[uiQueueIndex]->SetConstalations(DraftDataManager::getCharacterConstellations(player_num,char_name));
        }
    }

    ScriptManager::IncreasePickQueue();
    pick_ban_panel->UpdatePickBoxes();
    UpdateActiveElements(event);
    Refresh();
}


void MainPanel::EnemyPickAccept(wxCommandEvent& event)
{
    if (ScriptManager::isOurPick()) { return; }

    TypeOfPick type_of_pick = ScriptManager::getCurrentActionType();
    int uiQueueIndex = ScriptManager::getCurrentEnemyUIQueue(type_of_pick);

    std::string char_name;
    if (type_of_pick == TypeOfPick::Ban) {
        char_name = DraftDataManager::getPlayerBan(2);
    }
    else {
        char_name = DraftDataManager::getPlayerPick(2);
    }
    if (char_name.empty()) { return; }

    bool isSecondPick = (DraftDataManager::getTypeOfDraft() == "second_pick");

    if (type_of_pick == TypeOfPick::Ban) {
        auto& targetVector = isSecondPick ? player_box_ban_vector : enemy_box_ban_vector;
        int player_num = isSecondPick ? 2 : 1;
        if (uiQueueIndex < targetVector.size()) {  // Проверка выхода за границы
            targetVector[uiQueueIndex]->SetState(PickBoxState::Active);
            targetVector[uiQueueIndex]->SetCharacterBitmap(char_name);
            targetVector[uiQueueIndex]->SetConstalations(DraftDataManager::getCharacterConstellations(player_num, char_name));
        }
    }
    else if (type_of_pick == TypeOfPick::Pick) {
        auto& targetVector = isSecondPick ? player_box_vector : enemy_box_vector;
        int player_num = isSecondPick ? 1 : 2;
        if (uiQueueIndex < targetVector.size()) {  // Проверка выхода за границы
            targetVector[uiQueueIndex]->SetState(PickBoxState::Active);
            targetVector[uiQueueIndex]->SetCharacterBitmap(char_name);
            targetVector[uiQueueIndex]->SetConstalations(DraftDataManager::getCharacterConstellations(player_num, char_name));
        }
    }

    ScriptManager::IncreaseEnemyQueue(type_of_pick);
    ScriptManager::IncreasePickQueue();
    pick_ban_panel->UpdatePickBoxes();
    UpdateActiveElements(event);
    Refresh();
}


void MainPanel::OnMinimizeButton(wxCommandEvent& event)
{
    wxTopLevelWindow* parentFrame = dynamic_cast<wxTopLevelWindow*>(GetParent());
    if (parentFrame)
    {
        parentFrame->Iconize(true); 
    }
}

void MainPanel::RefreshPanel(wxCommandEvent& event)
{
    Refresh();
}

void MainPanel::OnMouseLeftDown(wxMouseEvent& event)
{
    wxPoint mousePos = event.GetPosition();

    // Обработка кнопок элементов
    for (auto& button : section_buttons) {
        int group_id = button->OnMouseDown(mousePos);
        if (group_id >= 0) {
            if (active_element_group == group_id) {
                active_element_group = -1;  // Сброс фильтра
                button->OnMouseDown(wxPoint(0, 0));
                SetActiveGroup(active_element_group, active_player_group);
            }
            else {
                active_element_group = group_id;  // Устанавливаем новый фильтр
                SetActiveGroup(active_element_group, active_player_group);
            }
        }
    }

    // Обработка кнопок игроков
    for (auto& button : player_section_buttons) {
        int player_id = button->OnMouseDown(mousePos);
        if (player_id >= 0) {
            if (active_player_group == player_id) {
                active_player_group = -1;  // Сброс фильтра
                button->OnMouseDown(wxPoint(0, 0));
                SetActiveGroup(active_element_group, active_player_group);
            }
            else {
                active_player_group = player_id;  // Устанавливаем новый фильтр
                SetActiveGroup(active_element_group, active_player_group);
            }
        }
    }


    event.Skip();
}


void MainPanel::SetActiveGroup(int group_id, int player_id)
{
    std::string element_filter = "";
    int player_filter = -2;

    // Определяем фильтр элемента
    switch (group_id)
    {
    case ELEMENT_PYRO:
        element_filter = "Pyro";
        break;
    case ELEMENT_CRYO:
        element_filter = "Cryo";
        break;
    case ELEMENT_ELECTRO:
        element_filter = "Electro";
        break;
    case ELEMENT_HYDRO:
        element_filter = "Hydro";
        break;
    case ELEMENT_GEO:
        element_filter = "Geo";
        break;
    case ELEMENT_ANEMO:
        element_filter = "Anemo";
        break;
    case ELEMENT_DENDRO:
        element_filter = "Dendro";
        break;
    default:
        element_filter = "";
        player_filter = -2;
        break;
    }

    // Определяем фильтр игрока
    if (player_id == PLAYER_ONE) {
        player_filter = 1;
    }
    else if (player_id == PLAYER_TWO) {
        player_filter = 2;
    }


    // Применяем фильтры
    pick_ban_panel->SetElementFilter(element_filter);
    pick_ban_panel->SetPlayerFilter(player_filter); 
    pick_ban_panel->UpdateCharBoxes(); 
    Refresh();
}


void MainPanel::UpdateActivePlayers()
{
    if (DraftDataManager::getTypeOfDraft() == "first_pick") {
        player_one->SetActive(ScriptManager::isOurPick());
        player_two->SetActive(!ScriptManager::isOurPick());
    }
    else {
        player_one->SetActive(!ScriptManager::isOurPick());
        player_two->SetActive(ScriptManager::isOurPick());
    }
}

void MainPanel::UpdateActivePickBox()
{
    if (ScriptManager::isDraftComplete()) {
        std::cerr << "Draft is complete. No active pick box to update." << std::endl;
        return;
    }

    // Определяем текущий тип драфта
    bool isSecondPick = (DraftDataManager::getTypeOfDraft() == "second_pick");

    // Получаем текущий тип действия и владельца действия
    TypeOfPick currentAction = ScriptManager::getCurrentActionType();
    bool isPlayer = ScriptManager::isOurPick();

    // Определяем вектор для обновления и соответствующий индекс
    std::vector<PickBox*>* targetVector = nullptr;
    int uiQueueIndex = 0; // Индекс начинается с 0

    if (currentAction == TypeOfPick::Pick) {
        // Выбираем массив для пиков
        if (isSecondPick) {
            targetVector = isPlayer ? &enemy_box_vector : &player_box_vector;
            uiQueueIndex = isPlayer ? ScriptManager::getCurrentPlayerUIQueue(TypeOfPick::Pick)
                : ScriptManager::getCurrentEnemyUIQueue(TypeOfPick::Pick);
        }
        else {
            targetVector = isPlayer ? &player_box_vector : &enemy_box_vector;
            uiQueueIndex = isPlayer ? ScriptManager::getCurrentPlayerUIQueue(TypeOfPick::Pick)
                : ScriptManager::getCurrentEnemyUIQueue(TypeOfPick::Pick);
        }
    }
    else if (currentAction == TypeOfPick::Ban) {
        // Выбираем массив для банов
        if (isSecondPick) {
            targetVector = isPlayer ? &enemy_box_ban_vector : &player_box_ban_vector;
            uiQueueIndex = isPlayer ? ScriptManager::getCurrentPlayerUIQueue(TypeOfPick::Ban)
                : ScriptManager::getCurrentEnemyUIQueue(TypeOfPick::Ban);
        }
        else {
            targetVector = isPlayer ? &player_box_ban_vector : &enemy_box_ban_vector;
            uiQueueIndex = isPlayer ? ScriptManager::getCurrentPlayerUIQueue(TypeOfPick::Ban)
                : ScriptManager::getCurrentEnemyUIQueue(TypeOfPick::Ban);
        }
    }

    // Проверяем валидность вектора и индекса
    if (!targetVector || uiQueueIndex < 0 || uiQueueIndex >= targetVector->size()) {
        std::cerr << "Error: Invalid box selection or empty vector." << std::endl;
        return;
    }

    std::cout << "Updating PickBox at index: " << uiQueueIndex << " for "
        << (isPlayer ? "player" : "opponent") << "\n";

    // Обновляем состояние бокса
    PickBox* activeBox = (*targetVector)[uiQueueIndex];
    activeBox->SetState(PickBoxState::Action);
}

void MainPanel::UpdateActiveElements(wxCommandEvent& event)
{
    UpdateActivePickBox();
    UpdateActivePlayers(); 
}