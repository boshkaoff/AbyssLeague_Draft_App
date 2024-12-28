#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include <wx/wx.h>
#include <wx/image.h>
#include <wx/mstream.h>

#include <map>

#include "resource.h"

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

    static wxBitmap GetIcon(const std::string& name);
    static wxBitmap GetCharacterImage(const std::string& name);
    static wxBitmap GetCharacterImageICO(const std::string& name);

private:

    static wxBitmap background;
    static wxBitmap star_back;

    static void LoadAllCharSplashArts();
    static void LoadAllCharacterIcons();
    static void SetFont();

    static std::map<std::string, wxBitmap> element_images;
    static std::map<std::string, wxBitmap> character_images;
    static std::map<std::string, wxBitmap> character_images_ico;
    static std::vector<HANDLE> fontHandlers;
    
    static void LoadCharacterImage(const std::string& name, const unsigned char* data, size_t size);
    
    static void LoadElementImage(const std::string& name, const unsigned char* data, size_t size);

    static void LoadCharacterImageICO(const std::string& name, const unsigned char* data, size_t size);
};

#endif // RESOURCEMANAGER_H
