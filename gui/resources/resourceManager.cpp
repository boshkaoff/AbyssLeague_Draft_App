#include "ResourceManager.hpp"

#include <wx/font.h>
#include <wx/fontenum.h>

#include "headers/background.h"
#include "headers/star.h"

// Подключаем файлы
#include "headers/miko.h"
#include "headers/qiqi.h"
#include "headers/yanfei.h"
#include "headers/yaoyao.h"
#include "headers/yelan.h"
#include "headers/yomiya.h"
#include "headers/yunjin.h"
#include "headers/zhongli.h"

#include <iostream>
#include <filesystem>

wxBitmap ResourceManager::background;
wxBitmap ResourceManager::star_back;
std::map<std::string, wxBitmap> ResourceManager::character_images;
std::map<std::string, wxBitmap> ResourceManager::character_images_ico;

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

    LoadCharacterImage("Miko", miko_png, sizeof(miko_png));
    LoadCharacterImage("Qiqi", qiqi_png, sizeof(qiqi_png));
    LoadCharacterImage("Yanfei", yanfei_png, sizeof(yanfei_png));
    LoadCharacterImage("Yaoyao", yaoyao_png, sizeof(yaoyao_png));
    LoadCharacterImage("Yelan", yelan_png, sizeof(yelan_png));
    LoadCharacterImage("Yomiya", yomiya_png, sizeof(yomiya_png));
    LoadCharacterImage("Yunjin", yunjin_png, sizeof(yunjin_png));
    LoadCharacterImage("Zhongli", zhongli_png, sizeof(zhongli_png));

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

wxBitmap ResourceManager::GetCharacterImage(const std::string& name) {

    auto it = character_images.find(name);
    if (it != character_images.end()) {
        return it->second;
    }
    wxLogError("Character image not found: %s", name);
    return wxBitmap();
}

void ResourceManager::LoadCharacterImage(const std::string& name, const unsigned char* data, size_t size) {
    wxBitmap bitmap = wxBitmap::NewFromPNGData(data, size);
    if (bitmap.IsOk()) {
        character_images[name] = bitmap;
    }
    else {
        wxLogError("Failed to load character image: %s", name);
    }
}


void ResourceManager::LoadCharacterImageICO(const std::string& name, const unsigned char* data, size_t size) {
    wxBitmap bitmap = wxBitmap::NewFromPNGData(data, size);
    if (bitmap.IsOk()) {
        character_images_ico[name] = bitmap;
    }
    else {
        wxLogError("Failed to load character image: %s", name);
    }
}

wxBitmap ResourceManager::GetCharacterImageICO(const std::string& name) {

    auto it = character_images_ico.find(name);
    if (it != character_images_ico.end()) {
        return it->second;
    }
    wxLogError("Character image not found: %s", name);
    return wxBitmap();
}