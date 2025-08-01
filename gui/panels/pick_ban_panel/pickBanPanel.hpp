#pragma once

#include <wx/wx.h>

#include "../../custom_elements/charBox.hpp"

// #include <match_script/ScriptHandler.hpp>

class PickBanPanel : public wxPanel
{
public:
    PickBanPanel(wxWindow* parent);
    ~PickBanPanel(); 

    void UpdateCharBoxes();

    std::string ConfirmSelection(); 

    void SetPlayerFilter(int player);         
    void SetElementFilter(const std::string& element); 
    void UpdatePickBoxes();
    void ResetChoose();
    void SetEditMode();

private:
    void OnMouseWheel(wxMouseEvent& event);

    void OnScrollTimer(wxTimerEvent& event);

    void OnKeyDown(wxKeyEvent& event);

    void InitUI();
    void InitializeCharBoxes();
    void OnPaint(wxPaintEvent& event);
    void OnMouseClick(wxMouseEvent& event);

    bool m_isEditMode;

    std::vector<CharBox*> m_charBoxes;   
    std::vector<CharBox> m_cachedCharBoxes;
    int selectedBoxIndex = -1;
    wxBitmap background_bitmap;

    int m_currentPlayerFilter = 1;               
    std::string m_currentElementFilter = "";   

    int m_scrollOffset = 0;
    int m_targetScrollOffset = 0;
    int m_maxScrollOffset = 0;
    wxTimer m_scrollTimer;

    std::unordered_map<std::string, int> elementOrder = {
        {"Pyro",   0},
        {"Cryo",   1},
        {"Electro",2},
        {"Hydro",  3},
        {"Geo",  4},
        {"Anemo",    5},
        {"Dendro", 6}
    };

    wxDECLARE_EVENT_TABLE();
};
