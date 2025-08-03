#include "charBox.hpp"
#include "../../core/data_manager/dataManager.hpp"

#include "../../core/logs/logs.h"

CharBox::CharBox(const wxBitmap& characterImage, const wxBitmap& elementIcon, const wxPoint& position, const wxSize& size, int group_id, const std::string& charName)
    : m_characterImage(characterImage), m_elementIcon(elementIcon), m_position(position), m_size(size), m_group_id(group_id), m_charName(charName)
{
    UpdateStatus();
}

void CharBox::Render(wxGraphicsContext* gc)
{
    wxColour backgroundColor;
    if (m_status == CharacterStatus::Picked || m_status == CharacterStatus::Banned) {
        backgroundColor = wxColour(169, 169, 169); 
        m_glowColor = wxColour(200, 200, 200); 
    }
    else {
        backgroundColor = wxColour(48, 49, 71);
        m_glowColor = wxColour(71, 168, 232);
    }

    if (m_isEditMode) {
        if (m_isActiveForEdit) {
            backgroundColor = wxColour(48, 49, 71);
            m_glowColor = wxColour(71, 168, 232);
        }
        else {
            backgroundColor = wxColour(6, 18, 22);
            m_glowColor = wxColour(200, 200, 200);
        }
    }

    if (m_isEditMode && m_isActiveForEdit)
        RenderGlow(gc);

    // Цвет для выбранного состояния
    if (m_isSelected || m_status != CharacterStatus::Available) {
        RenderGlow(gc);
    }

    gc->SetBrush(wxBrush(backgroundColor));
    gc->SetPen(*wxTRANSPARENT_PEN);
    gc->DrawRoundedRectangle(m_position.x, m_position.y, m_size.x, m_size.y, 10);

    if (m_characterImage.IsOk())
    {
        if (!m_imageResized)
        {
            wxImage characterImage = m_characterImage.ConvertToImage();
            wxImage resizedImage = characterImage.Rescale(128, 128, wxIMAGE_QUALITY_HIGH);
            m_resizedCharacterImageOriginal = wxBitmap(resizedImage);
            m_resizedCharacterImage = m_resizedCharacterImageOriginal;
            m_imageResized = true;
        }

        if (!m_imageGray && (m_status == CharacterStatus::Picked || m_status == CharacterStatus::Banned)) {
            wxImage characterImage = m_resizedCharacterImage.ConvertToImage();
            characterImage = characterImage.ConvertToGreyscale(); 
            m_resizedCharacterImage = wxBitmap(characterImage);
            m_imageGray = true;
        }

        if (m_isEditMode) {
            if (m_isActiveForEdit) {
                m_resizedCharacterImage = m_resizedCharacterImageOriginal;
            }
            else {
                wxImage grayImage = m_resizedCharacterImageOriginal.ConvertToImage();
                grayImage = grayImage.ConvertToGreyscale();
                m_resizedCharacterImage = wxBitmap(grayImage);
            }
        }

        wxPoint charImagePos(m_position.x + 7.5, m_position.y);
        gc->DrawBitmap(m_resizedCharacterImage, charImagePos.x, charImagePos.y, m_size.y, m_size.y);
    }

    if (m_elementIcon.IsOk())
    {
        if (!m_iconResized)
        {
            wxImage elementIcon = m_elementIcon.ConvertToImage();
            wxImage resizedIcon = elementIcon.Rescale(32, 32, wxIMAGE_QUALITY_HIGH);
            m_resizedElementIcon = wxBitmap(resizedIcon);
            m_iconResized = true;
        }
        wxPoint charImagePos(m_position.x + 3.5, m_position.y + m_size.y - 28);
        gc->DrawBitmap(m_resizedElementIcon, charImagePos.x, charImagePos.y, 28, 28);
    }

    int sizeConstBox = 20;    
    gc->SetPen(wxPen(wxColour(255, 255, 255, 200), 1));

    if ((m_ownerLabel_one && m_leftConsts >= 0) && m_isActiveForEdit) {
        gc->SetBrush(wxBrush(wxColour(71, 168, 232, 255)));
        gc->DrawRoundedRectangle(m_position.x, m_position.y, sizeConstBox, sizeConstBox, 3);

        wxFont font(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_EXTRABOLD, false, "Noto Sans JP");
        if (!font.IsOk()) {
            wxLogError("Font not available");
            return;
        }
        gc->SetFont(font, wxColour(255, 255, 255));  // Белый цвет текста

        wxString text = std::to_string(m_leftConsts);
        wxDouble textWidth, textHeight;
        gc->GetTextExtent(text, &textWidth, &textHeight);

        // Вычисляем позиции текста для центрирования
        int centeredX = m_position.x + (sizeConstBox - textWidth) / 2;
        int centeredY = m_position.y + (sizeConstBox - textHeight) / 2;

        // Рисуем текст
        gc->DrawText(text, centeredX + 1, centeredY);
    }
    if (m_ownerLabel_two && m_rightConsts >= 0) {
        gc->SetBrush(wxBrush(wxColour(222, 70, 85, 255)));
        int rightBoxPositionX = m_position.x + m_size.x - sizeConstBox;
        int rightBoxPositionY = m_position.y;
        gc->DrawRoundedRectangle(rightBoxPositionX, rightBoxPositionY, sizeConstBox, sizeConstBox, 3);

        wxFont font(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_EXTRABOLD, false, "Noto Sans JP");
        if (!font.IsOk()) {
            wxLogError("Font not available");
            return;
        }
        gc->SetFont(font, wxColour(255, 255, 255));  // Белый цвет текста

        wxString text = std::to_string(m_rightConsts);
        wxDouble textWidth, textHeight;
        gc->GetTextExtent(text, &textWidth, &textHeight);

        // Вычисляем позиции текста для центрирования
        int centeredX = rightBoxPositionX + (sizeConstBox - textWidth) / 2;
        int centeredY = rightBoxPositionY + (sizeConstBox - textHeight) / 2;

        // Рисуем текст
        gc->DrawText(text, centeredX + 1, centeredY);
    }

    gc->SetBrush(wxBrush(wxColour(0, 0, 0, 165)));
    gc->SetPen(*wxTRANSPARENT_PEN);
    if (m_isEditMode && !m_isActiveForEdit) {
        gc->DrawRoundedRectangle(m_position.x, m_position.y, m_size.x, m_size.y, 10);
        gc->DrawRoundedRectangle(m_position.x, m_position.y, sizeConstBox, sizeConstBox, 3);
    }

}

