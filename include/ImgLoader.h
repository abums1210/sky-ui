#pragma once

#include "BuildConfig.h"
#include "CSprite2d.h"
#include <RenderWare.h>
#include <array>

class ImgLoader {
public:
    enum ePcButtonSprite {
        PCBTN_ENTER,
        PCBTN_MOUSE_LEFT,
        PCBTN_ESCAPE,
        PCBTN_F1,
        PCBTN_DELETE,
        PCBTN_MOUSE_WHEEL,
        PCBTN_L,
        PCBTN_MOUSE_RIGHT,
        PCBTN_LEFT,
        PCBTN_RIGHT,
        PCBTN_UP,
        PCBTN_DOWN,
        PCBTN_SPACE,
        PCBTN_F5,
        PCBTN_PAGEUP,
        PCBTN_PAGEDOWN,
        NUM_PC_BTNS
    };

    enum eControllerButtonSprite {
        CTRBTN_A,
        CTRBTN_B,
        CTRBTN_X,
        CTRBTN_Y,
        CTRBTN_L1,
        CTRBTN_L2,
        CTRBTN_L3,
        CTRBTN_R1,
        CTRBTN_R2,
        CTRBTN_R3,
        CTRBTN_DLR,
        CTRBTN_DUD,
        CTRBTN_UP,
        CTRBTN_DOWN,
        CTRBTN_LEFT,
        CTRBTN_RIGHT,
        NUM_CONTROLLER_BTNS
    };

#ifdef GTASA
    static CSprite2d controllerPs2;
    static CSprite2d skipHigh;
    static CSprite2d skipIcon;
    static CSprite2d x360Back;
    static CSprite2d ps3Select;
    static CSprite2d ps3Controller;
    static CSprite2d x360Controller;
    static bool frontendSkyUiAvailable;
#else
    static CSprite2d feController;
    static CSprite2d feArrows[4];
#endif

    static std::array<CSprite2d, NUM_PC_BTNS> pcbtns;
    static std::array<CSprite2d, NUM_CONTROLLER_BTNS> x360btns;
    static std::array<CSprite2d, NUM_CONTROLLER_BTNS> ps3btns;
    static bool pcbtnsAvailable;
    static bool x360btnsAvailable;
    static bool ps3btnsAvailable;

    static void LoadAll();
    static void UnloadAll();
    static RwTexture* LoadFile(const char* filePath);
};
