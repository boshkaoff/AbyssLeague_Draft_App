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

    // Цвет для выбранного состояния
    if (m_isSelected) {
        backgroundColor = wxColour(120, 120, 160); // Светлый оттенок для выбранного
    }

    gc->SetBrush(wxBrush(backgroundColor));
    gc->SetPen(*wxTRANSPARENT_PEN);

    wxGraphicsPath path = gc->CreatePath();
    path.AddRoundedRectangle(m_position.x, m_position.y, m_size.x, m_size.y, 10);
    gc->FillPath(path);

    if (m_characterImage.IsOk())
    {
        wxSize charImageSize(64, 64);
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
    const auto& pickedList = DraftDataManager::getCharacterPickList(m_group_id);
    const auto& bannedList = DraftDataManager::getCharacterBanList(m_group_id);

    if (std::find(pickedList.begin(), pickedList.end(), m_charName) != pickedList.end()) {
        m_status = CharacterStatus::Picked;
    }
    else if (std::find(bannedList.begin(), bannedList.end(), m_charName) != bannedList.end()) {
        m_status = CharacterStatus::Banned;
    }
    else {
        m_status = CharacterStatus::Available;
    }
}

void CharBox::Select(bool isSelected)
{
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

bool CharBox::IsMouseOver(const wxPoint& mousePos) const
{
    return mousePos.x >= m_position.x && mousePos.x <= m_position.x + m_size.x &&
        mousePos.y >= m_position.y && mousePos.y <= m_position.y + m_size.y;
}
