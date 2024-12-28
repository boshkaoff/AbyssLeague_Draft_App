#include "DebugWindow.hpp"

#include "../core/script_manager/scriptManager.hpp"

#include <iostream>

// Конструктор окна
DebugWindow::DebugWindow(const wxString& title)
    : wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxSize(500, 400) )
{
    // Основная панель
    wxPanel* panel = new wxPanel(this, wxID_ANY);

    wxButton* sendResultButton = new wxButton(panel, wxID_ANY, wxT("получить пик"));
    wxButton* sendResultButton2 = new wxButton(panel, wxID_ANY, wxT("Отправить результат на сервер 2"));
    wxButton* sendResultButton3 = new wxButton(panel, wxID_ANY, wxT("Отправить результат на сервер 3"));

    wxButton* getResultButton = new wxButton(panel, wxID_ANY, wxT("Получить результат на сервер 1"));
    wxButton* getResultButton2 = new wxButton(panel, wxID_ANY, wxT("Получить результат на сервер 2"));
    wxButton* getResultButton3 = new wxButton(panel, wxID_ANY, wxT("Получить результат на сервер 3"));

    wxButton* makeMatch = new wxButton(panel, wxID_ANY, wxT("Сделать инстанс матча true"));
    wxButton* stopMatch = new wxButton(panel, wxID_ANY, wxT("Сделать инстанс матча false"));

    // Горизонтальный контейнер для кнопок
    wxBoxSizer* buttonSizer = new wxBoxSizer(wxVERTICAL);
    buttonSizer->Add(sendResultButton, 0, wxALL, 5);
    buttonSizer->Add(sendResultButton2, 0, wxALL, 5);
    buttonSizer->Add(sendResultButton3, 0, wxALL, 5);
    buttonSizer->Add(makeMatch, 0, wxALL, 5);
    buttonSizer->Add(stopMatch, 0, wxALL, 5);
    buttonSizer->Add(getResultButton, 0, wxALL, 5);
    buttonSizer->Add(getResultButton2, 0, wxALL, 5);
    buttonSizer->Add(getResultButton3, 0, wxALL, 5);

    // Вертикальный контейнер для текстового поля и кнопок
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    mainSizer->Add(logTextCtrl, 1, wxEXPAND | wxALL, 5);
    mainSizer->Add(buttonSizer, 0, wxALIGN_CENTER_HORIZONTAL);

    panel->SetSizer(mainSizer);

    sendResultButton->Bind(wxEVT_BUTTON, &DebugWindow::GetEnemyPick, this);
    sendResultButton2->Bind(wxEVT_BUTTON, &DebugWindow::OnSendResult2, this);
    sendResultButton3->Bind(wxEVT_BUTTON, &DebugWindow::OnSendResult3, this);
    makeMatch->Bind(wxEVT_BUTTON, &DebugWindow::MatchTrue, this);
    stopMatch->Bind(wxEVT_BUTTON, &DebugWindow::MatchFalse, this);

    getResultButton->Bind(wxEVT_BUTTON, &DebugWindow::OnGetResult1, this);
    getResultButton2->Bind(wxEVT_BUTTON, &DebugWindow::OnGetResult2, this);
    getResultButton3->Bind(wxEVT_BUTTON, &DebugWindow::OnGetResult3, this);

    // Устанавливаем минимальный размер окна
    this->SetMinSize(wxSize(500, 400));
}

// Метод для добавления текста в лог
void DebugWindow::AddLogMessage(const wxString& message)
{

}

// Очистка лога
void DebugWindow::OnClearLog(wxCommandEvent& event)
{
    AddLogMessage(wxT("Лог очищен."));
}

// Отправка результата на сервер (заглушка)
void DebugWindow::GetEnemyPick(wxCommandEvent& event)
{
    std::cout << "submit 1" << std::endl;
    ScriptManager::EnemyPick("Diluc");
}

// Отправка результата на сервер (заглушка)
void DebugWindow::OnSendResult2(wxCommandEvent& event)
{
    std::cout << "submit 2" << std::endl;

}

// Отправка результата на сервер (заглушка)
void DebugWindow::OnSendResult3(wxCommandEvent& event)
{
    std::cout << "submit 3" << std::endl;

}

void DebugWindow::OnGetResult1(wxCommandEvent& event)
{

}

void DebugWindow::OnGetResult2(wxCommandEvent& event)
{

}

void DebugWindow::OnGetResult3(wxCommandEvent& event)
{

}

// Отправка результата на сервер (заглушка)
void DebugWindow::MatchTrue(wxCommandEvent& event)
{

}

// Отправка результата на сервер (заглушка)
void DebugWindow::MatchFalse(wxCommandEvent& event)
{

}
