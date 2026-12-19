#pragma once
#include "BuildConfig.h"
#include "plugin.h"
#include "CMenuManager.h"
#include "GXTConfig.h"
#include <cstdint>

class MenuScreens {
public:
    static void Configure();
    static void AddEntry(uint32_t screen, uint32_t entry, uint32_t action, const char* entryName, uint32_t targetScreen, uint32_t orientation);
    static uint8_t ProcessOptions(CMenuManager* _this, int8_t arrows, bool* back, bool enter);
    static const plugin::char_t* ProcessOptionStrings(CMenuManager* _this, int32_t i);

#ifdef GTAVC
    static void SwitchCurrentScreenHack(CMenuManager* _this, uint32_t curr, uint32_t dest);
    static void RestoreAllScreenHacks(CMenuManager* _this, bool switchPage);
    static bool IsCurrentScreenCustom(CMenuManager* _this);
#endif
};
