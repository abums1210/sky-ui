#pragma once
#include "BuildConfig.h"
#include "plugin.h"
#include "CMenuManager.h"
#include "CText.h"
#include "GXTConfig.h"
#include "Utility.h"
#include <cstdint>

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
};
