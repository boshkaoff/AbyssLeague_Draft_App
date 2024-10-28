#pragma once

#include <wx/wx.h>
#include <wx/graphics.h>

enum class PickBoxState
{
    Inactive,  
    Active    
};

class PickBox
{
public:
    PickBox();

    void SetState(PickBoxState state);        
    void SetCharacterBitmap(const wxBitmap& bitmap); 

    void Render(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size); 

private:
    void RenderInactiveState(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size);
    void RenderActiveState(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size);  

    PickBoxState m_state;
    wxBitmap m_characterBitmap;
    wxBitmap m_starBitmap;
};
