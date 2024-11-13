#include "pickBanPanel.hpp"
#include "wx/dcbuffer.h"
#include <wx/graphics.h>

#include "../../ui_consts.h"
#include "../../ui_colors.h"
#include "../../panels_id.h"

#include "../../resources/resourceManager.hpp"
#include "../../../core/data_manager/dataManager.hpp"

const int BOX_WIDTH = 115;
const int BOX_HEIGHT = 100;
const int BOX_MARGIN_X = 20;
const int BOX_MARGIN_Y = 20;

const int PICK_BAN_POINT_X = 237;
const int PICK_BAN_POINT_Y = 180;

const int PICK_BAN_SIZE_X = 1378;
const int PICK_BAN_SIZE_Y = 800;

enum players {
    PLAYER_ONE = 1,
    PLAYER_TWO
};

wxBEGIN_EVENT_TABLE(PickBanPanel, wxPanel)
EVT_PAINT(PickBanPanel::OnPaint)
EVT_LEFT_DOWN(PickBanPanel::OnMouseClick)
wxEND_EVENT_TABLE()

PickBanPanel::PickBanPanel(wxWindow* parent)
    : wxPanel(parent, al_id_panel::PICK_BAN_PANEL, wxPoint(PICK_BAN_POINT_X, PICK_BAN_POINT_Y), wxSize(PICK_BAN_SIZE_X, PICK_BAN_SIZE_Y), wxBORDER_NONE)
{
    background_bitmap = ResourceManager::GetBackground();
    SetBackgroundStyle(wxBG_STYLE_PAINT);
    SetBackgroundColour(al_colors::BACKGROUND_COLOR);
    InitUI();
    UpdateCharBoxes();  
}

PickBanPanel::~PickBanPanel()
{

}

void PickBanPanel::InitUI()
{
    InitializeCharBoxes();
}

void PickBanPanel::InitializeCharBoxes()
{
    m_charBoxes.clear();
    int xPos = BOX_MARGIN_X;
    int yPos = BOX_MARGIN_Y;

    // Получаем данные игроков
    const auto& playerOneData = DraftDataManager::getPlayerData(PLAYER_ONE);
    const auto& playerTwoData = DraftDataManager::getPlayerData(PLAYER_TWO);

    // Создаём общий пул персонажей с учётом принадлежности к игрокам и элементов
    std::unordered_map<std::string, std::pair<OwnerLabel, std::string>> characterPool;

    // Заполняем пул персонажами обоих игроков
    for (const auto& character : playerOneData.charactersList) {
        if (characterPool.find(character.name) != characterPool.end()) {
            characterPool[character.name].first = OwnerLabel::Both;
        }
        else {
            characterPool[character.name] = { OwnerLabel::One, character.element };
        }
    }

    for (const auto& character : playerTwoData.charactersList) {
        auto it = characterPool.find(character.name);
        if (it != characterPool.end()) {
            it->second.first = OwnerLabel::Both;
        }
        else {
            characterPool[character.name] = { OwnerLabel::Two, character.element };
        }
    }

    // Создаём CharBox и добавляем их в кэш
    for (const auto& [name, data] : characterPool) {
        wxBitmap charImage = ResourceManager::GetCharacterImage(name);
        CharBox box(charImage, wxPoint(xPos, yPos), wxSize(BOX_WIDTH, BOX_HEIGHT), -1, name);
        box.SetOwnerLabel(data.first);
        box.SetElement(data.second);

        m_cachedCharBoxes.push_back(box); // Добавляем в кэш

        xPos += BOX_WIDTH + BOX_MARGIN_X;
        if (xPos + BOX_WIDTH > GetSize().GetWidth()) {
            xPos = BOX_MARGIN_X;
            yPos += BOX_HEIGHT + BOX_MARGIN_Y;
        }
    }
}

void PickBanPanel::UpdateCharBoxes()
{
    m_charBoxes.clear();

    int xPos = BOX_MARGIN_X;
    int yPos = BOX_MARGIN_Y;

    int panelWidth = GetSize().GetWidth();
    int boxWidth = BOX_WIDTH + BOX_MARGIN_X;

    int boxesPerRow = panelWidth / boxWidth;
    int currentBoxCount = 0;

    // Применяем фильтр к объектам из кэша и расставляем их в сетке
    for (auto& box : m_cachedCharBoxes) {
        // Проверяем, соответствует ли элемент фильтру
        if (!m_currentElementFilter.empty() && box.GetElement() != m_currentElementFilter) {
            continue;
        }

        // Устанавливаем позицию для текущего `CharBox`
        box.SetPosition(wxPoint(xPos, yPos));
        m_charBoxes.push_back(box);

        // Обновляем позиции для следующего `CharBox`
        xPos += boxWidth;
        currentBoxCount++;

        // Переход на следующую строку, если достигнут предел по количеству боксов в одной строке
        if (currentBoxCount >= boxesPerRow) {
            xPos = BOX_MARGIN_X;
            yPos += BOX_HEIGHT + BOX_MARGIN_Y;
            currentBoxCount = 0;
        }
    }

    selectedBoxIndex = -1;  // Сбрасываем выбор
    Refresh();
}



void PickBanPanel::OnPaint(wxPaintEvent& event)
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
    double radius = 0;

    gc->SetBrush(wxBrush(al_colors::BACKGROUND_COLOR));
    gc->DrawRoundedRectangle(0, 0, width, height, radius);

    if (background_bitmap.IsOk())
    {
        gc->DrawBitmap(background_bitmap, -240, -180, al_consts::SCREEN_WEIGHT, al_consts::SCREEN_HEIGHT);
    }

    for (auto& box : m_charBoxes) {
        box.Render(gc);
    }

    delete gc;

    event.Skip();
}

void PickBanPanel::OnMouseClick(wxMouseEvent& event)
{
    wxPoint mousePos = event.GetPosition();

    for (size_t i = 0; i < m_charBoxes.size(); ++i) {
        if (m_charBoxes[i].IsMouseOver(mousePos)) {
            if (selectedBoxIndex != -1) {
                m_charBoxes[selectedBoxIndex].Select(false);  
            }
            selectedBoxIndex = i;
            m_charBoxes[selectedBoxIndex].Select(true); 
            Refresh();
            break;
        }
    }
}

std::string PickBanPanel::ConfirmSelection()
{
    if (selectedBoxIndex != -1) {
        return m_charBoxes[selectedBoxIndex].GetCharacterName();
    }
    return "";  
}

void PickBanPanel::SetPlayerFilter(int player)
{
    m_currentPlayerFilter = player;
    UpdateCharBoxes(); // Перерисовываем боксы с новым фильтром
}

void PickBanPanel::SetElementFilter(const std::string& element)
{
    m_currentElementFilter = element;
    UpdateCharBoxes();
}