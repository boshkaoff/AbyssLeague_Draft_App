#include "mainPanel.hpp"

#include "wx/dcbuffer.h"
#include <wx/graphics.h>
#include <wx/wx.h>

#include <random>
#include <thread>

#include "../ui_consts.h"
#include "../ui_colors.h"
#include "../methods_id.h"
#include "../panels_id.h"

#include "../../core/script_manager/scriptManager.hpp"

#include "../resources/resourceManager.hpp"

#include "../../web/draft_cummunicator/draftCommunicator.hpp"

#include "../../core/logs/logs.h"

wxBEGIN_EVENT_TABLE(MainPanel, wxPanel)
EVT_PAINT(MainPanel::OnPaint)
EVT_BUTTON(ID_CLOSE_BUTTON, MainPanel::OnCloseButton)
EVT_BUTTON(ID_MINIMIZE_BUTTON, MainPanel::OnMinimizeButton)
EVT_SIZE(MainPanel::OnSize)
EVT_LEFT_UP(MainPanel::OnMouseLeftDown)
EVT_TIMER(wxID_ANY, MainPanel::OnPulseTimer)
wxEND_EVENT_TABLE()

MainPanel::MainPanel(wxWindow* parent)
    : wxPanel(parent, al_id_panel::MAIN_PANEL, wxDefaultPosition, wxSize(al_consts::SCREEN_WEIGHT, al_consts::SCREEN_HEIGHT), wxBORDER_NONE)
{
    background_bitmap = ResourceManager::GetBackground();
    SetBackgroundStyle(wxBG_STYLE_PAINT);
    SetBackgroundColour(al_colors::BACKGROUND_COLOR);
    DRAFT_MODE = DraftDataManager::GetModeType();
    InitUI();
    m_pulseTimer.SetOwner(this); 
    m_started = false; m_sendPing = false; m_draftEnded = false; m_pulseTimer.Start(120); 
    SetDoubleBuffered(true);
    if (DRAFT_MODE == DraftMode::DRAFT) {
        UpdateActivePlayers();
        UpdateActivePickBox();
    }
    Bind(wxEVT_LEFT_DOWN, &MainPanel::OnMouseLeftDown, this);
    Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainPanel::RefreshPanel, this, al_id::MAIN_PANEL_REFRESH);
    Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainPanel::UpdateActiveElements, this, al_id::MAIN_PANEL_UPDATE_PLAYERS_ACTIVE);
    Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainPanel::EnemyPickAccept, this, al_id::MAIN_PANEL_ENEMY_PICK_ACCEPT);
    Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainPanel::OnConfirmAction, this, al_id::MAIN_PANEL_OUR_PICK_ACCEPT);
    Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainPanel::DraftPrepared, this, al_id::MAIN_PANEL_DRAFT_PREPARED);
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

    if (DRAFT_MODE == DraftMode::EDIT)
        player_two->Hide();

    pick_ban_panel = new PickBanPanel(this);
    pick_ban_panel->Hide();

    if (DRAFT_MODE == DraftMode::EDIT)
        pick_ban_panel->SetEditMode();

    std::string buttonName;
    if (DRAFT_MODE == DraftMode::EDIT)
        buttonName = "Save";
    else
        buttonName = "Confirm";

    confirm_action = new CustomButton(
        this,
        wxID_ANY,
        buttonName,
        wxPoint(1250, 135),
        wxSize(117, 33),
        wxColour(48, 49, 71),
        wxColour(229, 231, 255),
        11, wxColour(19, 21, 27)
    );
    confirm_action->Hide();
    confirm_action->SetReenable();
    
    if (DRAFT_MODE == DraftMode::EDIT)
        Connect(confirm_action->GetId(), wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(MainPanel::OnSave));
    else
        Connect(confirm_action->GetId(), wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(MainPanel::OnConfirmAction));

    int btnWidth = 117;
    int btnHeight = 33;

    wxSize parentSize = this->GetClientSize();

    int posX = (parentSize.GetWidth() - btnWidth) / 2;
    int posY = (parentSize.GetHeight() - btnHeight) / 2;

    ready_button = new CustomButton(
        this,
        wxID_ANY,
        "Ready",
        wxPoint(posX, posY),
        wxSize(btnWidth, btnHeight),
        wxColour(48, 49, 71),
        wxColour(229, 231, 255),
        11,
        wxColour(19, 21, 27)
    );
    Connect(ready_button->GetId(), wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(MainPanel::OnReadyButton));

    if (DRAFT_MODE == DraftMode::EDIT)
        ready_button->Hide();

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

    m_timerPanel = new TimerPanel(this);
    m_timerPanel->SetSize(wxSize(300, 120));
    m_timerPanel->SetPosition(wxPoint((GetSize().GetWidth() - 300) / 2, -40));
    m_timerPanel->Hide();

    LOG_INFO("All done in init");
    if (DRAFT_MODE == DraftMode::EDIT) {
        pick_ban_panel->Show();
        confirm_action->Show();
        LOG_INFO("Creating special stuff for EDIT");
        // create other stuff

        std::vector<wxString> systems = { "AbyssLeague", "FightClub", "AbyssAscend" };
        m_SysChoseTabs = new SystemChooseTab(this, wxPoint(0, 50), systems, 200, 50);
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

bool MainPanel::IsBeingResized() {
    return wxGetKeyState(WXK_LEFT) || wxGetKeyState(WXK_RIGHT) || wxGetKeyState(WXK_UP) || wxGetKeyState(WXK_DOWN);
}


void MainPanel::OnPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();

    wxGraphicsRenderer* renderer = wxGraphicsRenderer::GetDirect2DRenderer();
    if (!renderer)
    {
        renderer = wxGraphicsRenderer::GetGDIPlusRenderer();
    }
    wxGraphicsContext* gc = renderer->CreateContext(dc);

    gc->SetInterpolationQuality(wxINTERPOLATION_BEST);

    wxSize size = GetSize();
    double width = size.GetWidth();
    double height = size.GetHeight();
    double radius = 20;

    gc->SetBrush(wxBrush(al_colors::BACKGROUND_COLOR));
    gc->DrawRoundedRectangle(0, 0, width, height, radius);

    gc->DrawRectangle(0, 0, 237, height);
    gc->DrawRectangle(width - 235, 0, 237, height);

    if (DRAFT_MODE == DraftMode::DRAFT) {
        if (!m_started && m_sendPing) {
            wxFont font(28, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, "Noto Sans JP");
            gc->SetFont(font, wxColour(229, 231, 255, 255));

            wxSize panelSize = GetClientSize();

            wxString text = "Waiting for opponent";

            double textWidth, textHeight;
            gc->GetTextExtent(text, &textWidth, &textHeight);

            double posX = (panelSize.GetWidth() - textWidth) / 2.0;
            double posY = (panelSize.GetHeight() - textHeight) / 2.0;

            gc->DrawText(text, posX, posY);

            delete gc;
            return;
        }
        else if (!m_started) {
            delete gc;
            return;
        }
    }

    if (background_bitmap.IsOk())
    {
        gc->DrawBitmap(background_bitmap, 0, 11, width, height);
    }

    if (DRAFT_MODE == DraftMode::DRAFT) {
        if (m_draftEnded) {
            wxFont font(28, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, "Noto Sans JP");
            gc->SetFont(font, wxColour(229, 231, 255, 255));

            wxSize panelSize = GetClientSize();

            wxString text = "Draft ended";

            double textWidth, textHeight;
            gc->GetTextExtent(text, &textWidth, &textHeight);

            double posX = (panelSize.GetWidth() - textWidth) / 2.0;
            double posY = (panelSize.GetHeight() - textHeight) / 2.0;

            gc->DrawText(text, posX, posY);
        }
    }

    player_one->Render(gc, wxPoint(-10, -10), wxSize(280, 54), DraftDataManager::getNickname(1));
    player_two->Render(gc, wxPoint(width - 270, -10), wxSize(280, 54), DraftDataManager::getNickname(2));

    gc->SetBrush(wxBrush(wxColour(19, 21, 27)));
    gc->DrawRoundedRectangle(240, 125, 1000, 50, 10);

    for (auto el_b : section_buttons)
    {
        el_b->Render(gc);
    }

    if (DRAFT_MODE == DraftMode::DRAFT) {
        for (auto el_b : player_section_buttons)
        {
            el_b->Render(gc);
        }
    }

    if (DRAFT_MODE == DraftMode::DRAFT) {
        int yOffset = 60;
        for (int i = 0; i < player_box_vector.size(); ++i) {
            wxPoint position(-10, yOffset);
            player_box_vector[i]->Render(gc, position, wxSize(240, 112));
            yOffset += 112 + 6;
        }

        yOffset = 60;
        for (int i = 0; i < enemy_box_vector.size(); ++i) {
            wxPoint position(width - 230, yOffset);
            enemy_box_vector[i]->Render(gc, position, wxSize(240, 112));
            yOffset += 112 + 6;
        }

        int xOffset = 480;
        for (int i = 0; i < player_box_ban_vector.size(); ++i) {
            wxPoint position(xOffset, 10);
            player_box_ban_vector[i]->Render(gc, position, wxSize(60, 60));
            xOffset += 60 + 20;
        }

        xOffset = width - 700;
        for (int i = 0; i < enemy_box_ban_vector.size(); ++i) {
            wxPoint position(xOffset, 10);
            enemy_box_ban_vector[i]->Render(gc, position, wxSize(60, 60));
            xOffset += 60 + 20;
        }
    }

    // RENDER ALL STUFF FOR EDIT

    if (DRAFT_MODE == DraftMode::EDIT) {
        //m_SysChoseTabs->Render(gc);
    }

    //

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

    bool isSecondPick = (DraftDataManager::getTypeOfDraft() == "second_pick");

    std::string char_name;

    int playerEstimatedTime = isSecondPick ? m_timerPanel->GetPlayer2Time() : m_timerPanel->GetPlayer1Time();

    if (playerEstimatedTime == 0) {

        auto characterList = isSecondPick ? DraftDataManager::getCharacterList(2) : DraftDataManager::getCharacterList(1);

        if (!characterList.empty())
        {

            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<size_t> dist(0, characterList.size() - 1);

            size_t randomIndex = dist(gen);
            char_name = characterList[randomIndex].name;
        }

    }
    else {
        char_name = pick_ban_panel->ConfirmSelection();
        if (char_name.empty()) {
            return;
        }
    }

    if (!DraftDataManager::isCharacterAvailable(char_name)) {
        std::cerr << "Character " << char_name << " is not available in the pool.\n";
        return;
    }

    if (!ScriptManager::Pick(char_name)) { return; }

    if (type_of_pick == TypeOfPick::Ban) {
        auto& targetVector = isSecondPick ? enemy_box_ban_vector : player_box_ban_vector;
        int player_num = isSecondPick ? 1 : 2;
        if (uiQueueIndex < targetVector.size()) {  
            targetVector[uiQueueIndex]->SetState(PickBoxState::Active);
            targetVector[uiQueueIndex]->SetCharacterBitmap(char_name);
            targetVector[uiQueueIndex]->SetConstalations(DraftDataManager::getCharacterConstellations(player_num, char_name));
        }
    }
    else if (type_of_pick == TypeOfPick::Pick) {
        auto& targetVector = isSecondPick ? enemy_box_vector : player_box_vector;
        int player_num = isSecondPick ? 2 : 1;
        if (uiQueueIndex < targetVector.size()) { 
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

void MainPanel::OnSave(wxCommandEvent& event)
{
    LOG_INFO("SAVED STUFF");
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
        if (uiQueueIndex < targetVector.size()) {  
            targetVector[uiQueueIndex]->SetState(PickBoxState::Active);
            targetVector[uiQueueIndex]->SetCharacterBitmap(char_name);
            targetVector[uiQueueIndex]->SetConstalations(DraftDataManager::getCharacterConstellations(player_num, char_name));
        }
    }
    else if (type_of_pick == TypeOfPick::Pick) {
        auto& targetVector = isSecondPick ? player_box_vector : enemy_box_vector;
        int player_num = isSecondPick ? 1 : 2;
        if (uiQueueIndex < targetVector.size()) { 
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

void MainPanel::OnReadyButton(wxCommandEvent& event)
{

#ifndef DEBUG_MY_OWN

    std::thread([this]() 
        {
            if (DraftCommunicator::SendPing()) {
            }
            else {
                wxLogError("Error while sending ready state, SEND TIKET TO DEVELOPERS!!! EXITING");
                //std::exit(1);
            }
        }).detach();

#else

    DraftPrepared(event);

#endif

    m_sendPing = true;
    ready_button->Hide();
    Refresh();
}

void MainPanel::DraftPrepared(wxCommandEvent& event)
{

    if (!m_started) {

        pick_ban_panel->Show();
        confirm_action->Show();
        m_timerPanel->Show();
        UpdateActivePlayers();
        UpdateActivePickBox();
        m_started = true;
    }

}

void MainPanel::DraftEnded()
{
    DraftDataManager::setDraftEnd(true);
    pick_ban_panel->Hide();
    confirm_action->Hide();
    m_timerPanel->Hide();
}

void MainPanel::OnPulseTimer(wxTimerEvent& event)
{

    wxLongLong now = wxGetLocalTimeMillis();
    m_pulseAlpha = 12 + 12 * sin(now.ToDouble() * 0.005);

    for (auto& box : player_box_vector) {
        if (box->GetState() == PickBoxState::Action) {
            wxRect rect(box->GetPosition(), box->GetSize());
            box->SetAlpha(m_pulseAlpha);
            RefreshRect(rect);   
            return;
        }
    }

    for (auto& box : enemy_box_vector) {
        if (box->GetState() == PickBoxState::Action) {
            wxRect rect(box->GetPosition(), box->GetSize());
            box->SetAlpha(m_pulseAlpha);
            RefreshRect(rect);
            return;
        }
    }

    for (auto& box : player_box_ban_vector) {
        if (box->GetState() == PickBoxState::Action) {
            wxRect rect(box->GetPosition(), box->GetSize());
            box->SetAlpha(m_pulseAlpha);
            RefreshRect(rect);
            return;
        }
    }

    for (auto& box : enemy_box_ban_vector) {
        if (box->GetState() == PickBoxState::Action) {
            wxRect rect(box->GetPosition(), box->GetSize());
            box->SetAlpha(m_pulseAlpha);
            RefreshRect(rect);
            return;
        }
    }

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

    LOG_INFO("EVENT MOUSE FOWN MAINPANEL");

    // Обработка кнопок элементов
    for (auto& button : section_buttons) {
        int group_id = button->OnMouseDown(mousePos);
        if (group_id >= 0) {
            if (active_element_group == group_id) {
                active_element_group = -1;  
                button->SetPressed(false);
                SetActiveGroup(active_element_group, active_player_group);
            }
            else {

                for (auto& btn2 : section_buttons) {
                    btn2->SetPressed(false);
                }

                active_element_group = group_id;  
                button->SetPressed(true);

                SetActiveGroup(active_element_group, active_player_group);
            }
        }
    }

    for (auto& button : player_section_buttons) {
        int player_id = button->OnMouseDown(mousePos);
        if (player_id >= 0) {
            if (active_player_group == player_id) {
                active_player_group = -1;  // Сброс фильтра
                button->SetPressed(false);
                SetActiveGroup(active_element_group, active_player_group);
            }
            else {

                for (auto& btn2 : player_section_buttons) {
                    btn2->SetPressed(false);
                }

                active_player_group = player_id;  
                button->SetPressed(true);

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

    if (player_id == PLAYER_ONE) {
        player_filter = 1;
    }
    else if (player_id == PLAYER_TWO) {
        player_filter = 2;
    }

    pick_ban_panel->SetElementFilter(element_filter);
    pick_ban_panel->SetPlayerFilter(player_filter); 
    pick_ban_panel->UpdateCharBoxes(); 
    Refresh();
}

void MainPanel::UpdateActivePlayers()
{
    bool isSecondPick = (DraftDataManager::getTypeOfDraft() == "second_pick");
    bool ourPick = ScriptManager::isOurPick();

    int timerAmount = 80;

    if (!isSecondPick) {
        player_one->SetActive(ourPick);
        player_two->SetActive(!ourPick);

        if (ourPick)
        {
            m_timerPanel->StopTimerForPlayer2();
            m_timerPanel->SetTimeLeftPlayer1(timerAmount);
            m_timerPanel->SetPlayer1Active(true);
            m_timerPanel->SetPlayer2Active(false);
            m_timerPanel->StartTimerForPlayer1();
        }
        else
        {
            m_timerPanel->StopTimerForPlayer1();
            m_timerPanel->SetTimeLeftPlayer2(timerAmount);
            m_timerPanel->SetPlayer1Active(false);
            m_timerPanel->SetPlayer2Active(true);
            m_timerPanel->StartTimerForPlayer2();
        }
    }
    else {
        player_one->SetActive(!ourPick);
        player_two->SetActive(ourPick);
        if (ourPick)
        {
            m_timerPanel->StopTimerForPlayer1();
            m_timerPanel->SetTimeLeftPlayer2(timerAmount);
            m_timerPanel->SetPlayer1Active(false);
            m_timerPanel->SetPlayer2Active(true);
            m_timerPanel->StartTimerForPlayer2();
        }
        else
        {
            m_timerPanel->StopTimerForPlayer2();
            m_timerPanel->SetTimeLeftPlayer1(timerAmount);
            m_timerPanel->SetPlayer1Active(true);
            m_timerPanel->SetPlayer2Active(false);
            m_timerPanel->StartTimerForPlayer1();
        }
    }
}

void MainPanel::UpdateActivePickBox()
{
    if (ScriptManager::isDraftComplete()) {
        m_draftEnded = true;
        DraftEnded();
        Refresh();
        return;
    }

    // Определяем текущий тип драфта
    bool isSecondPick = (DraftDataManager::getTypeOfDraft() == "second_pick");

    // Получаем текущий тип действия и владельца действия
    TypeOfPick currentAction = ScriptManager::getCurrentActionType();
    bool isPlayer = ScriptManager::isOurPick();

    std::vector<PickBox*>* targetVector = nullptr;
    int uiQueueIndex = 0; 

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