#include "charBox.hpp"
#include "../../core/data_manager/dataManager.hpp"

CharBox::CharBox(const wxBitmap& characterImage, const wxPoint& position, const wxSize& size, int group_id, const std::string& charName)
    : m_characterImage(characterImage), m_position(position), m_size(size), m_group_id(group_id), m_charName(charName)
{
    UpdateStatus();
}

void CharBox::Render(wxGraphicsContext* gc)
{
    wxColour backgroundColor = (m_status == CharacterStatus::Picked || m_status == CharacterStatus::Banned)
        ? wxColour(80, 80, 80)  // Серый для неактивных
        : wxColour(14, 16, 20); // Обычный цвет

    m_glowColor = (m_status == CharacterStatus::Picked || m_status == CharacterStatus::Banned)
        ? wxColour(80, 80, 80)  // Серый для неактивных
        : wxColour(48, 49, 71); // Обычный цвет

    // Цвет для выбранного состояния
    if (m_isSelected || m_status != CharacterStatus::Available) {
        RenderGlow(gc);
    }

    gc->SetBrush(wxBrush(backgroundColor));
    gc->SetPen(*wxTRANSPARENT_PEN);

    wxGraphicsPath path = gc->CreatePath();
    path.AddRoundedRectangle(m_position.x, m_position.y, m_size.x, m_size.y, 10);
    gc->FillPath(path);

    if (m_characterImage.IsOk())
    {
        wxSize charImageSize(m_characterImage.GetWidth(), m_characterImage.GetHeight());
        wxPoint charImagePos(m_position.x + (m_size.x - charImageSize.x) / 2, m_position.y + (m_size.y - charImageSize.y) / 2);
        gc->DrawBitmap(m_characterImage, charImagePos.x, charImagePos.y, charImageSize.x, charImageSize.y);
    }

    gc->SetFont(wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL), *wxWHITE);
    if (m_ownerLabel_one && m_ownerLabel_two) {
        gc->DrawText("Both Players", m_position.x + 10, m_position.y + 30);
    }
    else if (m_ownerLabel_one) {
        gc->DrawText("Player 1", m_position.x + 10, m_position.y + 30);
    }
    else if (m_ownerLabel_two) {
        gc->DrawText("Player 2", m_position.x + 10, m_position.y + 30);
    }

    gc->DrawText(m_charName, m_position.x + 10, m_position.y + 10);
}

void CharBox::UpdateStatus()
{
    const auto& pickedList = DraftDataManager::getCharacterPickList(1);
    const auto& bannedList = DraftDataManager::getCharacterBanList(1);

    if (std::find(pickedList.begin(), pickedList.end(), m_charName) != pickedList.end()) {
        m_status = CharacterStatus::Picked;
        std::cout << "Picked " << m_charName << std::endl;
    }
    else if (std::find(bannedList.begin(), bannedList.end(), m_charName) != bannedList.end()) {
        m_status = CharacterStatus::Banned;
        m_isSelected = false;
        std::cout << "Banned " << m_charName << std::endl;
    }
    else {
        m_status = CharacterStatus::Available;
        std::cout << "Available " << m_charName << std::endl;
    }
}

void CharBox::Select(bool isSelected)
{
    if (m_status != CharacterStatus::Available) { 
        m_isSelected = false;
        std::cout << "m_is sle";
        return;
    }
    m_isSelected = isSelected;
}

bool CharBox::IsSelected() const
{
    return m_isSelected;
}

std::string CharBox::GetCharacterName() const
{
    return m_charName;
}

void CharBox::SetOwnerLabel(const OwnerLabel ownerLabel)
{
    m_ownerLabel_one = (ownerLabel == OwnerLabel::One || ownerLabel == OwnerLabel::Both);
    m_ownerLabel_two = (ownerLabel == OwnerLabel::Two || ownerLabel == OwnerLabel::Both);
}

void CharBox::SetElement(std::string element)
{
    m_charElement = element;
}

void CharBox::SetPosition(wxPoint point)
{
    m_position = point;
}

void CharBox::SetInactive()
{
    m_isSelected = false;
}

bool CharBox::isActive() const
{
    if (m_status == CharacterStatus::Available) {
        return true;
    }
    else {
        return false;
    }
}

void CharBox::RenderGlow(wxGraphicsContext* gc)
{
    const int numIterations = 20;  // Количество итераций для свечения
    const int maxGlowOffset = 15;  // Максимальный размер свечения

    for (int i = 0; i < numIterations; ++i)
    {
        double factor = static_cast<double>(i) / numIterations;  // Коэффициент для уменьшения альфа-канала и смещения
        int offset = static_cast<int>(maxGlowOffset * factor);  // Увеличение радиуса свечения
        int alpha = static_cast<int>(20 * (1.0 - factor));  // Плавное уменьшение прозрачности (альфа)

        wxColour glowColorWithAlpha(m_glowColor.Red(), m_glowColor.Green(), m_glowColor.Blue(), alpha);
        gc->SetBrush(wxBrush(glowColorWithAlpha));

        // Создание пути для увеличенного закругленного прямоугольника
        wxGraphicsPath glowPath = gc->CreatePath();
        glowPath.AddRoundedRectangle(
            m_position.x - offset, m_position.y - offset,  // Смещение за границы основного объекта
            m_size.x + 2 * offset, m_size.y + 2 * offset,  // Увеличенный размер
            10 + offset);  // Увеличенный радиус закругления
        gc->FillPath(glowPath);
    }
}

bool CharBox::IsMouseOver(const wxPoint& mousePos) const
{
    return mousePos.x >= m_position.x && mousePos.x <= m_position.x + m_size.x &&
        mousePos.y >= m_position.y && mousePos.y <= m_position.y + m_size.y;
}

