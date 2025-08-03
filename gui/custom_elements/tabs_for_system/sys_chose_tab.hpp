#pragma once

#include <wx/wx.h>
#include <wx/graphics.h>
#include <vector>

class SystemChooseTab : public wxPanel
{
public:
    SystemChooseTab(wxWindow* parent,
        const wxPoint& pos,
        const std::vector<wxString>& systems,
        int tab_width,
        int tab_height);

    int GetSelectedSystem() const;

private:
    void OnPaint(wxPaintEvent& event);
    void OnMouseMove(wxMouseEvent& event);
    void OnMouseLeave(wxMouseEvent& event);
    void OnMouseClick(wxMouseEvent& event);

    void HandleMouseMove(const wxPoint& point);
    void HandleClick(const wxPoint& point);
    int HitTest(const wxPoint& point) const;

private:
    std::vector<wxString> m_systemLabels;
    int m_hoveredIndex;
    int m_selectedIndex;

    int m_tabWidth;
    int m_tabHeight;

    wxDECLARE_EVENT_TABLE();
};
