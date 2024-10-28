#include "mainPanel.hpp"

#include "wx/dcbuffer.h"
#include <wx/graphics.h>
#include <wx/wx.h>

#include "../ui_consts.h"
#include "../ui_colors.h"
#include "../methods_id.h"
#include "../panels_id.h"

#include "../../core/data_manager/dataManager.hpp"

#include "../resources/resourceManager.hpp"

wxBEGIN_EVENT_TABLE(MainPanel, wxPanel)
EVT_PAINT(MainPanel::OnPaint)
EVT_BUTTON(ID_CLOSE_BUTTON, MainPanel::OnCloseButton)
EVT_BUTTON(ID_MINIMIZE_BUTTON, MainPanel::OnMinimizeButton)
EVT_SIZE(MainPanel::OnSize)
EVT_LEFT_DOWN(MainPanel::OnMouseLeftDown)
wxEND_EVENT_TABLE()

MainPanel::MainPanel(wxWindow* parent)
    : wxPanel(parent, al_id_panel::MAIN_PANEL, wxDefaultPosition, wxSize(al_consts::SCREEN_WEIGHT, al_consts::SCREEN_HEIGHT), wxBORDER_NONE)
{
    background_bitmap = ResourceManager::GetBackground();
    SetBackgroundStyle(wxBG_STYLE_PAINT);
    SetBackgroundColour(al_colors::BACKGROUND_COLOR);
    InitUI();

    Bind(wxEVT_COMMAND_BUTTON_CLICKED, &MainPanel::RefreshPanel, this, al_id::MAIN_PANEL_REFRESH);
}

MainPanel::~MainPanel()
{

}

void MainPanel::InitUI()
{
    close_button    =   new MiniButton(this, ID_CLOSE_BUTTON, true, wxPoint(al_consts::SCREEN_WEIGHT - 312, 10), wxSize(25, 25));    close_button->Bind(wxEVT_BUTTON, &MainPanel::OnCloseButton, this);
    minimaze_button =   new MiniButton(this, ID_MINIMIZE_BUTTON, false, wxPoint(al_consts::SCREEN_WEIGHT - 347, 10), wxSize(25, 25));    minimaze_button->Bind(wxEVT_BUTTON, &MainPanel::OnMinimizeButton, this);

    player_one = new PlayerBadge();
    player_one->SetActive(true);
    player_two = new PlayerBadge2();

    for (int i = 0; i < 8; ++i) {
        player_box_vector.push_back(new PickBox());  
        enemy_box_vector.push_back(new PickBox());
    }

    wxBitmap pyroIcon = ResourceManager::GetIcon(       ICONS::PYRO);    
    wxBitmap cryoIcon = ResourceManager::GetIcon(       ICONS::CRYO);   
    wxBitmap electroIcon = ResourceManager::GetIcon(    ICONS::ELECTRO); 
    wxBitmap hydroIcon = ResourceManager::GetIcon(      ICONS::HYDRO);   
    wxBitmap geoIcon = ResourceManager::GetIcon(        ICONS::GEO);      
    wxBitmap anemoIcon = ResourceManager::GetIcon(      ICONS::ANEMO);  
    wxBitmap dendroIcon = ResourceManager::GetIcon(     ICONS::DENDRO); 

    section_buttons.push_back(new SectionButton(pyroIcon, wxDefaultPosition,     wxSize(64, 64), ELEMENT_PYRO));
    section_buttons.push_back(new SectionButton(cryoIcon, wxDefaultPosition,     wxSize(64, 64), ELEMENT_CRYO));
    section_buttons.push_back(new SectionButton(electroIcon, wxDefaultPosition,  wxSize(64, 64), ELEMENT_ELECTRO));
    section_buttons.push_back(new SectionButton(hydroIcon, wxDefaultPosition,    wxSize(64, 64), ELEMENT_HYDRO));
    section_buttons.push_back(new SectionButton(geoIcon, wxDefaultPosition,      wxSize(64, 64), ELEMENT_GEO));
    section_buttons.push_back(new SectionButton(anemoIcon, wxDefaultPosition,    wxSize(64, 64), ELEMENT_ANEMO));
    section_buttons.push_back(new SectionButton(dendroIcon, wxDefaultPosition,   wxSize(64, 64), ELEMENT_DENDRO));

    int section_posX = 300, section_posY = 100;
    for (auto el_b : section_buttons)
    {
        wxPoint section_point = wxPoint(section_posX, section_posY);
        el_b->SetPos(section_point);
        section_posX += 80;
    }

}

void MainPanel::OnSize(wxSizeEvent& event)
{
    if (!IsBeingResized()) {
        wxSize size = GetSize();

        // Перерасчет позиций кнопок
        close_button->SetPosition(wxPoint(size.GetWidth() - 42, 15));
        minimaze_button->SetPosition(wxPoint(size.GetWidth() - 77, 15));

        Refresh();  // Перерисовываем панель при изменении размера
        event.Skip();  // Продолжаем обработку события
    }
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

    int yOffset = 60; 
    for (int i = 0; i < player_box_vector.size(); ++i) {
        wxPoint position(-10, yOffset);  // Задаем позицию по X и фиксированную по Y
        player_box_vector[i]->Render(gc, position, wxSize(240, 112));  // Рендерим объект
        yOffset += 112 + 6;
    }

    yOffset = 60;
    for (int i = 0; i < player_box_vector.size(); ++i) {
        wxPoint position(width - 230, yOffset);  // Задаем позицию по X и фиксированную по Y
        enemy_box_vector[i]->Render(gc, position, wxSize(240, 112));  // Рендерим объект
        yOffset += 112 + 6;
    }

    delete gc;

    event.Skip();
}

void MainPanel::OnCloseButton(wxCommandEvent& event)
{
    wxTopLevelWindow* parentFrame = dynamic_cast<wxTopLevelWindow*>(GetParent());
    if (parentFrame)
    {
        parentFrame->Close(true); // Минимизация программы
    }
}

void MainPanel::OnMinimizeButton(wxCommandEvent& event)
{
    wxTopLevelWindow* parentFrame = dynamic_cast<wxTopLevelWindow*>(GetParent());
    if (parentFrame)
    {
        parentFrame->Iconize(true); // Минимизация программы
    }
}

void MainPanel::RefreshPanel(wxCommandEvent& event)
{
    Refresh();
}

void MainPanel::OnMouseLeftDown(wxMouseEvent& event)
{
    wxPoint mousePos = event.GetPosition();

    for (auto& button : section_buttons) {
        int group_id = button->OnMouseDown(mousePos);  // Проверяем каждую кнопку
        if (group_id >= 0) {  // Если нажата кнопка, переключаем активную группу
            SetActiveGroup(group_id);
            break;  // Можно выйти из цикла, если нашли нажатую кнопку
        }
    }

    event.Skip();
}

void MainPanel::SetActiveGroup(int group_id)
{
    switch (group_id)
    {
    case ELEMENT_PYRO:
        // Логика для Pyro
        break;
    case ELEMENT_CRYO:
        // Логика для Cryo
        break;
    case ELEMENT_ELECTRO:
        // Логика для Electro
        break;
    case ELEMENT_HYDRO:
        // Логика для Hydro
        break;
    case ELEMENT_GEO:
        // Логика для Geo
        break;
    case ELEMENT_ANEMO:
        // Логика для Anemo
        break;
    case ELEMENT_DENDRO:
        // Логика для Dendro
        break;
    default:
        break;
    }
    Refresh();  // Перерисовываем панель
}
