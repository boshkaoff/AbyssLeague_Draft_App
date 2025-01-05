#pragma once

#include <wx/wx.h>
#include <wx/timer.h>
#include <wx/graphics.h>

enum
{
    ID_TIMER_PANEL_PLAYER1 = wxID_HIGHEST + 1,
    ID_TIMER_PANEL_PLAYER2
};

class TimerPanel : public wxPanel
{
public:
    TimerPanel(wxWindow* parent);
    ~TimerPanel();

    void StartTimerForPlayer1();
    void StartTimerForPlayer2();
    void StopTimerForPlayer1();
    void StopTimerForPlayer2();

    void SetTimeLeftPlayer1(int seconds);
    void SetTimeLeftPlayer2(int seconds);

    void SetPlayer1Active(bool active);
    void SetPlayer2Active(bool active);

    int GetPlayer1Time() { return m_player1TimeLeft; }
    int GetPlayer2Time() { return m_player2TimeLeft; }

private:
    // Обработчики
    void OnPaint(wxPaintEvent& event);
    void OnTimerPlayer1(wxTimerEvent& event);
    void OnTimerPlayer2(wxTimerEvent& event);

    // Локальные переменные
    wxTimer m_player1Timer;
    wxTimer m_player2Timer;
    int m_player1TimeLeft;
    int m_player2TimeLeft;
    bool m_player1Active;
    bool m_player2Active;

    wxDECLARE_EVENT_TABLE();
};
