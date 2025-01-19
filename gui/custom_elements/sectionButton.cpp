#include "sectionButton.hpp"

SectionButton::SectionButton(const wxBitmap& icon, const wxPoint& position, const wxSize& size, int group_id)
    : m_icon(icon), m_position(position), m_size(size), m_isPressed(false), m_group_id(group_id)
{
}

void SectionButton::Render(wxGraphicsContext* gc)
{
    wxColour backgroundColor = m_isPressed ? wxColour(19, 21, 27) : wxColour(14, 16, 20);  // Цвет при нажатии

    if (m_isPressed) {
        RenderGlow(gc);
    }

    gc->SetBrush(wxBrush(backgroundColor));
    gc->SetPen(*wxTRANSPARENT_PEN);  // Без границы

    wxGraphicsPath path = gc->CreatePath();
    path.AddRoundedRectangle(m_position.x, m_position.y, m_size.x, m_size.y, 10);
    gc->FillPath(path);

    if (m_group_id == 7 || m_group_id == 8) {

        wxFont font(16, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_EXTRABOLD, false, wxT("Noto Sans JP"));

        wxColour color = (m_group_id == 7) ? wxColour(71, 168, 232, 255) : wxColour(222, 70, 85, 255);
        wxString text = (m_group_id == 7) ? wxT("P1") : wxT("P2");

        gc->SetFont(font, color);

        wxDouble textWidth, textHeight;
        gc->GetTextExtent(text, &textWidth, &textHeight);
        int textX = m_position.x + (m_size.x - textWidth) / 2;
        int textY = m_position.y + (m_size.y - textHeight) / 2;

        gc->DrawText(text, textX, textY);
    }

    if (m_icon.IsOk())
    {
        wxSize iconSize(32, 32);  // Размер иконки
        wxImage icon_resize = m_icon.ConvertToImage();
        wxImage resizedImage = icon_resize.Rescale(32, 32, wxIMAGE_QUALITY_HIGH);
        wxBitmap resizedBitmap(resizedImage);
        wxPoint iconPos(m_position.x + (m_size.x - iconSize.x) / 2, m_position.y + (m_size.y - iconSize.y) / 2);
        gc->DrawBitmap(icon_resize, iconPos.x, iconPos.y, iconSize.x, iconSize.y);
    }
}

int SectionButton::OnMouseDown(const wxPoint& mousePos)
{
    if (IsMouseOver(mousePos)) {
        return m_group_id;  
    }
    return -1;
}

void SectionButton::OnMouseUp(const wxPoint& mousePos)
{
    m_isPressed = false;
}

void SectionButton::SetPressed(bool pressed)
{
    m_isPressed = pressed;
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

void SectionButton::RenderGlow(wxGraphicsContext* gc)
{
    const int numIterations = 20;  // Количество итераций для свечения
    const int maxGlowOffset = 15;  // Максимальный размер свечения

    for (int i = 0; i < numIterations; ++i)
    {
        double factor = static_cast<double>(i) / numIterations;  // Коэффициент для уменьшения альфа-канала и смещения
        int offset = static_cast<int>(maxGlowOffset * factor);  // Увеличение радиуса свечения
        int alpha = static_cast<int>(20 * (1.0 - factor));  // Плавное уменьшение прозрачности (альфа)

        wxColour glowColor(48, 49, 71, alpha);  // Цвет свечения с уменьшением прозрачности
        gc->SetBrush(wxBrush(glowColor));

        // Создание пути для увеличенного закругленного прямоугольника
        wxGraphicsPath glowPath = gc->CreatePath();
        glowPath.AddRoundedRectangle(
            m_position.x - offset, m_position.y - offset,  // Смещение за границы основного объекта
            m_size.x + 2 * offset, m_size.y + 2 * offset,  // Увеличенный размер
            10 + offset);  // Увеличенный радиус закругления
        gc->FillPath(glowPath);
    }
}