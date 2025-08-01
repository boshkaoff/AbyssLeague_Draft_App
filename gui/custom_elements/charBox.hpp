#pragma once

#include <wx/wx.h>
#include <wx/graphics.h>
#include <wx/dcbuffer.h>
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
    CharBox(const wxBitmap& characterImage, const wxBitmap& elementIcon, const wxPoint& position, const wxSize& size, int group_id, const std::string& charName);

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
    bool GetOwner(int player_num);

    void SetLeftConsts(const int num) { m_leftConsts = num; }
    void SetRightConsts(const int num) { m_rightConsts = num; }

    void SetInactive();

    void SetNotGray();
    void SetGray();

    void SetEditMode();
    
    bool isActive() const;

    bool IsGray();

private:

    void RenderGlow(wxGraphicsContext* gc);

    wxBitmap m_characterImage;
    wxBitmap m_elementIcon;

    wxPoint m_position;
    wxSize m_size;
    int m_group_id;
    std::string m_charName;
    std::string m_charElement;
    wxBitmap m_resizedCharacterImageOriginal;
    wxBitmap m_resizedCharacterImage;
    wxBitmap m_resizedElementIcon;

    int m_leftConsts;
    int m_rightConsts;

    wxBitmap m_cachedGlow;
    bool m_imageResized = false;
    bool m_iconResized = false;
    bool m_glowCached = false;
    bool m_imageGray = false;
    
    bool m_isActiveForEdit = true;
    
    bool m_isEditMode = false;

    wxColour m_glowColor;
    CharacterStatus m_status = CharacterStatus::Available;
    bool m_isSelected = false;
    bool m_ownerLabel_one = false; 
    bool m_ownerLabel_two = false;

};
