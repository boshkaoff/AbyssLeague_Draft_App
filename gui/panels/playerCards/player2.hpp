#pragma once

#include <wx/wx.h>
#include <wx/graphics.h>
#include <wx/dcbuffer.h>

class PlayerBadge2
{
public:
    PlayerBadge2();

    void Render(wxGraphicsContext* gc, const wxPoint& position, const wxSize& size, const wxString& playerName);
    void SetActive(const bool active);
    bool IsActive() { return m_active; }
    void Hide();

private:

    bool m_active;
    bool m_isHide = false;

    wxBitmap m_characterBitmap;
    wxBitmap m_starBitmap;
};
