#pragma once

#include <wx/wx.h>
#include <wx/graphics.h>

class SectionButton
{
public:
    SectionButton(const wxBitmap& icon, const wxPoint& position, const wxSize& size, int group_id);

    void Render(wxGraphicsContext* gc);
    int OnMouseDown(const wxPoint& mousePos);  // Вернёт group_id, если нажали, иначе 0
    void OnMouseUp(const wxPoint& mousePos);
    void SetPressed(bool pressed);
    bool IsMouseOver(const wxPoint& mousePos) const;
    int GetGroupId() const;
    void SetPos(wxPoint& pos);

private:

    void RenderGlow(wxGraphicsContext* gc);

    wxBitmap m_icon;
    wxPoint m_position;
    wxSize m_size;
    bool m_isPressed;
    int m_group_id;  // Идентификатор группы персонажей
};
