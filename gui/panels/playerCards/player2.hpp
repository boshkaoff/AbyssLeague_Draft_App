#pragma once

#include <wx/wx.h>
#include <wx/graphics.h>
#include <wx/dcbuffer.h>

class PlayerBadge2
{
public:
    PlayerBadge2();

    void Render(wxAutoBufferedPaintDC& dc, const wxPoint& position, const wxSize& size, const wxString& playerName);
    void SetActive(const bool active);

private:

    bool m_active;

    wxBitmap m_characterBitmap;
    wxBitmap m_starBitmap;
};
