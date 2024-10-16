#include "mainPanel.hpp"
#include "wx/dcbuffer.h"
#include <wx/graphics.h>
#include "../ui_consts.h"
#include "../ui_colors.h"
#include "../resources/resourceManager.hpp"

wxBEGIN_EVENT_TABLE(MainPanel, wxPanel)
EVT_PAINT(MainPanel::OnPaint)
wxEND_EVENT_TABLE()

MainPanel::MainPanel(wxWindow* parent)
    : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(al_consts::SCREEN_WEIGHT, al_consts::SCREEN_HEIGHT), wxBORDER_NONE)
{
    background_bitmap = ResourceManager::GetBackground();
    SetBackgroundStyle(wxBG_STYLE_PAINT);
    SetBackgroundColour(al_colors::BACKGROUND_COLOR);
    InitUI();
}

MainPanel::~MainPanel()
{

}

void MainPanel::InitUI()
{

}

void MainPanel::OnPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();

    wxGraphicsContext* gc = wxGraphicsContext::Create(dc);
    if (!gc)
    {
        wxLogError("Failed to create wxGraphicsContext");
        return;
    }

    wxSize size = GetSize();
    double width = size.GetWidth();
    double height = size.GetHeight();
    double radius = 20;

    gc->SetBrush(wxBrush(wxColour(19, 21, 27)));
    gc->DrawRoundedRectangle(0, 0, width, height, radius);

    if (background_bitmap.IsOk())
    {
        gc->DrawBitmap(background_bitmap, 0, 11, width, height);
    }

    delete gc;

    event.Skip();
}
