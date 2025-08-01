#include "pickBanPanel.hpp"
#include "wx/dcbuffer.h"
#include <wx/graphics.h>

#include "../../ui_consts.h"
#include "../../ui_colors.h"
#include "../../panels_id.h"

#include "../../resources/resourceManager.hpp"
#include "../../../core/data_manager/dataManager.hpp"
#include "../../../core/logs/logs.h"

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
EVT_MOUSEWHEEL(PickBanPanel::OnMouseWheel)
EVT_KEY_DOWN(PickBanPanel::OnKeyDown)
wxEND_EVENT_TABLE()

PickBanPanel::PickBanPanel(wxWindow* parent)
    : wxPanel(parent, al_id_panel::PICK_BAN_PANEL, wxPoint(PICK_BAN_POINT_X, PICK_BAN_POINT_Y), wxSize(PICK_BAN_SIZE_X, PICK_BAN_SIZE_Y), wxBORDER_NONE),
    m_scrollTimer(this)
{
    background_bitmap = ResourceManager::GetBackground();
    SetBackgroundStyle(wxBG_STYLE_PAINT);
    SetBackgroundColour(al_colors::BACKGROUND_COLOR);

    InitUI();
    UpdateCharBoxes();  

    m_scrollTimer.SetOwner(this);
    Bind(wxEVT_TIMER, &PickBanPanel::OnScrollTimer, this);

    // Установка фокуса для обработки клавиш
    SetFocus();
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
        wxBitmap charImage = ResourceManager::GetCharacterImageICO(name);
        wxBitmap elementIcon = ResourceManager::GetIcon(data.second);
        CharBox box(charImage, elementIcon, wxPoint(xPos, yPos), wxSize(BOX_WIDTH, BOX_HEIGHT), -1, name);
        box.SetOwnerLabel(data.first);
        box.SetElement(data.second);

        int numberOfConsts = DraftDataManager::getCharacterConstellations(1, name);
        box.SetLeftConsts(numberOfConsts);
        numberOfConsts = DraftDataManager::getCharacterConstellations(2, name);
        box.SetRightConsts(numberOfConsts);

        m_cachedCharBoxes.push_back(box); // Добавляем в кэш

        xPos += BOX_WIDTH + BOX_MARGIN_X;
        if (xPos + BOX_WIDTH > GetSize().GetWidth()) {
            xPos = BOX_MARGIN_X;
            yPos += BOX_HEIGHT + BOX_MARGIN_Y;
        }
    }

    // Установка максимального смещения
    int contentHeight = yPos + BOX_HEIGHT + BOX_MARGIN_Y;
    m_maxScrollOffset = std::max(0, contentHeight - GetClientSize().GetHeight());
}

void PickBanPanel::UpdateCharBoxes()
{
    m_charBoxes.clear();
    std::cout << "m_charBoxes clear" << std::endl;

    int xPos = BOX_MARGIN_X;
    int yPos = BOX_MARGIN_Y;

    int panelWidth = GetSize().GetWidth();
    int boxWidth = BOX_WIDTH + BOX_MARGIN_X;

    int boxesPerRow = panelWidth / boxWidth;
    int currentBoxCount = 0;

    std::sort(m_cachedCharBoxes.begin(), m_cachedCharBoxes.end(), [this](const CharBox& a, const CharBox& b) {

        int orderA = elementOrder.count(a.GetElement()) ? elementOrder.at(a.GetElement()) : 999;
        int orderB = elementOrder.count(b.GetElement()) ? elementOrder.at(b.GetElement()) : 999;

        if (orderA != orderB)
            return orderA < orderB;

        //if (a.GetRarity() != b.GetRarity()) {
        //    return a.GetRarity() > b.GetRarity(); // Сначала 5★, потом 4★
        //}

        return a.GetCharacterName() < b.GetCharacterName(); 
        });

    // Применяем фильтр к объектам из кэша и расставляем их в сетке
    for (auto& box : m_cachedCharBoxes) {
        // Проверяем, соответствует ли элемент фильтру
        if (!m_currentElementFilter.empty() && box.GetElement() != m_currentElementFilter) {
            continue;
        }

        // Проверяем, соответствует ли игрок фильтру игрока
        if (m_currentPlayerFilter != -2 && !box.GetOwner(m_currentPlayerFilter)) {
            continue;
        }

        // Устанавливаем позицию для текущего `CharBox`
        box.SetInactive();
        box.SetPosition(wxPoint(xPos, yPos));
        m_charBoxes.push_back(&box);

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

    // Обновляем максимальное смещение после изменения количества боксов
    int contentHeight = yPos + BOX_HEIGHT + BOX_MARGIN_Y;
    m_maxScrollOffset = std::max(0, contentHeight - GetClientSize().GetHeight());

    // Корректируем целевое и текущее смещение
    m_targetScrollOffset = std::clamp(m_targetScrollOffset, 0, m_maxScrollOffset);
    m_scrollOffset = std::clamp(m_scrollOffset, 0, m_maxScrollOffset);

    selectedBoxIndex = -1;  // Сбрасываем выбор
    Refresh();
}

void PickBanPanel::OnPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();

    wxGraphicsRenderer* renderer = wxGraphicsRenderer::GetDirect2DRenderer();
    if (!renderer)
    {
        // Если Direct2D недоступен, используем GDI+
        renderer = wxGraphicsRenderer::GetGDIPlusRenderer();
    }
    wxGraphicsContext* gc = renderer->CreateContext(dc);

    gc->SetInterpolationQuality(wxINTERPOLATION_BEST);

    wxSize size = GetSize();
    double width = size.GetWidth();
    double height = size.GetHeight();

    gc->SetBrush(wxBrush(al_colors::BACKGROUND_COLOR));
    gc->DrawRectangle(0, 0, width, height);

    if (background_bitmap.IsOk())
    {
        gc->DrawBitmap(background_bitmap, -240, -180, al_consts::SCREEN_WEIGHT, al_consts::SCREEN_HEIGHT);
    }

    gc->PushState();
    gc->Translate(0, -m_scrollOffset);

    for (auto& box : m_charBoxes) {
        box->Render(gc);
    }

    gc->PopState();

    delete gc;
}



