#pragma once

#include <wx/wx.h>
#include <wx/bitmap.h>

class MainPanel : public wxPanel
{
public:
    MainPanel(wxWindow* parent);
    ~MainPanel();

private:
    void InitUI();
    void OnPaint(wxPaintEvent& event);

    wxBitmap background_bitmap;

    wxDECLARE_EVENT_TABLE();
};
