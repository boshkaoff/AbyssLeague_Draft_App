#include "ResourceManager.hpp"

#include <wx/font.h>
#include <wx/fontenum.h>

#include "headers/background.h"
#include "headers/star.h"

// Подключаем файлы
#include "headers/albedo.h"
#include "headers/alhaitam.h"
#include "headers/aloy.h"
#include "headers/alre.h"
#include "headers/amber.h"
#include "headers/ayaka.h"
#include "headers/ayato.h"
#include "headers/baizhu.h"
#include "headers/barbara.h"
#include "headers/beidou.h"
#include "headers/bennet.h"
#include "headers/candace.h"
#include "headers/charlotte.h"
#include "headers/chongun.h"
#include "headers/clorinde.h"
#include "headers/collei.h"
#include "headers/cyno.h"
#include "headers/diluc.h"
#include "headers/dehya.h"
#include "headers/diona.h"
#include "headers/dori.h"
#include "headers/eula.h"
#include "headers/faruzan.h"
#include "headers/fischl.h"
#include "headers/freminet.h"
#include "headers/furina.h"
#include "headers/gaming.h"
#include "headers/ganuy.h"
#include "headers/gorou.h"
#include "headers/heizo.h"
#include "headers/hutao.h"
#include "headers/itto.h"
#include "headers/jean.h"
#include "headers/kachina.h"
#include "headers/kaeya.h"
#include "headers/kaveh.h"
#include "headers/kazuha.h"
#include "headers/keqing.h"
#include "headers/kinich.h"
#include "headers/kirara.h"
#include "headers/klee.h"
#include "headers/kokomi.h"
#include "headers/kuki.h"
#include "headers/layla.h"
#include "headers/lisa.h"
#include "headers/lynette.h"
#include "headers/lyney.h"
#include "headers/mika.h"
#include "headers/miko.h"
#include "headers/mona.h"
#include "headers/mualani.h"
#include "headers/nahida.h"
#include "headers/navia.h"
#include "headers/neuvillette.h"
#include "headers/nilou.h"
#include "headers/ningguang.h"
#include "headers/noelle.h"
#include "headers/qiqi.h"
#include "headers/raiden.h"
#include "headers/razor.h"
#include "headers/rosaria.h"
#include "headers/sara.h"
#include "headers/sayu.h"
#include "headers/shenhe.h"
#include "headers/sucrose.h"
#include "headers/tartaglia.h"
#include "headers/thoma.h"
#include "headers/tighnari.h"
#include "headers/venti.h"
#include "headers/wanderer.h"
#include "headers/wriotheslay.h"
#include "headers/xiangling.h"
#include "headers/xianyn.h"
#include "headers/xiao.h"
#include "headers/xilonen.h"
#include "headers/xingqui.h"
#include "headers/yanfei.h"
#include "headers/yaoyao.h"
#include "headers/yelan.h"
#include "headers/yomiya.h"
#include "headers/yunjin.h"
#include "headers/zhongli.h"

#include "headers/emilie.h"
#include "headers/chevreuse.h"
#include "headers/xinyan.h"
#include "headers/sethos.h"
#include "headers/chiori.h"
#include "headers/ororon.h"
#include "headers/chasca.h"

#include "headers/mavuika.h"
#include "headers/citlali.h"
#include "headers/lanyan.h"

#include "headers/escoffier.h"
#include "headers/iansan.h"
#include "headers/ifa.h"
#include "headers/mizuki.h"
#include "headers/skirk.h"
#include "headers/varesa.h"
#include "headers/dahlia.h"

#include "headers/traveler.h"

