#include "mainWindow.hpp"
#include <wx/dcbuffer.h>
#include <wx/graphics.h>
#include "ui_colors.h"
#include "ui_consts.h"

wxBEGIN_EVENT_TABLE(MainFrame, wxFrame)
EVT_LEFT_DOWN(MainFrame::OnLeftDown)
EVT_LEFT_UP(MainFrame::OnLeftUp)
EVT_MOTION(MainFrame::OnMouseMove)
wxEND_EVENT_TABLE()

MainFrame::MainFrame(const wxString& title)
    : wxFrame(NULL, wxID_ANY, title, wxPoint(30, 50), wxSize(al_consts::SCREEN_WEIGHT, al_consts::SCREEN_HEIGHT), wxBORDER_NONE | wxFRAME_SHAPED | wxBG_STYLE_PAINT)
{
    SetBackgroundColour(al_colors::BACKGROUND_COLOR);

#ifdef __WXMSW__
    HWND hwnd = (HWND)this->GetHWND();
    LONG exStyle = GetWindowLong(hwnd, GWL_EXSTYLE);
    exStyle |= WS_EX_APPWINDOW;
    SetWindowLong(hwnd, GWL_EXSTYLE, exStyle);
    SetWindowLong(hwnd, GWL_STYLE, GetWindowLong(hwnd, GWL_STYLE) & ~WS_CAPTION);
#endif

    InitPanels();
    SetCustomShape();
    Show();
}

MainFrame::~MainFrame() {    }

void MainFrame::SetCustomShape()
{
    wxSize size = GetClientSize();
    wxGraphicsPath path = wxGraphicsRenderer::GetDefaultRenderer()->CreatePath();
    path.AddRoundedRectangle(0, 0, size.GetWidth(), size.GetHeight(), 20);
    SetShape(path);
}

void MainFrame::InitPanels()
{
    mainPanel = new MainPanel(this);
    mainPanel->Bind(wxEVT_LEFT_DOWN, &MainFrame::OnLeftDown, this);
    mainPanel->Bind(wxEVT_LEFT_UP, &MainFrame::OnLeftUp, this);
    mainPanel->Bind(wxEVT_MOTION, &MainFrame::OnMouseMove, this);
}


void MainFrame::OnLeftDown(wxMouseEvent& event) {
    if (!event.Dragging()) {
        // Начать перетаскивание
        isDragging = true;
        lastMousePosition = ClientToScreen(event.GetPosition());
        CaptureMouse();
    }
}

void MainFrame::OnLeftUp(wxMouseEvent& event) {
    if (isDragging) {
        // Окончание перетаскивания
        isDragging = false;
        if (HasCapture()) {
            ReleaseMouse();
        }
    }
    event.Skip();
}

void MainFrame::OnMouseMove(wxMouseEvent& event) {
    if (isDragging && event.Dragging()) {
        wxPoint currentPosition = ClientToScreen(event.GetPosition());
        wxPoint delta = currentPosition - lastMousePosition;
        wxPoint newPosition = GetPosition() + delta;
        Move(newPosition);
        lastMousePosition = currentPosition;
    }
    event.Skip();
}