#ifndef DEBUG_WINDOW_H
#define DEBUG_WINDOW_H

#include <wx/wx.h>

class DebugWindow : public wxFrame
{
public:
    DebugWindow(const wxString& title);

    // Метод для добавления текста в лог
    void AddLogMessage(const wxString& message);

private:
    wxTextCtrl* logTextCtrl;

    // Очистка лога
    void OnClearLog(wxCommandEvent& event);

    // Отправка результата на сервер
    void GetEnemyPick(wxCommandEvent& event);
    void OnSendResult2(wxCommandEvent& event);
    void OnSendResult3(wxCommandEvent& event);

    void OnGetResult1(wxCommandEvent& event);
    void OnGetResult2(wxCommandEvent& event);
    void OnGetResult3(wxCommandEvent& event);

    void MatchTrue(wxCommandEvent& event);
    void MatchFalse(wxCommandEvent& event);

    // Закрыть окно
    void OnCloseWindow(wxCommandEvent& event);
};

#endif // DEBUG_WINDOW_H
