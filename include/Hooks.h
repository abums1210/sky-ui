#pragma once

#include "BuildConfig.h"
#include <cstdint>
#include <initializer_list>
#include "plugin.h"
#include "CMenuManager.h"
#include "CText.h"
#include "CSprite2d.h"

class Hooks {
public:
#ifdef GTA3
    static inline plugin::ThiscallEvent<plugin::AddressList<0x48E721, plugin::H_CALL, 0x48C8A4, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onProcess;
    static inline plugin::ThiscallEvent<plugin::AddressList<0x47AB12, plugin::H_CALL, 0x47AB07, plugin::H_CALL, 0x47AAFE, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onDrawStandardMenu;
    static inline plugin::CdeclEvent<plugin::AddressList<0x582E3C, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickNone, void(int32_t, int32_t)> onProcessGameState7;
    static inline plugin::ThiscallEvent<plugin::AddressList<0x485183, plugin::H_CALL, 0x5816A5, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onLoadAllMenuTextures;
    static inline plugin::ThiscallEvent<plugin::AddressList<0x47A1F3, plugin::H_CALL, 0x485682, plugin::H_CALL, 0x48ABA0, plugin::H_CALL, 0x48C71D, plugin::H_CALL,
        0x58163D, plugin::H_CALL, 0x582F62, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onUnloadMenuTextures;
#elif defined(GTAVC)
    static inline plugin::ThiscallEvent<plugin::AddressList<0x4A3299, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onDrawRedefinePage;
    static inline plugin::ThiscallEvent<plugin::AddressList<0x4A4433, plugin::H_CALL, 0x4A5C88, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onProcess;
    static inline plugin::ThiscallEvent<plugin::AddressList<0x4A325E, plugin::H_CALL, 0x4A32AD, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*, int)> onDrawStandardMenu;
    static inline plugin::ThiscallEvent<plugin::AddressList<0x49902A, plugin::H_CALL, 0x4990A1, plugin::H_CALL, 0x601875, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onLoadAllMenuTextures;
    static inline plugin::ThiscallEvent<plugin::AddressList<0x498FF5, plugin::H_CALL, 0x4A3E0E, plugin::H_CALL, 0x4A4821, plugin::H_CALL, 0x60050C, plugin::H_CALL,
        0x601781, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onUnloadMenuTextures;
#elif defined(GTASA)
    static inline plugin::ThiscallEvent<plugin::AddressList<0x53BF44, plugin::H_CALL, 0x53E7A5, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onProcess;
    static inline plugin::ThiscallEvent<plugin::AddressList<0x57BA58, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*, uint8_t)> onDrawStandardMenu;
    static inline plugin::ThiscallEvent<plugin::AddressList<0x576ED3, plugin::H_CALL, 0x576FA3, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onLoadAllMenuTextures;
    static inline plugin::ThiscallEvent<plugin::AddressList<0x53C5EE, plugin::H_CALL, 0x576D0E, plugin::H_CALL, 0x579465, plugin::H_CALL, 0x748DE0, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onUnloadMenuTextures;
#endif

    static bool InstallPreservingHook(uintptr_t address, std::initializer_list<uint8_t> expected, safetyhook::MidHookFn callback);
#if defined(GTA3)
    static void MenuHooksIII();
#elif defined(GTAVC)
    static void MenuHooksVC();
#elif defined(GTASA)
    static void MenuHooksSA();
#endif
    static void Install();

    static void OnInitRw();
    static void OnShutdownRw();
    static void OnGameProcess();
    static void OnProcessBefore(CMenuManager* _this);
    static void OnProcessAfter(CMenuManager* _this);
    static void OnDrawStandardMenuBefore(CMenuManager* _this);
    static void OnDrawStandardMenuAfter(CMenuManager* _this);

#if defined(GTA3)
    static void __cdecl DrawActionHook(float, float, wchar_t* str);
    static void __cdecl DrawBriefsHook(float, float y, wchar_t* str);
    static void __cdecl DrawLeftStringHook(float, float y, wchar_t* str);
    static void __cdecl DrawRightStringHook(float, float y, wchar_t* str);
    static void __cdecl DrawCrimRaHook(float, float, wchar_t* str);
    static void __cdecl DrawRateHook(float, float, wchar_t* str);
    static void __cdecl DrawRate2Hook(float, float, wchar_t* str);
    static void __cdecl DrawStatLeftHook(float, float y, wchar_t* str);
    static void __cdecl DrawStatRightHook(float, float y, wchar_t* str);
    static void __cdecl RedefineControlsRectHook(CRect const&, CRGBA const& col);
    static void __fastcall ProcessButtonPressesHook(CMenuManager* _this, uint32_t);
    static void ProcessMenuStringMidHook(plugin::patch::RegPack& regs);
#elif defined(GTAVC)
    static void __cdecl DrawHeaderHook(float, float, wchar_t* str);
    static void __cdecl DrawHeaderShadowHook(float, float, wchar_t* str);
    static void __cdecl DrawActionHook(float, float, wchar_t* str);
    static void __cdecl DrawLeftStringHook(float x, float y, wchar_t* str);
    static void __cdecl DrawRightStringHook(float, float y, wchar_t* str);
    static void __cdecl DrawStatLeftStringHook(float, float y, wchar_t* str);
    static void __cdecl DrawStatRightStringHook(float, float y, wchar_t* str);
    static void __cdecl DrawBriefsHook(float, float y, wchar_t* str);
    static void __fastcall UserInputHook(CMenuManager* _this, uint32_t);
    static void ProcessMenuStringMidHook(plugin::patch::RegPack& regs);
#elif defined(GTASA)
    static void __cdecl SavePhotoHook(RwCamera* camera, const char* name);
    static void __cdecl MapFrameGateHook(const CRect* rect, uint32_t packedColor);
    static void __cdecl MapGridDrawHook(const CRect* rect, uint32_t packedColor);
    static bool __cdecl LegendKeyHook();
    static void PadUpdateHook();
    static const plugin::char_t* __fastcall MenuEntryTextGetHook(CText* text, void*, const char* key);
    static void __fastcall UserInputHook(CMenuManager* _this, uint32_t);
    static void __cdecl CaptureControlsActionLabelHook(float x, float y, const char* text);
    static void __cdecl DrawControlsSelectedRowHook(CRect const& rect, CRGBA const& col);
    static void __fastcall DrawTripSkipSpriteHook(CSprite2d* sprite, uint32_t, CRect const& rect, CRGBA const& col);
    static void ProcessMenuStringMidHook(plugin::patch::RegPack& regs);
    static void ProcessMenuValueMidHook(plugin::patch::RegPack& regs);
#endif

#if SKYUI_HAS_SKIP_INTRO
    static void SkipIntroHook(plugin::patch::RegPack& regs);
#endif

#if SKYUI_IS_LCS
    static void __cdecl DrawLoadingScreenHook(const char* str1, const char* str2, const char* splash);
    static void __fastcall FadeHook(CSprite2d*, void*, CRect const& rect, CRGBA const& c1, CRGBA const& c2, CRGBA const& c3, CRGBA const& c4);
    static void __cdecl ChangeBackgroundHook();
#endif
};
