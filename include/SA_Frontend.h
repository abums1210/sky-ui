#pragma once
#include "BuildConfig.h"

#if defined(GTASA)
#include "plugin.h"
#include "CMenuManager.h"
#include "CSprite2d.h"
#include <vector>

struct SaCursorDraw {
    CSprite2d* sprite;
    CRect rect;
    CRGBA color;
};

class SA_Frontend {
public:
    static inline bool installed = false;
    static inline std::vector<SaCursorDraw> cursorDraws = {};
    static inline bool deferCursor = false;

    static void __fastcall QueueCursor(CSprite2d* sprite, void*, const CRect& rect, const CRGBA& color);
    static void InstallCursor();
    static void DrawModLoaderChrome(CMenuManager* menu);
    static void __fastcall DrawFrontend(CMenuManager* menu, void*);
    static void __cdecl NativePrintHook(float x, float y, const char* str);
    static void InstallNativePrintHook();
    static void Install();
};
#endif
