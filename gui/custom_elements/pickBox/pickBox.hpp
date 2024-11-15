#pragma once

#include <wx/wx.h>
#include <wx/graphics.h>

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
    PickBoxState getState() { return m_state; }

    void Render(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size); 

private:
    void RenderInactiveState(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size);
    void RenderActiveState(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size);  
    void RenderActionState(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size);

    PickBoxState m_state;
    std::string m_name_of_char;
    wxBitmap m_characterBitmap;
    wxBitmap m_starBitmap;
};
