// TimerPanel.cpp

#include "time_panel.hpp"

#include <random>

#include "wx/dcbuffer.h"

#include "../../../core/script_manager/scriptManager.hpp"
#include "../../../core/data_manager/dataManager.hpp"

#include "../../ui_consts.h"
#include "../../ui_colors.h"
#include "../../methods_id.h"
#include "../../panels_id.h"

#include "../../handler/ui_refresh.hpp"

wxBEGIN_EVENT_TABLE(TimerPanel, wxPanel)
EVT_PAINT(TimerPanel::OnPaint)
EVT_TIMER(ID_TIMER_PANEL_PLAYER1, TimerPanel::OnTimerPlayer1)
EVT_TIMER(ID_TIMER_PANEL_PLAYER2, TimerPanel::OnTimerPlayer2)
wxEND_EVENT_TABLE()

TimerPanel::TimerPanel(wxWindow* parent)
    : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize)
    , m_player1Timer(this, ID_TIMER_PANEL_PLAYER1)
    , m_player2Timer(this, ID_TIMER_PANEL_PLAYER2)
    , m_player1TimeLeft(80)
    , m_player2TimeLeft(80)
    , m_player1Active(false)
    , m_player2Active(false)
{
    SetBackgroundColour(wxColour(16, 18, 22));
    SetDoubleBuffered(true);
}

TimerPanel::~TimerPanel()
{
    if (m_player1Timer.IsRunning()) m_player1Timer.Stop();
    if (m_player2Timer.IsRunning()) m_player2Timer.Stop();
}

void TimerPanel::StartTimerForPlayer1()
{
    m_player1Timer.Start(1000);
}

void TimerPanel::StopTimerForPlayer1()
{
    m_player1Timer.Stop();
}

void TimerPanel::StartTimerForPlayer2()
{
    m_player2Timer.Start(1000);
}

void TimerPanel::StopTimerForPlayer2()
{
    m_player2Timer.Stop();
}

void TimerPanel::SetTimeLeftPlayer1(int seconds)
{
    m_player1TimeLeft = seconds;
    Refresh(false); // перерисуем только эту панель
}

void TimerPanel::SetTimeLeftPlayer2(int seconds)
{
    m_player2TimeLeft = seconds;
    Refresh(false);
}

void TimerPanel::SetPlayer1Active(bool active)
{
    m_player1Active = active;
    Refresh(false);
}

void TimerPanel::SetPlayer2Active(bool active)
{
    m_player2Active = active;
    Refresh(false);
}

void TimerPanel::OnTimerPlayer1(wxTimerEvent& event)
{
    if (m_player1TimeLeft > 0)
    {
        m_player1TimeLeft--;
        Refresh(false);
    }
    else
    {
        m_player1Timer.Stop();
        if (DraftDataManager::getTypeOfDraft() != "second_pick" && !DraftDataManager::isDraftEnded())
        {
            RefreshUI::RefreshPanel(al_id_panel::MAIN_PANEL, al_id::MAIN_PANEL_OUR_PICK_ACCEPT);
        }

    }
}

void TimerPanel::OnTimerPlayer2(wxTimerEvent& event)
{
    if (m_player2TimeLeft > 0)
    {
        m_player2TimeLeft--;
        Refresh(false);
    }
    else
    {
        m_player2Timer.Stop();
        if (DraftDataManager::getTypeOfDraft() == "second_pick" && !DraftDataManager::isDraftEnded())
        {
            RefreshUI::RefreshPanel(al_id_panel::MAIN_PANEL, al_id::MAIN_PANEL_OUR_PICK_ACCEPT);
        }
    }
}

void TimerPanel::OnPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();

    wxGraphicsContext* gc = wxGraphicsContext::Create(dc);
    if (!gc)
    {
        return;
    }

    wxSize size = GetSize();
    double w = size.GetWidth();
    double h = size.GetHeight();
    double radius = 15;

    double timerRectWidth = 200;
    double timerRectHeight = 70;
    double x = (w - timerRectWidth) / 2;
    double y = (h - timerRectHeight) / 2;

    gc->SetBrush(*wxLIGHT_GREY_BRUSH);
    gc->SetPen(wxPen(*wxBLACK, 2));
    gc->DrawRoundedRectangle(x, y, timerRectWidth, timerRectHeight, radius);

    if (m_player1Active || m_player2Active)
    {
        // Пример глоу
        const int numIterations = 20;
        const int maxGlowOffset = 15;

        wxColour glowBaseColor;
        if (m_player1Active)
            glowBaseColor = wxColour(71, 168, 232); 
        else
            glowBaseColor = wxColour(222, 70, 85); 

        for (int i = 0; i < numIterations; ++i)
        {
            double factor = static_cast<double>(i) / numIterations;
            int offset = static_cast<int>(maxGlowOffset * factor);
            int alpha = static_cast<int>(30 * (1.0 - factor));

            wxColour glowColor(glowBaseColor.Red(), glowBaseColor.Green(), glowBaseColor.Blue(), alpha);
            gc->SetBrush(wxBrush(glowColor));
            wxGraphicsPath glowPath = gc->CreatePath();
            glowPath.AddRoundedRectangle(
                x - offset,
                y - offset,
                timerRectWidth + 2 * offset,
                timerRectHeight + 2 * offset,
                radius + offset
            );
            gc->FillPath(glowPath);
        }
    }

    int currentTime = m_player1Active ? m_player1TimeLeft : m_player2TimeLeft;

    wxString timerText = wxString::Format("%d", currentTime);

    wxFont font(20, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, "Noto Sans JP");
    dc.SetFont(font);
    dc.SetTextForeground(*wxWHITE);

    int textW, textH;
    dc.GetTextExtent(timerText, &textW, &textH);

    int textX = (w - textW) / 2;
    int textY = (h - textH) / 2;

    dc.DrawText(timerText, textX, textY + 5);

    delete gc;
    event.Skip();
}
