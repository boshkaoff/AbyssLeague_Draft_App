#include "ResourceManager.hpp"

#include <wx/font.h>
#include <wx/fontenum.h>

#include "headers/background.h"

#include <iostream>
#include <filesystem>

// Инициализация статических переменных класса ResourceManager
wxBitmap ResourceManager::background;

void ResourceManager::Initialize() {
    std::cout << "Started Initializing Images\n";

  
    background = wxBitmap::NewFromPNGData(background_png, sizeof(background_png));
    if (!background.IsOk()) {
        wxLogError("Failed to load 'background' image.");
    }

    std::cout << "Done Initializing Images\n";
}

wxBitmap ResourceManager::GetBackground()
{
    return background;
}

