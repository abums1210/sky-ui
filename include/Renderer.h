#pragma once
#include "BuildConfig.h"
#include "plugin.h"
#include "CMenuManager.h"
#include "CText.h"
#include "GXTConfig.h"
#include "Utility.h"
#include <cstdint>

#ifndef GTASA
enum eControllerLabelSlot {
    CTRL_SLOT_SHL_L,
    CTRL_SLOT_SHL_R,
    CTRL_SLOT_L_TOP_CAR,
    CTRL_SLOT_L_TOP_FOOT,
    CTRL_SLOT_L_MID_RS,
    CTRL_SLOT_L_MID,
    CTRL_SLOT_L_LOW,
    CTRL_SLOT_CENTER,
    CTRL_SLOT_HORN,
    CTRL_SLOT_CAM,
    CTRL_SLOT_CAM_CENTER,
    CTRL_SLOT_PAUSE,
    CTRL_SLOT_R_TOP,
    CTRL_SLOT_JUMP,
    CTRL_SLOT_BRAKE,
    CTRL_SLOT_R_Y1,
    CTRL_SLOT_R_Y2,
    CTRL_SLOT_R_Y3,
    CTRL_SLOT_R_Y4,
    CTRL_SLOT_R_Y5,
    CTRL_SLOT_R_Y6,
};

struct ControllerScreenLabel {
    eControllerLabelSlot slot;
    const char* key;
};
#endif

class Renderer {
public:
#if defined(GTASA)
    static constexpr float SKY_TAB_TRACKING = 0.0f;
#endif

    static void DrawHeader(CMenuManager* _this);
    static float CalculateAlpha(float y, float startY, float endY);
#if defined(GTA3)
    static void DrawStats(CMenuManager* _this);
#endif
#if defined(GTAVC)
    static void DrawTrapezoid();
#endif
    static void DrawControllerScreen(CMenuManager* _this);
    static void DrawBack(CMenuManager* _this);
    static bool IsTabAvailable(CMenuManager* _this, int32_t tab);

#if defined(GTASA)
    static const plugin::char_t* GetSkyTabGlyph(unsigned char c);
    static float GetSkyTabTrackedWidth(const plugin::char_t* str, float letterSpacing = 0.0f);
    static float SkyTabWidthFor(int32_t i, const plugin::char_t* str);
    static void PrintSkyTabTracked(float x, float y, const plugin::char_t* str, float letterSpacing = 0.0f);
    static float GetSkyTabHoverProgress(int32_t tab, bool hovered);
    static void DrawSATabVisual(int32_t tab, float x, float y, float strWidth, const plugin::char_t* str, bool selectedTab, bool mouseHover);
#endif

    static float GetTotalTabsWidth(CMenuManager* _this, int32_t start);
    static void DrawOneTab(CMenuManager* _this, int32_t i, float x, float y, const plugin::char_t* str);
    static void DrawFront(CMenuManager* _this);
#ifdef GTAVC
    static void UpdateItemPoly(CMenuManager* _this, float x, float y, float halfw, float halfh);
#endif
    static void PrintPlain(float x, float y, const std::string& text);
    static void PrintSettingsColumn(float x, float y, const std::string& text, float width);
    static void DrawRadioIcon(CMenuManager* _this, int8_t id, float x, float y, float scale);
    static void DrawSlider(CMenuManager* _this, float x, float y, float progress, int type = 0);
};
