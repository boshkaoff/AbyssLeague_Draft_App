#include "sys_chose_tab.hpp"

#include <wx/dcbuffer.h>
#include "../../../core/logs/logs.h"

wxBEGIN_EVENT_TABLE(SystemChooseTab, wxPanel)
EVT_PAINT(SystemChooseTab::OnPaint)
EVT_MOTION(SystemChooseTab::OnMouseMove)
EVT_LEAVE_WINDOW(SystemChooseTab::OnMouseLeave)
EVT_LEFT_DOWN(SystemChooseTab::OnMouseClick)
wxEND_EVENT_TABLE()

SystemChooseTab::SystemChooseTab(wxWindow* parent,
    const wxPoint& pos,
    const std::vector<wxString>& systems,
    int tab_width,
    int tab_height)
    : wxPanel(parent, wxID_ANY, pos,
        wxSize(tab_width, tab_height* systems.size()),
        wxBORDER_NONE | wxFULL_REPAINT_ON_RESIZE),
    m_systemLabels(systems),
    m_hoveredIndex(-1),
    m_selectedIndex(0),
    m_tabWidth(tab_width),
    m_tabHeight(tab_height)
{
    SetBackgroundStyle(wxBG_STYLE_PAINT);
}

void SystemChooseTab::OnPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();

    wxGraphicsContext* gc = wxGraphicsContext::Create(dc);
    if (!gc) return;

    for (size_t i = 0; i < m_systemLabels.size(); ++i)
    {
        int x = 0;
        int y = i * m_tabHeight;

        wxColour bgColor;
        if (static_cast<int>(i) == m_selectedIndex)
            bgColor = wxColour(60, 65, 90);
        else if (static_cast<int>(i) == m_hoveredIndex)
            bgColor = wxColour(80, 90, 110);
        else
            bgColor = wxColour(45, 48, 65);

        gc->SetBrush(wxBrush(bgColor));
        gc->SetPen(*wxTRANSPARENT_PEN);
        gc->DrawRectangle(x, y, m_tabWidth, m_tabHeight);

        wxFont font(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
        gc->SetFont(font, wxColour(220, 225, 240));

        wxDouble textWidth, textHeight;
        gc->GetTextExtent(m_systemLabels[i], &textWidth, &textHeight);
        gc->DrawText(m_systemLabels[i], x + 10, y + (m_tabHeight - textHeight) / 2);
    }

    delete gc;
}

void SystemChooseTab::OnMouseMove(wxMouseEvent& event)
{
    HandleMouseMove(event.GetPosition());
    event.Skip();
}

void SystemChooseTab::OnMouseLeave(wxMouseEvent& event)
{
    if (m_hoveredIndex != -1)
    {
        m_hoveredIndex = -1;
        Refresh();
    }
    event.Skip();
}

void SystemChooseTab::OnMouseClick(wxMouseEvent& event)
{
    LOG_INFO("CLICK");
    HandleClick(event.GetPosition());
    event.Skip();
}

void SystemChooseTab::HandleMouseMove(const wxPoint& point)
{
    int index = HitTest(point);
    if (index != m_hoveredIndex)
    {
        m_hoveredIndex = index;
        Refresh();
    }
}

void SystemChooseTab::HandleClick(const wxPoint& point)
{
    int index = HitTest(point);
    if (index != -1 && index != m_selectedIndex)
    {
        m_selectedIndex = index;
        Refresh();
    }
}

int SystemChooseTab::HitTest(const wxPoint& point) const
{
    wxRect area(0, 0, m_tabWidth, m_tabHeight * m_systemLabels.size());
    if (!area.Contains(point))
        return -1;

    return point.y / m_tabHeight;
}

int SystemChooseTab::GetSelectedSystem() const
{
    return m_selectedIndex;
}
