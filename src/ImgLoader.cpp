#include "ImgLoader.h"
#include "DirectImageRasterizer.h"
#include "plugin.h"

#ifdef GTASA
CSprite2d ImgLoader::controllerPs2;
CSprite2d ImgLoader::skipHigh;
CSprite2d ImgLoader::skipIcon;
CSprite2d ImgLoader::x360Back;
CSprite2d ImgLoader::ps3Select;
CSprite2d ImgLoader::ps3Controller;
CSprite2d ImgLoader::x360Controller;
bool ImgLoader::frontendSkyUiAvailable = false;
#else
CSprite2d ImgLoader::feController;
CSprite2d ImgLoader::feArrows[4];
#endif

std::array<CSprite2d, ImgLoader::NUM_PC_BTNS> ImgLoader::pcbtns = {};
std::array<CSprite2d, ImgLoader::NUM_CONTROLLER_BTNS> ImgLoader::x360btns = {};
std::array<CSprite2d, ImgLoader::NUM_CONTROLLER_BTNS> ImgLoader::ps3btns = {};
bool ImgLoader::pcbtnsAvailable = false;
bool ImgLoader::x360btnsAvailable = false;
bool ImgLoader::ps3btnsAvailable = false;

static const char* const kPcButtonNames[ImgLoader::NUM_PC_BTNS] = {
    "padenter", "1", "27", "112", "46", "MWH", "L", "2",
    "37", "39", "38", "40", "32", "116", "33", "34"
};

static const char* const kControllerButtonNames[ImgLoader::NUM_CONTROLLER_BTNS] = {
    "cross", "circle", "square", "triangle",
    "l1", "l2", "l3", "r1", "r2", "r3",
    "dlr", "dud", "up", "down", "left", "right"
};

static void UnloadSprite(CSprite2d& sprite) {
    if (sprite.m_pTexture) {
        RwTextureDestroy(sprite.m_pTexture);
        sprite.m_pTexture = nullptr;
    }
}

static RwTexture* LoadFolderPng(const char* folderPath, const char* fileName) {
    RwTexture* texture = nullptr;

    texture = DirectImageRasterizer::FindPNGinFolderPath(folderPath, fileName, 0, 0, false, 0);
    if (texture) {
        RwTextureSetAddressing(texture, rwTEXTUREADDRESSCLAMP);
    }
    return texture;
}

static bool LoadButtonFolder(const char* folderPath, const char* const* names, CSprite2d* sprites, int count) {
    bool anyLoaded = false;
    int i = 0;

    for (i = 0; i < count; ++i) {
        sprites[i].m_pTexture = LoadFolderPng(folderPath, names[i]);
        if (sprites[i].m_pTexture) {
            anyLoaded = true;
        }
    }
    return anyLoaded;
}

static void UnloadButtonArray(CSprite2d* sprites, int count) {
    int i = 0;

    for (i = 0; i < count; ++i) {
        UnloadSprite(sprites[i]);
    }
}

void ImgLoader::LoadAll() {
#ifndef GTASA
    static const char* const kArrowNames[4] = {
        "fe_arrows1",
        "fe_arrows2",
        "fe_arrows3",
        "fe_arrows4"
    };
    int i = 0;
#endif
    const char* frontendDir = nullptr;
#ifdef GTASA
    const char* hudDir = nullptr;
    const char* frontendSkyUiDir = nullptr;
#endif

    DirectImageRasterizer::EnsureLoaded();
    UnloadAll();

    frontendDir = PLUGIN_PATH("SkyUI\\frontend");
#ifdef GTASA
    controllerPs2.m_pTexture = LoadFolderPng(frontendDir, "CONTROLLER_PS2");

    hudDir = PLUGIN_PATH("SkyUI\\hud");
    skipHigh.m_pTexture = LoadFolderPng(hudDir, "SkipHigh");
    skipIcon.m_pTexture = LoadFolderPng(hudDir, "SkipIcon");

    frontendSkyUiDir = PLUGIN_PATH("SkyUI\\frontend_SkyUI");
    x360Back.m_pTexture = LoadFolderPng(frontendSkyUiDir, "x360_back");
    ps3Select.m_pTexture = LoadFolderPng(frontendSkyUiDir, "ps3_select");
    ps3Controller.m_pTexture = LoadFolderPng(frontendSkyUiDir, "ps3_controller");
    x360Controller.m_pTexture = LoadFolderPng(frontendSkyUiDir, "x360_controller");
    frontendSkyUiAvailable =
        x360Back.m_pTexture || ps3Select.m_pTexture ||
        ps3Controller.m_pTexture || x360Controller.m_pTexture;
#else
    feController.m_pTexture = LoadFolderPng(frontendDir, "fe_controller");
    for (i = 0; i < 4; ++i) {
        feArrows[i].m_pTexture = LoadFolderPng(frontendDir, kArrowNames[i]);
    }
#endif

    pcbtnsAvailable = LoadButtonFolder(PLUGIN_PATH("SkyUI\\pcbtns"), kPcButtonNames, pcbtns.data(), NUM_PC_BTNS);
    x360btnsAvailable = LoadButtonFolder(PLUGIN_PATH("SkyUI\\x360btns"), kControllerButtonNames, x360btns.data(), NUM_CONTROLLER_BTNS);
    ps3btnsAvailable = LoadButtonFolder(PLUGIN_PATH("SkyUI\\ps3btns"), kControllerButtonNames, ps3btns.data(), NUM_CONTROLLER_BTNS);
}

void ImgLoader::UnloadAll() {
#ifdef GTASA
    UnloadSprite(controllerPs2);
    UnloadSprite(skipHigh);
    UnloadSprite(skipIcon);
    UnloadSprite(x360Back);
    UnloadSprite(ps3Select);
    UnloadSprite(ps3Controller);
    UnloadSprite(x360Controller);
    frontendSkyUiAvailable = false;
#else
    int i = 0;

    UnloadSprite(feController);
    for (i = 0; i < 4; ++i) {
        UnloadSprite(feArrows[i]);
    }
#endif

    UnloadButtonArray(pcbtns.data(), NUM_PC_BTNS);
    UnloadButtonArray(x360btns.data(), NUM_CONTROLLER_BTNS);
    UnloadButtonArray(ps3btns.data(), NUM_CONTROLLER_BTNS);
    pcbtnsAvailable = false;
    x360btnsAvailable = false;
    ps3btnsAvailable = false;
}

RwTexture* ImgLoader::LoadFile(const char* filePath) {
    RwTexture* texture = nullptr;

    if (!filePath || !filePath[0]) {
        return nullptr;
    }

    DirectImageRasterizer::EnsureLoaded();
    texture = DirectImageRasterizer::LoadPNGToRwTexture(filePath, 0, 0, true, 0);
    if (texture) {
        RwTextureSetAddressing(texture, rwTEXTUREADDRESSCLAMP);
    }
    return texture;
}
