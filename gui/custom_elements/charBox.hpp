#pragma once

#include <wx/wx.h>
#include <wx/graphics.h>
#include <string>

enum class CharacterStatus {
    Available,
    Picked,
    Banned
};

enum class OwnerLabel {
    Both,
    One,
    Two
};

class CharBox
{
public:
    CharBox(const wxBitmap& characterImage, const wxPoint& position, const wxSize& size, int group_id, const std::string& charName);

    void Render(wxGraphicsContext* gc);
    void UpdateStatus();

    bool IsMouseOver(const wxPoint& mousePos) const;
    void Select(bool isSelected); 
    bool IsSelected() const;      
    std::string GetCharacterName() const; 
    void SetOwnerLabel(const OwnerLabel ownerLabel);

    void SetElement(std::string element);
    std::string GetElement() const { return m_charElement; }
    void SetPosition(wxPoint point);
    wxPoint GetPosition() { return m_position; }

    void SetInactive();
    
    bool isActive() const;

private:

    void RenderGlow(wxGraphicsContext* gc);

    wxBitmap m_characterImage;
    wxPoint m_position;
    wxSize m_size;
    int m_group_id;
    std::string m_charName;
    std::string m_charElement;

    wxColour m_glowColor;
    CharacterStatus m_status = CharacterStatus::Available;
    bool m_isSelected = false;
    bool m_ownerLabel_one = false; 
    bool m_ownerLabel_two = false;
};
