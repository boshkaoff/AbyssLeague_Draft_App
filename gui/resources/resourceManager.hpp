#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include <wx/wx.h>
#include <wx/image.h>
#include <wx/mstream.h>

class ResourceManager {
public:
    static void Initialize(); // Инициализация всех ресурсов

    // Методы для доступа к ресурсам
    static wxBitmap GetBackground();

private:

    static wxBitmap background;
};

#endif // RESOURCEMANAGER_H