void PickBanPanel::OnMouseClick(wxMouseEvent& event)
{
    wxPoint mousePos = event.GetPosition();
    // Корректируем позицию мыши с учетом скролла
    mousePos.y += m_scrollOffset;

    if (!m_isEditMode) {
        for (size_t i = 0; i < m_charBoxes.size(); ++i) {
            if (m_charBoxes[i]->IsMouseOver(mousePos) && m_charBoxes[i]->isActive()) {
                if (selectedBoxIndex != -1) {
                    m_charBoxes[selectedBoxIndex]->Select(false);
                }
                selectedBoxIndex = i;
                m_charBoxes[selectedBoxIndex]->Select(true);
                break;
                Refresh();
            }
        }
    }
    else {
        for (size_t i = 0; i < m_charBoxes.size(); ++i) {
            if (m_charBoxes[i]->IsMouseOver(mousePos)) {
                if (!m_charBoxes[i]->IsGray()) {
                    m_charBoxes[i]->SetGray();
                    LOG_INFO("Setting gray");
                }
                else {
                    m_charBoxes[i]->SetNotGray();
                    LOG_INFO("Setting not gray");
                }
                Refresh(); 
                break;
            }
        }
    }
    Refresh();
}


std::string PickBanPanel::ConfirmSelection()
{
    if (selectedBoxIndex != -1) {

        auto returnStr = m_charBoxes[selectedBoxIndex]->GetCharacterName();
        selectedBoxIndex = -1;
        
        return returnStr;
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

void PickBanPanel::UpdatePickBoxes()
{
    for (auto& c_b : m_cachedCharBoxes) {
        c_b.UpdateStatus();
    }
    Refresh();
}

void PickBanPanel::ResetChoose()
{
    selectedBoxIndex = -1;

    for (size_t i = 0; i < m_charBoxes.size(); i++) {
        m_charBoxes[i]->Select(false);
    }

    Refresh();
}

void PickBanPanel::SetEditMode()
{
    m_isEditMode = true;
    for (size_t i = 0; i < m_charBoxes.size(); i++) {
        m_charBoxes[i]->SetEditMode();
    }
}


void PickBanPanel::OnMouseWheel(wxMouseEvent& event)
{
    int delta = event.GetWheelRotation();
    int step = 40;

    m_scrollOffset -= (delta / 120) * step;
    m_scrollOffset = std::clamp(m_scrollOffset, 0, m_maxScrollOffset);

    Refresh();
}

void PickBanPanel::OnScrollTimer(wxTimerEvent& event)
{
    if (m_scrollOffset == m_targetScrollOffset)
    {
        m_scrollTimer.Stop();
        return;
    }

    int delta = m_targetScrollOffset - m_scrollOffset;
    int step = delta / 2; // Уменьшаем делитель для ускорения скроллинга

    if (step == 0)
        step = (delta > 0) ? 1 : -1;

    m_scrollOffset += step;
    Refresh();
    event.Skip();
}

void PickBanPanel::OnKeyDown(wxKeyEvent& event)
{
    int keyCode = event.GetKeyCode();
    int step = 30;

    if (keyCode == WXK_UP) {
        m_scrollOffset -= step;
    }
    else if (keyCode == WXK_DOWN) {
        m_scrollOffset += step;
    }

    m_scrollOffset = std::clamp(m_scrollOffset, 0, m_maxScrollOffset);
    Refresh();
    event.Skip();
}