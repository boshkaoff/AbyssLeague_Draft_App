#pragma once

#include <wx/wx.h>
#include <wx/graphics.h>
#include <wx/dcbuffer.h>

enum class PickBoxState
{
    Inactive,  
    Active,
    Action
};

class PickBox
{
public:
    PickBox();

    void SetState(PickBoxState state);        
    void SetCharacterBitmap(const std::string& name);
    void Render(wxAutoBufferedPaintDC& dc, const wxPoint& position, const wxSize& size);
    void SetConstalations(const int consts) { m_consts = consts; };
    void IsBan() { m_is_ban = true; }
    void IsRight() { m_is_right = true; }

    PickBoxState getState() { return m_state; }

private:
    void RenderInactiveState(wxAutoBufferedPaintDC& dc, const wxPoint& position, const wxSize& size);
    void RenderActiveState(wxAutoBufferedPaintDC& dc, const wxPoint& position, const wxSize& size);
    void RenderBanActiveState(wxAutoBufferedPaintDC& dc, const wxPoint& position, const wxSize& size);

    void RenderActionState(wxAutoBufferedPaintDC& dc, const wxPoint& position, const wxSize& size);

    bool m_is_right;
    bool m_is_ban;
    int m_consts;
    PickBoxState m_state;
    std::string m_name_of_char;
    wxBitmap m_characterBitmap;
    wxBitmap m_starBitmap;
};