// icons
#include "headers/UI_AvatarIcon_Albedo.h"
#include "headers/UI_AvatarIcon_Alhatham.h"
#include "headers/UI_AvatarIcon_Aloy.h"
#include "headers/UI_AvatarIcon_Ambor.h"
#include "headers/UI_AvatarIcon_Arlecchino.h"
#include "headers/UI_AvatarIcon_Ayaka.h"
#include "headers/UI_AvatarIcon_Ayato.h"
#include "headers/UI_AvatarIcon_Baizhuer.h"
#include "headers/UI_AvatarIcon_Barbara.h"
#include "headers/UI_AvatarIcon_Beidou.h"
#include "headers/UI_AvatarIcon_Bennett.h"
#include "headers/UI_AvatarIcon_Candace.h"
#include "headers/UI_AvatarIcon_Charlotte.h"
#include "headers/UI_AvatarIcon_Chasca.h"
#include "headers/UI_AvatarIcon_Chevreuse.h"
#include "headers/UI_AvatarIcon_Chiori.h"
#include "headers/UI_AvatarIcon_Chongyun.h"
#include "headers/UI_AvatarIcon_Clorinde.h"
#include "headers/UI_AvatarIcon_Collei.h"
#include "headers/UI_AvatarIcon_Cyno.h"
#include "headers/UI_AvatarIcon_Dehya.h"
#include "headers/UI_AvatarIcon_Diluc.h"
#include "headers/UI_AvatarIcon_Diona.h"
#include "headers/UI_AvatarIcon_Dori.h"
#include "headers/UI_AvatarIcon_Emilie.h"
#include "headers/UI_AvatarIcon_Eula.h"
#include "headers/UI_AvatarIcon_Faruzan.h"
#include "headers/UI_AvatarIcon_Feiyan.h"
#include "headers/UI_AvatarIcon_Fischl.h"
#include "headers/UI_AvatarIcon_Freminet.h"
#include "headers/UI_AvatarIcon_Furina.h"
#include "headers/UI_AvatarIcon_Gaming.h"
#include "headers/UI_AvatarIcon_Ganyu.h"
#include "headers/UI_AvatarIcon_Gorou.h"
#include "headers/UI_AvatarIcon_Heizo.h"
#include "headers/UI_AvatarIcon_Hutao.h"
#include "headers/UI_AvatarIcon_Itto.h"
#include "headers/UI_AvatarIcon_Kachina.h"
#include "headers/UI_AvatarIcon_Kaeya.h"
#include "headers/UI_AvatarIcon_Kaveh.h"
#include "headers/UI_AvatarIcon_Kazuha.h"
#include "headers/UI_AvatarIcon_Keqing.h"
#include "headers/UI_AvatarIcon_Kinich.h"
#include "headers/UI_AvatarIcon_Klee.h"
#include "headers/UI_AvatarIcon_Kokomi.h"
#include "headers/UI_AvatarIcon_Layla.h"
#include "headers/UI_AvatarIcon_Linette.h"
#include "headers/UI_AvatarIcon_Liney.h"
#include "headers/UI_AvatarIcon_Lisa.h"
#include "headers/UI_AvatarIcon_Liuyun.h"
#include "headers/UI_AvatarIcon_Mika.h"
#include "headers/UI_AvatarIcon_Momoka.h"
#include "headers/UI_AvatarIcon_Mona.h"
#include "headers/UI_AvatarIcon_Mualani.h"
#include "headers/UI_AvatarIcon_Nahida.h"
#include "headers/UI_AvatarIcon_Navia.h"
#include "headers/UI_AvatarIcon_Neuvillette.h"
#include "headers/UI_AvatarIcon_Nilou.h"
#include "headers/UI_AvatarIcon_Ningguang.h"
#include "headers/UI_AvatarIcon_Noel.h"
#include "headers/UI_AvatarIcon_Olorun.h"
#include "headers/UI_AvatarIcon_PlayerBoy.h"
#include "headers/UI_AvatarIcon_PlayerGirl.h"
#include "headers/UI_AvatarIcon_Qin.h"
#include "headers/UI_AvatarIcon_Qiqi.h"
#include "headers/UI_AvatarIcon_Razor.h"
#include "headers/UI_AvatarIcon_Rosaria.h"
#include "headers/UI_AvatarIcon_Sara.h"
#include "headers/UI_AvatarIcon_Sayu.h"
#include "headers/UI_AvatarIcon_Sethos.h"
#include "headers/UI_AvatarIcon_Shenhe.h"
#include "headers/UI_AvatarIcon_Shinobu.h"
#include "headers/UI_AvatarIcon_Shougun.h"
#include "headers/UI_AvatarIcon_Sigewinne.h"
#include "headers/UI_AvatarIcon_Sucrose.h"
#include "headers/UI_AvatarIcon_Tartaglia.h"
#include "headers/UI_AvatarIcon_Tighnari.h"
#include "headers/UI_AvatarIcon_Tohma.h"
#include "headers/UI_AvatarIcon_Venti.h"
#include "headers/UI_AvatarIcon_Wanderer.h"
#include "headers/UI_AvatarIcon_Wriothesley.h"
#include "headers/UI_AvatarIcon_Xiangling.h"
#include "headers/UI_AvatarIcon_Xiao.h"
#include "headers/UI_AvatarIcon_Xilonen.h"
#include "headers/UI_AvatarIcon_Xingqiu.h"
#include "headers/UI_AvatarIcon_Xinyan.h"
#include "headers/UI_AvatarIcon_Yae.h"
#include "headers/UI_AvatarIcon_Yaoyao.h"
#include "headers/UI_AvatarIcon_Yelan.h"
#include "headers/UI_AvatarIcon_Yoimiya.h"
#include "headers/UI_AvatarIcon_Yunjin.h"
#include "headers/UI_AvatarIcon_Zhongli.h"

