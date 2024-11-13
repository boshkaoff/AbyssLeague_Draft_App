#include "mainWindow.hpp"
#include <wx/dcbuffer.h>
#include <wx/graphics.h>
#include "ui_colors.h"
#include "ui_consts.h"

wxBEGIN_EVENT_TABLE(MainFrame, wxFrame)
EVT_LEFT_DOWN(MainFrame::OnLeftDown)
EVT_LEFT_UP(MainFrame::OnLeftUp)
EVT_MOTION(MainFrame::OnMouseMove)
EVT_SIZE(MainFrame::OnSize)
wxEND_EVENT_TABLE()

MainFrame::MainFrame(const wxString& title)
    : wxFrame(NULL, wxID_ANY, title, wxPoint(30, 50), wxSize(al_consts::SCREEN_WEIGHT, al_consts::SCREEN_HEIGHT), wxBORDER_NONE | wxFRAME_SHAPED | wxBG_STYLE_PAINT )
{
    SetBackgroundColour(al_colors::BACKGROUND_COLOR);
    SetSizeHints(wxSize(1280, 720), wxDefaultSize);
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
    wxSize size = GetClientSize();
    wxPoint pos = event.GetPosition();
    if (pos.x >= size.GetWidth() - 20 && pos.y >= size.GetHeight() - 20) {
        //isResizing = true;
        //lastMousePosition = ClientToScreen(event.GetPosition());
        //CaptureMouse();
    }
    else {
        isDragging = true;
        lastMousePosition = ClientToScreen(event.GetPosition());
        CaptureMouse();
        event.Skip();
    }
    event.Skip();
}

void MainFrame::OnLeftUp(wxMouseEvent& event) {
    if (isDragging || isResizing) {
        isDragging = false;
        isResizing = false;
        if (HasCapture()) {
            ReleaseMouse();
        }
    }
    event.Skip();
}


void MainFrame::OnMouseMove(wxMouseEvent& event)
{
    wxSize size = GetClientSize();
    wxPoint pos = event.GetPosition();

    bool isInTopArea = pos.y <= 60;
    if (isResizing && event.LeftIsDown()) {
        //wxPoint screenPos = ClientToScreen(pos);
        //wxSize newSize = wxSize(screenPos.x - GetPosition().x, screenPos.y - GetPosition().y);
        //SetSize(newSize);  // Изменяем размер окна
        //SetCustomShape();  // Обновляем форму окна
        //// Проверка на минимальные размеры
        //if (newSize.GetWidth() >= 1280 && newSize.GetHeight() >= 720) {
        //    SetSize(newSize);  // Изменяем размер окна
        //}
    }
    else if (isDragging && event.LeftIsDown() && isInTopArea) {
        wxPoint currentPosition = ClientToScreen(event.GetPosition());
        wxPoint delta = currentPosition - lastMousePosition;
        wxPoint newPosition = GetPosition() + delta;
        Move(newPosition);
        lastMousePosition = currentPosition;
    }

    event.Skip();
}

void MainFrame::OnSize(wxSizeEvent& event)
{
//    wxSize size = GetSize();
//
//    // Проверка минимальных размеров до изменения формы
//    if (size.GetWidth() < 1280 || size.GetHeight() < 720) {
//        SetSize(wxSize(std::max(size.GetWidth(), 1280), std::max(size.GetHeight(), 720)));
//    }
//
//    // Обновляем форму только по завершению ресайза
//    if (!isResizing && !isDragging) {
//        SetCustomShape();
//    }
//
//    if (mainPanel) {
//        mainPanel->SetSize(GetClientSize());
//    }
//
//    event.Skip();
}

bool MainFrame::IsBeingResized() {
    return wxGetKeyState(WXK_LEFT) || wxGetKeyState(WXK_RIGHT) || wxGetKeyState(WXK_UP) || wxGetKeyState(WXK_DOWN);
}
