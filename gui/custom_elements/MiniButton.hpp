#ifndef MINIBUTTON_H
#define MINIBUTTON_H

#include <wx/wx.h>
#include <wx/dcbuffer.h>
#include <wx/graphics.h>

class MiniButton : public wxPanel
{
public:
    MiniButton(wxWindow* parent, wxWindowID id, bool isCloseButton, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize);

private:
    void OnPaint(wxPaintEvent& event);
    void OnMouseEnter(wxMouseEvent& event);
    void OnMouseLeave(wxMouseEvent& event);
    void OnMouseUp(wxMouseEvent& event);

    bool isCloseButton;
    bool hover;

    wxDECLARE_EVENT_TABLE();
};

#endif // MINIBUTTON_H