#include "headers/UI_AvatarIcon_Citlali.h"
#include "headers/UI_AvatarIcon_Mavuika.h"
#include "headers/UI_AvatarIcon_Lanyan.h"

#include "headers/dahlia_115_icon.h"
#include "headers/escoffier_112_icon.h"
#include "headers/iansan_110_icon.h"
#include "headers/ifa_113_icon.h"
#include "headers/mizuki_109_icon.h"
#include "headers/skirknew_114_icon.h"
#include "headers/varesa_111_icon.h"

#include "headers/Element_Anemo.h"
#include "headers/Element_Cryo.h"
#include "headers/Element_Pyro.h"
#include "headers/Element_Dendro.h"
#include "headers/Element_Geo.h"
#include "headers/Element_Hydro.h"
#include "headers/Element_Electro.h"

#include <iostream>
#include <filesystem>

wxBitmap ResourceManager::background;
wxBitmap ResourceManager::star_back;
std::map<std::string, wxBitmap> ResourceManager::character_images;
std::map<std::string, wxBitmap> ResourceManager::character_images_ico;
std::map<std::string, wxBitmap> ResourceManager::element_images;
std::vector<HANDLE> ResourceManager::fontHandlers;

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

    LoadElementImage("Pyro", Element_Pyro_png, sizeof(Element_Pyro_png));
    LoadElementImage("Cryo", Element_Cryo_png, sizeof(Element_Cryo_png));
    LoadElementImage("Electro", Element_Electro_png, sizeof(Element_Electro_png));
    LoadElementImage("Hydro", Element_Hydro_png, sizeof(Element_Hydro_png));
    LoadElementImage("Geo", Element_Geo_png, sizeof(Element_Geo_png));
    LoadElementImage("Anemo", Element_Anemo_png, sizeof(Element_Anemo_png));
    LoadElementImage("Dendro", Element_Dendro_png, sizeof(Element_Dendro_png));

    LoadAllCharSplashArts();
    LoadAllCharacterIcons();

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

