#pragma once

#include <wx/wx.h>
#include <wx/bitmap.h>

#include <vector>

#include "../custom_elements/MiniButton.hpp"
#include "../custom_elements/sectionButton.hpp"
#include "../custom_elements/pickBox/pickBox.hpp"
#include "../custom_elements/Button.hpp"

#include "playerCards/player.hpp"
#include "playerCards/player2.hpp"
#include "pick_ban_panel/pickBanPanel.hpp"

enum SectionID
{
    ELEMENT_PYRO,
    ELEMENT_CRYO,
    ELEMENT_ELECTRO,
    ELEMENT_HYDRO,
    ELEMENT_GEO,
    ELEMENT_ANEMO,
    ELEMENT_DENDRO,
    PLAYER_ONE,
    PLAYER_TWO,
    SECTION_COUNT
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

    void UpdateActiveElements(wxCommandEvent& event);
    void UpdateActivePlayers();
    void UpdateActivePickBox();

    void OnCloseButton(wxCommandEvent& event);
    void OnConfirmAction(wxCommandEvent& event);

    void EnemyPickAccept(wxCommandEvent& event);

    int active_group;

    wxBitmap background_bitmap;
    MiniButton* close_button;
    MiniButton* minimaze_button;
    PlayerBadge* player_one;
    PlayerBadge2* player_two;
    PickBanPanel* pick_ban_panel;
    CustomButton* confirm_action;

    std::vector<PickBox*> player_box_vector;
    std::vector<PickBox*> enemy_box_vector;

    std::vector<PickBox*> player_box_ban_vector;
    std::vector<PickBox*> enemy_box_ban_vector;

    std::vector<SectionButton*> section_buttons;

    wxDECLARE_EVENT_TABLE();
};
