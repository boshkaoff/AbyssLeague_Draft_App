#pragma once

#include <wx/wx.h>
#include <wx/graphics.h>
#include <wx/animate.h>
#include <wx/timer.h>

#include "panels/mainPanel.hpp"

class MainFrame : public wxFrame
{
public:
    MainFrame(const wxString& title);
    ~MainFrame();

private:

    void OnLeftDown(wxMouseEvent& event);
    void OnLeftUp(wxMouseEvent& event);
    void OnMouseMove(wxMouseEvent& event);
    void OnSize(wxSizeEvent& event);

    bool IsBeingResized();

    void SetCustomShape();
    void InitPanels();

    MainPanel* mainPanel;

    bool isResizing;
    bool isDragging;
    wxPoint lastMousePosition;
    wxPoint dragStartPos;

    wxDECLARE_EVENT_TABLE();
};