wxBitmap ResourceManager::GetIcon(const std::string& name)
{
    auto it = element_images.find(name);
    if (it != element_images.end()) {
        return it->second;
    }
    wxLogError("Character image not found: %s", name);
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

void ResourceManager::LoadAllCharSplashArts()
{

    LoadCharacterImage("Albedo", albedo_png, sizeof(albedo_png));
    LoadCharacterImage("Alhaitham", alhaitam_png, sizeof(alhaitam_png));
    LoadCharacterImage("Aloy", aloy_png, sizeof(aloy_png));
    LoadCharacterImage("Arlecchino", alre_png, sizeof(alre_png));
    LoadCharacterImage("Amber", amber_png, sizeof(amber_png));
    LoadCharacterImage("Kamisato Ayaka", ayaka_png, sizeof(ayaka_png));
    LoadCharacterImage("Kamisato Ayato", ayato_png, sizeof(ayato_png));
    LoadCharacterImage("Baizhu", baizhu_png, sizeof(baizhu_png));
    LoadCharacterImage("Barbara", barbara_png, sizeof(barbara_png));
    LoadCharacterImage("Beidou", beidou_png, sizeof(beidou_png));
    LoadCharacterImage("Bennett", bennet_png, sizeof(bennet_png));
    LoadCharacterImage("Candace", candace_png, sizeof(candace_png));
    LoadCharacterImage("Charlotte", charlotte_png, sizeof(charlotte_png));
    LoadCharacterImage("Chongyun", chongun_png, sizeof(chongun_png));
    LoadCharacterImage("Clorinde", clorinde_png, sizeof(clorinde_png));
    LoadCharacterImage("Collei", collei_png, sizeof(collei_png));
    LoadCharacterImage("Cyno", cyno_png, sizeof(cyno_png));
    LoadCharacterImage("Diluc", diluc_png, sizeof(diluc_png));
    LoadCharacterImage("Dehya", dehya_png, sizeof(dehya_png));
    LoadCharacterImage("Diona", diona_png, sizeof(diona_png));
    LoadCharacterImage("Dori", dori_png, sizeof(dori_png));
    LoadCharacterImage("Eula", eula_png, sizeof(eula_png));
    LoadCharacterImage("Faruzan", faruzan_png, sizeof(faruzan_png));
    LoadCharacterImage("Fischl", fischl_png, sizeof(fischl_png));
    LoadCharacterImage("Freminet", freminet_png, sizeof(freminet_png));
    LoadCharacterImage("Furina", furina_png, sizeof(furina_png));
    LoadCharacterImage("Gaming", gaming_png, sizeof(gaming_png));
    LoadCharacterImage("Ganyu", ganuy_png, sizeof(ganuy_png));
    LoadCharacterImage("Gorou", gorou_png, sizeof(gorou_png));
    LoadCharacterImage("Shikanoin Heizou", heizo_png, sizeof(heizo_png));
    LoadCharacterImage("Hu Tao", hutao_png, sizeof(hutao_png));
    LoadCharacterImage("Arataki Itto", itto_png, sizeof(itto_png));
    LoadCharacterImage("Jean", jean_png, sizeof(jean_png));
    LoadCharacterImage("Kachina", kachina_png, sizeof(kachina_png));
    LoadCharacterImage("Kaeya", kaeya_png, sizeof(kaeya_png));
    LoadCharacterImage("Kaveh", kaveh_png, sizeof(kaveh_png));
    LoadCharacterImage("Kaedehara Kazuha", kazuha_png, sizeof(kazuha_png));
    LoadCharacterImage("Keqing", keqing_png, sizeof(keqing_png));
    LoadCharacterImage("Kinich", kinich_png, sizeof(kinich_png));
    LoadCharacterImage("Kirara", kirara_png, sizeof(kirara_png));
    LoadCharacterImage("Klee", klee_png, sizeof(klee_png));
    LoadCharacterImage("Sangonomiya Kokomi", kokomi_png, sizeof(kokomi_png));
    LoadCharacterImage("Kuki Shinobu", kuki_png, sizeof(kuki_png));
    LoadCharacterImage("Layla", layla_png, sizeof(layla_png));
    LoadCharacterImage("Lisa", lisa_png, sizeof(lisa_png));
    LoadCharacterImage("Lynette", lynette_png, sizeof(lynette_png));
    LoadCharacterImage("Lyney", lyney_png, sizeof(lyney_png));
    LoadCharacterImage("Mika", mika_png, sizeof(mika_png));
    LoadCharacterImage("Yae Miko", miko_png, sizeof(miko_png));
    LoadCharacterImage("Mona", mona_png, sizeof(mona_png));
    LoadCharacterImage("Mualani", mualani_png, sizeof(mualani_png));
    LoadCharacterImage("Nahida", nahida_png, sizeof(nahida_png));
    LoadCharacterImage("Navia", navia_png, sizeof(navia_png));
    LoadCharacterImage("Neuvillette", neuvillette_png, sizeof(neuvillette_png));
    LoadCharacterImage("Nilou", nilou_png, sizeof(nilou_png));
    LoadCharacterImage("Ningguang", ningguang_png, sizeof(ningguang_png));
    LoadCharacterImage("Noelle", noelle_png, sizeof(noelle_png));
    LoadCharacterImage("Qiqi", qiqi_png, sizeof(qiqi_png));
    LoadCharacterImage("Raiden Shogun", raiden_png, sizeof(raiden_png));
    LoadCharacterImage("Razor", razor_png, sizeof(razor_png));
    LoadCharacterImage("Rosaria", rosaria_png, sizeof(rosaria_png));
    LoadCharacterImage("Kujou Sara", sara_png, sizeof(sara_png));
    LoadCharacterImage("Sayu", sayu_png, sizeof(sayu_png));
    LoadCharacterImage("Shenhe", shenhe_png, sizeof(shenhe_png));
    LoadCharacterImage("Sucrose", sucrose_png, sizeof(sucrose_png));
    LoadCharacterImage("Tartaglia", tartaglia_png, sizeof(tartaglia_png));
    LoadCharacterImage("Thoma", thoma_png, sizeof(thoma_png));
    LoadCharacterImage("Tighnari", tighnari_png, sizeof(tighnari_png));
    LoadCharacterImage("Venti", venti_png, sizeof(venti_png));
    LoadCharacterImage("Wanderer", wanderer_png, sizeof(wanderer_png));
    LoadCharacterImage("Wriothesley", wriotheslay_png, sizeof(wriotheslay_png));
    LoadCharacterImage("Xiangling", xiangling_png, sizeof(xiangling_png));
    LoadCharacterImage("Xianyun", xianyn_png, sizeof(xianyn_png));
    LoadCharacterImage("Xiao", xiao_png, sizeof(xiao_png));
    LoadCharacterImage("Xilonen", xilonen_png, sizeof(xilonen_png));
    LoadCharacterImage("Xingqiu", xingqui_png, sizeof(xingqui_png));
    LoadCharacterImage("Yanfei", yanfei_png, sizeof(yanfei_png));
    LoadCharacterImage("Yaoyao", yaoyao_png, sizeof(yaoyao_png));
    LoadCharacterImage("Yelan", yelan_png, sizeof(yelan_png));
    LoadCharacterImage("Yoimiya", yomiya_png, sizeof(yomiya_png));
    LoadCharacterImage("Yun Jin", yunjin_png, sizeof(yunjin_png));
    LoadCharacterImage("Zhongli", zhongli_png, sizeof(zhongli_png));

    LoadCharacterImage("Emilie", emilie_png, sizeof(emilie_png));
    LoadCharacterImage("Chevreuse", chevreuse_png, sizeof(chevreuse_png));
    LoadCharacterImage("Xinyan", xinyan_png, sizeof(xinyan_png));
    LoadCharacterImage("Sethos", sethos_png, sizeof(sethos_png));
    LoadCharacterImage("Chiori", chiori_png, sizeof(chiori_png));
    LoadCharacterImage("Ororon", ororon_png, sizeof(ororon_png));
    LoadCharacterImage("Chasca", chasca_png, sizeof(chasca_png));

    LoadCharacterImage("Mavuika", mavuika_png, sizeof(mavuika_png));
    LoadCharacterImage("Citlali", Citlali_png, sizeof(Citlali_png));
    LoadCharacterImage("Lanyan", lanyan_png, sizeof(lanyan_png));
    LoadCharacterImage("Traveler", traveler_png, sizeof(traveler_png));

    LoadCharacterImage("Mizuki", mizuki_png, sizeof(mizuki_png));
    LoadCharacterImage("Varesa", varesa_png, sizeof(varesa_png));
    LoadCharacterImage("Iansan", iansan_png, sizeof(iansan_png));
    LoadCharacterImage("Escoffier", escoffier_png, sizeof(escoffier_png));
    LoadCharacterImage("Ifa", ifa_png, sizeof(ifa_png));
    LoadCharacterImage("Skirk", skirk_png, sizeof(skirk_png));
    LoadCharacterImage("Dahlia", dahlia_png, sizeof(dahlia_png));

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

void ResourceManager::LoadElementImage(const std::string& name, const unsigned char* data, size_t size)
{
    wxBitmap bitmap = wxBitmap::NewFromPNGData(data, size);
    if (bitmap.IsOk()) {
        element_images[name] = bitmap;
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

void ResourceManager::LoadAllCharacterIcons() {
    LoadCharacterImageICO("Albedo", UI_AvatarIcon_Albedo_png, sizeof(UI_AvatarIcon_Albedo_png));
    LoadCharacterImageICO("Alhaitham", UI_AvatarIcon_Alhatham_png, sizeof(UI_AvatarIcon_Alhatham_png));
    LoadCharacterImageICO("Aloy", UI_AvatarIcon_Aloy_png, sizeof(UI_AvatarIcon_Aloy_png));
    LoadCharacterImageICO("Amber", UI_AvatarIcon_Ambor_png, sizeof(UI_AvatarIcon_Ambor_png));
    LoadCharacterImageICO("Arlecchino", UI_AvatarIcon_Arlecchino_png, sizeof(UI_AvatarIcon_Arlecchino_png));
    LoadCharacterImageICO("Kamisato Ayaka", UI_AvatarIcon_Ayaka_png, sizeof(UI_AvatarIcon_Ayaka_png));
    LoadCharacterImageICO("Kamisato Ayato", UI_AvatarIcon_Ayato_png, sizeof(UI_AvatarIcon_Ayato_png));
    LoadCharacterImageICO("Baizhu", UI_AvatarIcon_Baizhuer_png, sizeof(UI_AvatarIcon_Baizhuer_png));
    LoadCharacterImageICO("Barbara", UI_AvatarIcon_Barbara_png, sizeof(UI_AvatarIcon_Barbara_png));
    LoadCharacterImageICO("Beidou", UI_AvatarIcon_Beidou_png, sizeof(UI_AvatarIcon_Beidou_png));
    LoadCharacterImageICO("Bennett", UI_AvatarIcon_Bennett_png, sizeof(UI_AvatarIcon_Bennett_png));
    LoadCharacterImageICO("Candace", UI_AvatarIcon_Candace_png, sizeof(UI_AvatarIcon_Candace_png));
    LoadCharacterImageICO("Charlotte", UI_AvatarIcon_Charlotte_png, sizeof(UI_AvatarIcon_Charlotte_png));
    LoadCharacterImageICO("Chasca", UI_AvatarIcon_Chasca_png, sizeof(UI_AvatarIcon_Chasca_png));
    LoadCharacterImageICO("Chevreuse", UI_AvatarIcon_Chevreuse_png, sizeof(UI_AvatarIcon_Chevreuse_png));
    LoadCharacterImageICO("Chiori", UI_AvatarIcon_Chiori_png, sizeof(UI_AvatarIcon_Chiori_png));
    LoadCharacterImageICO("Chongyun", UI_AvatarIcon_Chongyun_png, sizeof(UI_AvatarIcon_Chongyun_png));
    LoadCharacterImageICO("Clorinde", UI_AvatarIcon_Clorinde_png, sizeof(UI_AvatarIcon_Clorinde_png));
    LoadCharacterImageICO("Collei", UI_AvatarIcon_Collei_png, sizeof(UI_AvatarIcon_Collei_png));
    LoadCharacterImageICO("Cyno", UI_AvatarIcon_Cyno_png, sizeof(UI_AvatarIcon_Cyno_png));
    LoadCharacterImageICO("Dehya", UI_AvatarIcon_Dehya_png, sizeof(UI_AvatarIcon_Dehya_png));
    LoadCharacterImageICO("Diluc", UI_AvatarIcon_Diluc_png, sizeof(UI_AvatarIcon_Diluc_png));
    LoadCharacterImageICO("Diona", UI_AvatarIcon_Diona_png, sizeof(UI_AvatarIcon_Diona_png));
    LoadCharacterImageICO("Dori", UI_AvatarIcon_Dori_png, sizeof(UI_AvatarIcon_Dori_png));
    LoadCharacterImageICO("Emilie", UI_AvatarIcon_Emilie_png, sizeof(UI_AvatarIcon_Emilie_png));
    LoadCharacterImageICO("Eula", UI_AvatarIcon_Eula_png, sizeof(UI_AvatarIcon_Eula_png));
    LoadCharacterImageICO("Faruzan", UI_AvatarIcon_Faruzan_png, sizeof(UI_AvatarIcon_Faruzan_png));
    LoadCharacterImageICO("Yanfei", UI_AvatarIcon_Feiyan_png, sizeof(UI_AvatarIcon_Feiyan_png));
    LoadCharacterImageICO("Fischl", UI_AvatarIcon_Fischl_png, sizeof(UI_AvatarIcon_Fischl_png));
    LoadCharacterImageICO("Freminet", UI_AvatarIcon_Freminet_png, sizeof(UI_AvatarIcon_Freminet_png));
    LoadCharacterImageICO("Furina", UI_AvatarIcon_Furina_png, sizeof(UI_AvatarIcon_Furina_png));
    LoadCharacterImageICO("Gaming", UI_AvatarIcon_Gaming_png, sizeof(UI_AvatarIcon_Gaming_png));
    LoadCharacterImageICO("Ganyu", UI_AvatarIcon_Ganyu_png, sizeof(UI_AvatarIcon_Ganyu_png));
    LoadCharacterImageICO("Gorou", UI_AvatarIcon_Gorou_png, sizeof(UI_AvatarIcon_Gorou_png));
    LoadCharacterImageICO("Shikanoin Heizou", UI_AvatarIcon_Heizo_png, sizeof(UI_AvatarIcon_Heizo_png));
    LoadCharacterImageICO("Hu Tao", UI_AvatarIcon_Hutao_png, sizeof(UI_AvatarIcon_Hutao_png));
    LoadCharacterImageICO("Arataki Itto", UI_AvatarIcon_Itto_png, sizeof(UI_AvatarIcon_Itto_png));
    LoadCharacterImageICO("Kachina", UI_AvatarIcon_Kachina_png, sizeof(UI_AvatarIcon_Kachina_png));
    LoadCharacterImageICO("Kaeya", UI_AvatarIcon_Kaeya_png, sizeof(UI_AvatarIcon_Kaeya_png));
    LoadCharacterImageICO("Kaveh", UI_AvatarIcon_Kaveh_png, sizeof(UI_AvatarIcon_Kaveh_png));
    LoadCharacterImageICO("Kaedehara Kazuha", UI_AvatarIcon_Kazuha_png, sizeof(UI_AvatarIcon_Kazuha_png));
    LoadCharacterImageICO("Keqing", UI_AvatarIcon_Keqing_png, sizeof(UI_AvatarIcon_Keqing_png));
    LoadCharacterImageICO("Kinich", UI_AvatarIcon_Kinich_png, sizeof(UI_AvatarIcon_Kinich_png));
    LoadCharacterImageICO("Klee", UI_AvatarIcon_Klee_png, sizeof(UI_AvatarIcon_Klee_png));
    LoadCharacterImageICO("Sangonomiya Kokomi", UI_AvatarIcon_Kokomi_png, sizeof(UI_AvatarIcon_Kokomi_png));
    LoadCharacterImageICO("Layla", UI_AvatarIcon_Layla_png, sizeof(UI_AvatarIcon_Layla_png));
    LoadCharacterImageICO("Lynette", UI_AvatarIcon_Linette_png, sizeof(UI_AvatarIcon_Linette_png));
    LoadCharacterImageICO("Lyney", UI_AvatarIcon_Liney_png, sizeof(UI_AvatarIcon_Liney_png));
    LoadCharacterImageICO("Lisa", UI_AvatarIcon_Lisa_png, sizeof(UI_AvatarIcon_Lisa_png));
    LoadCharacterImageICO("Xianyun", UI_AvatarIcon_Liuyun_png, sizeof(UI_AvatarIcon_Liuyun_png));
    LoadCharacterImageICO("Mika", UI_AvatarIcon_Mika_png, sizeof(UI_AvatarIcon_Mika_png));
    LoadCharacterImageICO("Kirara", UI_AvatarIcon_Momoka_png, sizeof(UI_AvatarIcon_Momoka_png));
    LoadCharacterImageICO("Mona", UI_AvatarIcon_Mona_png, sizeof(UI_AvatarIcon_Mona_png));
    LoadCharacterImageICO("Mualani", UI_AvatarIcon_Mualani_png, sizeof(UI_AvatarIcon_Mualani_png));
    LoadCharacterImageICO("Nahida", UI_AvatarIcon_Nahida_png, sizeof(UI_AvatarIcon_Nahida_png));
    LoadCharacterImageICO("Navia", UI_AvatarIcon_Navia_png, sizeof(UI_AvatarIcon_Navia_png));
    LoadCharacterImageICO("Neuvillette", UI_AvatarIcon_Neuvillette_png, sizeof(UI_AvatarIcon_Neuvillette_png));
    LoadCharacterImageICO("Nilou", UI_AvatarIcon_Nilou_png, sizeof(UI_AvatarIcon_Nilou_png));
    LoadCharacterImageICO("Ningguang", UI_AvatarIcon_Ningguang_png, sizeof(UI_AvatarIcon_Ningguang_png));
    LoadCharacterImageICO("Noelle", UI_AvatarIcon_Noel_png, sizeof(UI_AvatarIcon_Noel_png));
    LoadCharacterImageICO("Ororon", UI_AvatarIcon_Olorun_png, sizeof(UI_AvatarIcon_Olorun_png));
    LoadCharacterImageICO("Traveler", UI_AvatarIcon_PlayerBoy_png, sizeof(UI_AvatarIcon_PlayerBoy_png));
    LoadCharacterImageICO("TravelerM", UI_AvatarIcon_PlayerGirl_png, sizeof(UI_AvatarIcon_PlayerGirl_png));
    LoadCharacterImageICO("Jean", UI_AvatarIcon_Qin_png, sizeof(UI_AvatarIcon_Qin_png));
    LoadCharacterImageICO("Qiqi", UI_AvatarIcon_Qiqi_png, sizeof(UI_AvatarIcon_Qiqi_png));
    LoadCharacterImageICO("Razor", UI_AvatarIcon_Razor_png, sizeof(UI_AvatarIcon_Razor_png));
    LoadCharacterImageICO("Rosaria", UI_AvatarIcon_Rosaria_png, sizeof(UI_AvatarIcon_Rosaria_png));
    LoadCharacterImageICO("Kujou Sara", UI_AvatarIcon_Sara_png, sizeof(UI_AvatarIcon_Sara_png));
    LoadCharacterImageICO("Sayu", UI_AvatarIcon_Sayu_png, sizeof(UI_AvatarIcon_Sayu_png));
    LoadCharacterImageICO("Sethos", UI_AvatarIcon_Sethos_png, sizeof(UI_AvatarIcon_Sethos_png));
    LoadCharacterImageICO("Shenhe", UI_AvatarIcon_Shenhe_png, sizeof(UI_AvatarIcon_Shenhe_png));
    LoadCharacterImageICO("Kuki Shinobu", UI_AvatarIcon_Shinobu_png, sizeof(UI_AvatarIcon_Shinobu_png));
    LoadCharacterImageICO("Raiden Shogun", UI_AvatarIcon_Shougun_png, sizeof(UI_AvatarIcon_Shougun_png));
    LoadCharacterImageICO("Sigewinne", UI_AvatarIcon_Sigewinne_png, sizeof(UI_AvatarIcon_Sigewinne_png));
    LoadCharacterImageICO("Sucrose", UI_AvatarIcon_Sucrose_png, sizeof(UI_AvatarIcon_Sucrose_png));
    LoadCharacterImageICO("Tartaglia", UI_AvatarIcon_Tartaglia_png, sizeof(UI_AvatarIcon_Tartaglia_png));
    LoadCharacterImageICO("Tighnari", UI_AvatarIcon_Tighnari_png, sizeof(UI_AvatarIcon_Tighnari_png));
    LoadCharacterImageICO("Thoma", UI_AvatarIcon_Tohma_png, sizeof(UI_AvatarIcon_Tohma_png));
    LoadCharacterImageICO("Venti", UI_AvatarIcon_Venti_png, sizeof(UI_AvatarIcon_Venti_png));
    LoadCharacterImageICO("Wanderer", UI_AvatarIcon_Wanderer_png, sizeof(UI_AvatarIcon_Wanderer_png));
    LoadCharacterImageICO("Wriothesley", UI_AvatarIcon_Wriothesley_png, sizeof(UI_AvatarIcon_Wriothesley_png));
    LoadCharacterImageICO("Xiangling", UI_AvatarIcon_Xiangling_png, sizeof(UI_AvatarIcon_Xiangling_png));
    LoadCharacterImageICO("Xiao", UI_AvatarIcon_Xiao_png, sizeof(UI_AvatarIcon_Xiao_png));
    LoadCharacterImageICO("Xilonen", UI_AvatarIcon_Xilonen_png, sizeof(UI_AvatarIcon_Xilonen_png));
    LoadCharacterImageICO("Xingqiu", UI_AvatarIcon_Xingqiu_png, sizeof(UI_AvatarIcon_Xingqiu_png));
    LoadCharacterImageICO("Xinyan", UI_AvatarIcon_Xinyan_png, sizeof(UI_AvatarIcon_Xinyan_png));
    LoadCharacterImageICO("Yae Miko", UI_AvatarIcon_Yae_png, sizeof(UI_AvatarIcon_Yae_png));
    LoadCharacterImageICO("Yaoyao", UI_AvatarIcon_Yaoyao_png, sizeof(UI_AvatarIcon_Yaoyao_png));
    LoadCharacterImageICO("Yelan", UI_AvatarIcon_Yelan_png, sizeof(UI_AvatarIcon_Yelan_png));
    LoadCharacterImageICO("Yoimiya", UI_AvatarIcon_Yoimiya_png, sizeof(UI_AvatarIcon_Yoimiya_png));
    LoadCharacterImageICO("Yun Jin", UI_AvatarIcon_Yunjin_png, sizeof(UI_AvatarIcon_Yunjin_png));
    LoadCharacterImageICO("Zhongli", UI_AvatarIcon_Zhongli_png, sizeof(UI_AvatarIcon_Zhongli_png));

    LoadCharacterImageICO("Mavuika", UI_AvatarIcon_Mavuika_png, sizeof(UI_AvatarIcon_Mavuika_png));
    LoadCharacterImageICO("Citlali", UI_AvatarIcon_Citlali_png, sizeof(UI_AvatarIcon_Citlali_png));
    LoadCharacterImageICO("Lanyan", UI_AvatarIcon_Lanyan_png, sizeof(UI_AvatarIcon_Lanyan_png));

    LoadCharacterImageICO("Mizuki", mizuki_109_icon_png, sizeof(mizuki_109_icon_png));
    LoadCharacterImageICO("Varesa", varesa_111_icon_png, sizeof(varesa_111_icon_png));
    LoadCharacterImageICO("Iansan", iansan_110_icon_png, sizeof(iansan_110_icon_png));
    LoadCharacterImageICO("Escoffier", escoffier_112_icon_png, sizeof(escoffier_112_icon_png));
    LoadCharacterImageICO("Ifa", ifa_113_icon_png, sizeof(ifa_113_icon_png));
    LoadCharacterImageICO("Skirk", skirknew_114_icon_png, sizeof(skirknew_114_icon_png));
    LoadCharacterImageICO("Dahlia", dahlia_115_icon_png, sizeof(dahlia_115_icon_png));
}


void ResourceManager::SetFont()
{

    struct FontResource
    {
        int resourceID;
        const char* description;
    } fonts[] = {
        {IDR_FONT_THIN, "Thin"},
        {IDR_FONT_REGULAR, "Regular"},
        {IDR_FONT_BOLD, "Bold"},
        {IDR_FONT_BLACK, "Black"},
        {IDR_FONT_LIGHT, "Light"},
        {IDR_FONT_MEDIUM, "Medium"},
        {IDR_FONT_SEMIBOLD, "SemiBold"},
        {IDR_FONT_EXTRABOLD, "ExtraBold"},
        {IDR_FONT_EXTRALIGHT, "ExtraLight"}
    };

    for (const auto& font : fonts)
    {
        HRSRC hRes = FindResource(NULL, MAKEINTRESOURCE(font.resourceID), RT_RCDATA);
        if (!hRes)
        {
            wxLogError("Error in find resource: %s", font.description);
            continue;
        }

        HGLOBAL hMem = LoadResource(NULL, hRes);
        if (!hMem) continue;

        DWORD size = SizeofResource(NULL, hRes);
        void* pFontData = LockResource(hMem);

        DWORD numFonts = 0;
        HANDLE fontHandle = AddFontMemResourceEx(pFontData, size, NULL, &numFonts);
        if (fontHandle)
        {
            fontHandlers.push_back(fontHandle);
            wxLogMessage("Font %s secc.", font.description);
        }
        else
        {
            wxLogError("Cant register font: %s", font.description);
        }
    }

}