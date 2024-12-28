// ui_refresh.cpp

#include "ui_refresh.hpp"

void RefreshUI::RefreshPanel(int panelId, int methodId)
{
    wxWindow* panel = wxWindow::FindWindowById(panelId);
    if (panel)
    {
        wxCommandEvent refreshEvent(wxEVT_COMMAND_BUTTON_CLICKED, methodId);
        wxPostEvent(panel, refreshEvent);
    }
}
