#include "sectionButton.hpp"

SectionButton::SectionButton(const wxBitmap& icon, const wxPoint& position, const wxSize& size, int group_id)
    : m_icon(icon), m_position(position), m_size(size), m_isPressed(false), m_group_id(group_id)
{
}

void SectionButton::Render(wxGraphicsContext* gc)
{
    wxColour backgroundColor = m_isPressed ? wxColour(150, 150, 150) : wxColour(220, 220, 220);  // Цвет при нажатии
    gc->SetBrush(wxBrush(backgroundColor));
    gc->SetPen(*wxTRANSPARENT_PEN);  // Без границы

    wxGraphicsPath path = gc->CreatePath();
    path.AddRoundedRectangle(m_position.x, m_position.y, m_size.x, m_size.y, 10);
    gc->FillPath(path);

    if (m_icon.IsOk())
    {
        wxSize iconSize(32, 32);  // Размер иконки
        wxPoint iconPos(m_position.x + (m_size.x - iconSize.x) / 2, m_position.y + (m_size.y - iconSize.y) / 2);
        gc->DrawBitmap(m_icon, iconPos.x, iconPos.y, iconSize.x, iconSize.y);
    }
}

int SectionButton::OnMouseDown(const wxPoint& mousePos)
{
    if (IsMouseOver(mousePos)) {
        m_isPressed = true;
        return m_group_id;  // Возвращаем group_id, если нажали на кнопку
    }
    return -1;  // Если не нажали
}

void SectionButton::OnMouseUp(const wxPoint& mousePos)
{
    m_isPressed = false;
}

bool SectionButton::IsMouseOver(const wxPoint& mousePos) const
{
    return mousePos.x >= m_position.x && mousePos.x <= m_position.x + m_size.x &&
        mousePos.y >= m_position.y && mousePos.y <= m_position.y + m_size.y;
}

int SectionButton::GetGroupId() const
{
    return m_group_id;
}

void SectionButton::SetPos(wxPoint& pos)
{
    m_position = pos;
}
