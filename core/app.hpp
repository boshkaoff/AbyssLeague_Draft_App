#include <wx/wx.h>

#include "data_manager/dataManager.hpp"

class MyApp : public wxApp {
public:
    virtual bool OnInit();

    void StartApp(DraftMode mode);
    void InitializeMutexInstanse();

    HANDLE m_hMutex = nullptr;
};