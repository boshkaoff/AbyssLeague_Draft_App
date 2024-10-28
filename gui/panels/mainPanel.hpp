#pragma once

#include <wx/wx.h>
#include <wx/bitmap.h>

#include <vector>

#include "../custom_elements/MiniButton.hpp"
#include "../custom_elements/sectionButton.hpp"

#include "pickBox/pickBox.hpp"
#include "playerCards/player.hpp"
#include "playerCards/player2.hpp"

enum ElementID
{
    ELEMENT_PYRO,
    ELEMENT_CRYO,
    ELEMENT_ELECTRO,
    ELEMENT_HYDRO,
    ELEMENT_GEO,
    ELEMENT_ANEMO,
    ELEMENT_DENDRO,
    ELEMENT_COUNT  // Всего 7 элементов
};

enum
{
    ID_CLOSE_BUTTON = wxID_HIGHEST + 1,
    ID_MINIMIZE_BUTTON,
};

class MainPanel : public wxPanel
{
public:
    MainPanel(wxWindow* parent);
    ~MainPanel();

private:
    void InitUI();
    void OnPaint(wxPaintEvent& event);
    void OnSize(wxSizeEvent& event);

    bool IsBeingResized();

    void OnMinimizeButton(wxCommandEvent& event);
    void RefreshPanel(wxCommandEvent& event);
    void OnMouseLeftDown(wxMouseEvent& event);
    void SetActiveGroup(int group_id);
    void OnCloseButton(wxCommandEvent& event);

    wxBitmap background_bitmap;

    MiniButton* close_button;
    MiniButton* minimaze_button;

    PlayerBadge* player_one;
    PlayerBadge2* player_two;

    std::vector<PickBox*> player_box_vector;
    std::vector<PickBox*> enemy_box_vector;

    std::vector<SectionButton*> section_buttons;

    wxDECLARE_EVENT_TABLE();
};
