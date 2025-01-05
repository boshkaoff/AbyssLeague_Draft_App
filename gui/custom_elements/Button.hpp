#pragma once

#include <wx/wx.h>
#include <wx/dcbuffer.h>

class CustomButton : public wxWindow
{
public:
    CustomButton(wxWindow* parent, wxWindowID id, const wxString& label, const wxPoint& pos, const wxSize& size, const wxColour& bgColor, const wxColour& textColor, const int fontSize = 13, const wxColour& shitColor = wxColour(16, 18, 22, 255));

    void StartAnimation();
    void CloseAnimation();
    void EnableButton();
    void SetLabel(const wxString& label);
    wxString GetLabel() const;
    void SetFontStyle(const wxFontWeight fontWeight);
    void SetFontColor(const wxColour fontColor);
    void SetPicture(const wxBitmap bitmap);
    void FadeIn();
    void FadeOut();
    void ForSpecial();
    void NoFades();
    void SetStroke(const wxColour strokeColor);
    void SetReenable() { is_reenable = true; }

private:
    void OnPaint(wxPaintEvent& event);
    void OnMouseEnter(wxMouseEvent& event);
    void OnMouseLeave(wxMouseEvent& event);
    void OnMouseClick(wxMouseEvent& event);
    void OnReenableTimer(wxTimerEvent& event);
    void OnTimer(wxTimerEvent& event);

    wxTimer m_timer;

    bool is_reenable;
    wxTimer m_reenableTimer;

    int t_alpha;

    int m_alpha;
    int f_alpha;

    int startAlpha;
    int endAlpha;
    int duration; // Продолжительность анимации в миллисекундах
    int elapsedTime;
    wxLongLong startTime; // Время начала анимации

    wxStaticText* buttonText;
    wxString label;
    bool isHovered;
    bool isPressed;
    bool isSpecial;
    bool isFade;
    bool isStroke;
    wxColour buttonColor;
    wxColour textColor;
    wxColour shitColor;
    wxColour strokeColor;
    int fontSize;
    wxFontWeight fontWeight = wxFONTWEIGHT_NORMAL;

    wxBitmap buttonPicture;

    wxDECLARE_EVENT_TABLE();
};
