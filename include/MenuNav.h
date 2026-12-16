#pragma once
#include "BuildConfig.h"
#include "plugin.h"
#include "CMenuManager.h"
#include <cstdint>

class MenuNav {
public:
    static void UpdateMouse(CMenuManager* _this);
    static uint8_t GetTargetPage();
    static uint8_t CheckHover(CMenuManager* _this, float x1, float x2, float y1, float y2);
    static inline uint8_t CheckHover(CMenuManager* _this, CRect rect) {
        return CheckHover(_this, rect.left, rect.right, rect.top, rect.bottom);
    }
    static void SwitchMenuPage(CMenuManager* _this, int32_t page, bool refresh);
#if defined(GTAVC)
    static void UpdateBackPoly(CMenuManager* _this);
#endif
    static void SwitchTab(CMenuManager* _this, uint8_t tab);
    static void EnterTab(CMenuManager* _this, int32_t i = -1, bool playSound = true);
    static void EscTab(CMenuManager* _this, bool playSound = true);
#if defined(GTASA)
    static bool TryStartResume(CMenuManager* _this);
#endif
    static void UpdateTab(CMenuManager* _this);
    static uint8_t GetCheckHoverForStandardInput(CMenuManager* _this);
    static void UpdateStandard(CMenuManager* _this);
};