void CharBox::UpdateStatus()
{
    const auto& pickedList = DraftDataManager::getCharacterPickList(1);
    const auto& bannedList = DraftDataManager::getCharacterBanList(1);

    const auto& pickedEnemyList = DraftDataManager::getCharacterPickList(2);
    const auto& bannedEnemyList = DraftDataManager::getCharacterBanList(2);

    if (std::find(pickedList.begin(), pickedList.end(), m_charName) != pickedList.end()) {
        m_status = CharacterStatus::Picked;
    }
    else if (std::find(bannedList.begin(), bannedList.end(), m_charName) != bannedList.end()) {
        m_status = CharacterStatus::Banned;
        m_isSelected = false;
    }
    else if (std::find(pickedEnemyList.begin(), pickedEnemyList.end(), m_charName) != pickedEnemyList.end()) {
        m_status = CharacterStatus::Picked;
    }
    else if (std::find(bannedEnemyList.begin(), bannedEnemyList.end(), m_charName) != bannedEnemyList.end()) {
        m_status = CharacterStatus::Banned;
        m_isSelected = false;
    }
    else {
        m_status = CharacterStatus::Available;
    }
    
}

void CharBox::Select(bool isSelected)
{
    if (m_status != CharacterStatus::Available) { 
        m_isSelected = false;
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

bool CharBox::GetOwner(int player_num)
{
    if (player_num == 1) {
        return m_ownerLabel_one;
    }
    else {
        return m_ownerLabel_two;
    }
}

void CharBox::SetInactive()
{
    m_isSelected = false;
}

void CharBox::SetNotGray()
{
    LOG_INFO("Set NOT");
    m_isActiveForEdit = false;
}

void CharBox::SetGray()
{
    LOG_INFO("Set GRAY");
    m_isActiveForEdit = true;
}

bool CharBox::IsGray()
{
    return m_isActiveForEdit;
}

void CharBox::SetEditMode()
{
    m_isEditMode = true;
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
    int numIterations;
    int maxGlowOffset;
    if (m_isEditMode) {
        numIterations = 10;
        maxGlowOffset = 15;
    }
    else {
        numIterations = 10;
        maxGlowOffset = 25;
    }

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

