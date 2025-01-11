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
    void Render(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size);
    void SetConstalations(const int consts) { m_consts = consts; };
    void IsBan() { m_is_ban = true; }
    void IsRight() { m_is_right = true; }
    void SetAlpha(int alpha) { m_pulseAlpha = alpha; }

    PickBoxState GetState() { return m_state; }
    wxPoint GetPosition() { return m_position; }
    wxSize GetSize() { return m_size; }

private:
    void RenderInactiveState(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size);
    void RenderActiveState(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size);
    void RenderBanActiveState(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size);
    void RenderActionState(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size);

    bool m_positionSet = false;
    bool m_sizeSet = false;
    wxPoint m_position;
    wxSize m_size;
    int m_pulseAlpha;
    bool m_is_right;
    bool m_is_ban;
    int m_consts;
    PickBoxState m_state;
    std::string m_name_of_char;
    wxBitmap m_characterBitmap;
    wxBitmap m_starBitmap;
};
