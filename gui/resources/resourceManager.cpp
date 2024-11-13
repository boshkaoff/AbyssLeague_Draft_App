#include "ResourceManager.hpp"

#include <wx/font.h>
#include <wx/fontenum.h>

#include "headers/background.h"
#include "headers/star.h"

#include <iostream>
#include <filesystem>

wxBitmap ResourceManager::background;
wxBitmap ResourceManager::star_back;

void ResourceManager::Initialize() {
    std::cout << "Started Initializing Images\n";

    background = wxBitmap::NewFromPNGData(background_png, sizeof(background_png));
    if (!background.IsOk()) {
        wxLogError("Failed to load 'background' image.");
    }
    star_back = wxBitmap::NewFromPNGData(star_png, sizeof(star_png));
    if (!star_back.IsOk()) {
        wxLogError("Failed to load 'background' image.");
    }

    std::cout << "Done Initializing Images\n";
}

wxBitmap ResourceManager::GetBackground()
{
    return background;
}

wxBitmap ResourceManager::GetStar()
{
    return star_back;
}

wxBitmap ResourceManager::GetIcon(ICONS icon)
{
    return wxBitmap();
}

wxBitmap ResourceManager::GetCharacterImage(std::string name)
{
    return wxBitmap();
}

