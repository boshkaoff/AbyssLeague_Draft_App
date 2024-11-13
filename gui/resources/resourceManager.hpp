#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include <wx/wx.h>
#include <wx/image.h>
#include <wx/mstream.h>

enum class ICONS
{
    PYRO,
    CRYO,
    ELECTRO,
    HYDRO,
    GEO,
    ANEMO,
    DENDRO
};

class ResourceManager {
public:
    static void Initialize();

    static wxBitmap GetBackground();
    static wxBitmap GetStar();
    static wxBitmap GetIcon(ICONS icon);
    static wxBitmap GetCharacterImage(std::string name);

private:

    static wxBitmap background;
    static wxBitmap star_back;
};

#endif // RESOURCEMANAGER_H
