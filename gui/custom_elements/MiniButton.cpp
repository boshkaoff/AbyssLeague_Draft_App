#include "MiniButton.hpp"

wxBEGIN_EVENT_TABLE(MiniButton, wxPanel)
EVT_PAINT(MiniButton::OnPaint)
EVT_ENTER_WINDOW(MiniButton::OnMouseEnter)
EVT_LEAVE_WINDOW(MiniButton::OnMouseLeave)
EVT_LEFT_UP(MiniButton::OnMouseUp)
wxEND_EVENT_TABLE()


MiniButton::MiniButton(wxWindow* parent, wxWindowID id, bool isCloseButton, const wxPoint& pos, const wxSize& size)
    : wxPanel(parent, id, pos, size, wxBORDER_NONE),
    isCloseButton(isCloseButton),
    hover(false)
{
    SetBackgroundStyle(wxBG_STYLE_PAINT);
    SetBackgroundColour(wxColour(16, 18, 22, 255)); // Установка фона панели
}

void MiniButton::OnPaint(wxPaintEvent& event)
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
    wxColour hoverColor = isCloseButton ? wxColour(221, 73, 73) : wxColour(211, 169, 96);
    wxColour backgroundColor = hover ? hoverColor : wxColour(16, 18, 22, 255);
    wxColour borderColor = wxColour(32,33,47);
    wxColour symbolColor = wxColour(32, 33, 47);

    gc->SetBrush(wxBrush(backgroundColor));
    gc->SetPen(wxPen(borderColor, 1));
    gc->DrawRoundedRectangle(0, 0, size.GetWidth()-1, size.GetHeight()-1, 10);

    gc->SetPen(wxPen(symbolColor, 2));
    if (isCloseButton)
    {
        // Рисуем крестик
        gc->StrokeLine(6, 6, size.GetWidth() - 6, size.GetHeight() - 6);
        gc->StrokeLine(size.GetWidth() - 6, 6, 6, size.GetHeight() - 6);
    }
    else
    {
        // Рисуем полоску (минимизация)
        gc->StrokeLine(6, size.GetHeight() / 2, size.GetWidth() - 6, size.GetHeight() / 2);
    }

    delete gc;
}

void MiniButton::OnMouseEnter(wxMouseEvent& event)
{
    hover = true;
    Refresh();
    event.Skip();
}

void MiniButton::OnMouseLeave(wxMouseEvent& event)
{
    hover = false;
    Refresh();
    event.Skip();
}

void MiniButton::OnMouseUp(wxMouseEvent& event)
{
    wxCommandEvent clickEvent(wxEVT_BUTTON, GetId());
    clickEvent.SetEventObject(this);
    GetParent()->GetEventHandler()->ProcessEvent(clickEvent);
    event.Skip();
}
