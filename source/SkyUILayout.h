#pragma once
#ifdef GTASA
#include <Windows.h>
#include <algorithm>
#include <cstdio>
// SkyUI helper/tab layout. Fixed values (formerly loaded from SkyUI_Layout.ini).
namespace SkyUILayout {
    enum Page { ModLoader=0, SavePhoto, GalleryFull1, GalleryFull2, Delete1, Delete2, MainMenuTabs, Count };
    struct Helper { float centerX=0.f, spread=0.f, offsetY=0.f, scale=1.f, lineGap=0.f, textScaleX=1.f, textScaleY=1.f; };
    struct Column {
        float x=0.f, y=0.f, textScaleX=1.f, textScaleY=1.f, lineGap=0.f;
    };
    struct Layout {
        Helper pages[Count] = {};
        // Main menu L1 MOD CONFIG is separate from ModLoader page helpers.
        Helper mainModConfig = {};
        Column bigMapColumns[3] = {};
        Column fullView2Columns[3] = {};
        float tabX=0.f, tabY=0.f, tabScale=1.f, tabGap=0.f;
        float tabRowGap=0.f, tabLetterSpacing=0.f;
        float modTabX=0.f, modTabY=0.f, modTabGap=0.f, modTabRowGap=0.f, modTabLetterSpacing=0.f;
        float nativeTabTextX=1.f, nativeTabTextY=1.f, modLoaderTabTextX=1.f, modLoaderTabTextY=1.f;
        float frameX=0.f, frameY=0.f, frameScale=1.f, imageScale=1.f;
        // Global additive Gothic header controls; 0/1 are neutral.
        float headerX=0.f, headerY=0.f, headerScaleX=1.f, headerScaleY=1.f;
        float headerLetterSpacing=0.f, headerWordSpacing=1.f;
        // GTA SA's map area name uses a normalized native Y coordinate.
        // Stored in 1080p virtual pixels (negative moves up).
        float mapAreaOffsetY=20.f;
    };
    inline Layout MakeLayout() {
        Layout c;
        c.pages[SavePhoto].spread = 50.0f;
        c.pages[MainMenuTabs].lineGap = 3.898f;
        c.mainModConfig.centerX = 65.385f;
        c.mainModConfig.offsetY = 0.748f;
        for (int j = 0; j < 3; ++j) {
            c.bigMapColumns[j].y = -17.0f;
            c.bigMapColumns[j].lineGap = 2.5f;
            c.fullView2Columns[j].y = 10.037f;
            c.fullView2Columns[j].lineGap = 2.95f;
        }
        c.fullView2Columns[0].x = -67.844f;
        c.fullView2Columns[1].x = -12.082f;
        c.fullView2Columns[2].x = 65.985f;
        c.frameX = -2.23f;
        c.frameY = -28.996f;
        c.frameScale = 1.644f;
        c.mapAreaOffsetY = 20.0f;
        return c;
    }
    inline Layout& Config() { static Layout cfg = MakeLayout(); return cfg; }
    inline Helper* Pages() { return Config().pages; }
    inline float TabX() { return Config().tabX; }
    inline float TabY() { return Config().tabY; }
    inline float TabScale() { return Config().tabScale; }
    inline float TabGap() { return Config().tabGap; }
    inline float TabRowGap() { return Config().tabRowGap; }
    inline float TabLetterSpacing() { return Config().tabLetterSpacing; }
    inline float ModTabX() { return Config().modTabX; }
    inline float ModTabY() { return Config().modTabY; }
    inline float ModTabGap() { return Config().modTabGap; }
    inline float ModTabRowGap() { return Config().modTabRowGap; }
    inline float ModTabLetterSpacing() { return Config().modTabLetterSpacing; }
    inline float NativeTabTextX() { return Config().nativeTabTextX; }
    inline float NativeTabTextY() { return Config().nativeTabTextY; }
    inline float ModLoaderTabTextX() { return Config().modLoaderTabTextX; }
    inline float ModLoaderTabTextY() { return Config().modLoaderTabTextY; }
    inline float FrameX() { return Config().frameX; }
    inline float FrameY() { return Config().frameY; }
    inline float FrameScale() { return Config().frameScale; }
    inline float ImageScale() { return Config().imageScale; }
    inline int IdentifyPage(bool modLoader, bool savePhoto, bool gallery, bool full1, bool full2, bool confirm, bool nativeDelete) {
        if (modLoader) return ModLoader;
        if (savePhoto) return SavePhoto;
        if (nativeDelete) return Delete1;
        if (gallery && confirm) return Delete2;
        if (gallery && full2) return GalleryFull2;
        if (gallery && full1) return GalleryFull1;
        return ModLoader;
    }
}
#endif
