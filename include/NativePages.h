#pragma once
#include "BuildConfig.h"

#if defined(GTASA)
#include "plugin.h"
#include "CMenuManager.h"
#include <cstdint>

struct ModLoaderConfigFallback {
    bool loaded = false;
    bool enableLog = false;
    bool immediateFlush = false;
    bool autoRefresh = false;
    uint64_t maxLogSize = 5242880;
    char maxLogSizeText[32] = {};
};

#pragma pack(push, 1)
struct SkyNativeMenuControllerBlock {
    uint32_t version;
    HANDLE heap;
    uint32_t dataSize;
    void* data;
};

struct SkyNativeSharedMenuBlock {
    uint8_t beforeMenu[108]; // ModLoader SharedData fields before menuExtender
    CMenuScreen* pages;
    int16_t usedPages;
    int16_t usedActions;
    int16_t usedTypes;
    int16_t reserved;
    int32_t reserved2[2];
};
#pragma pack(pop)

static_assert(sizeof(void*) == 4, "SA 1.0 US Win32 only");
static_assert(sizeof(CMenuScreen) == 0xE2, "Native menu layout must match ModLoader");
static_assert(sizeof(SkyNativeMenuControllerBlock) == 16, "Controller block layout mismatch");
static_assert(sizeof(SkyNativeSharedMenuBlock) == 128, "ModLoader shared data layout mismatch");

class NativePages {
public:
    static inline int32_t deleteTestPageId = -1;
    static inline int32_t deleteChoicePageId = -1;
    static inline int32_t cameraSuccessPageId = -1;
    static inline int32_t photoRemovedPageId = -1;

    static inline int deleteScope = 0; // 0 one photo, 1 all photographs
    static inline bool deleteYesPressed = false;
    static inline int deleteNoRow = -1;
    static inline int deleteYesRow = -1;

    static inline ModLoaderConfigFallback modLoaderConfigFallback = {};

    static bool TryRegisterDeleteTestPage();
    static bool TryRegisterCameraSuccessPage();
    static bool IsCameraSuccessPage(const CMenuManager* menu);
    static bool TryRegisterPhotoRemovedPage();
    static bool IsPhotoRemovedPage(const CMenuManager* menu);
    static bool DeleteTestEnabled();
    static const char* DeletePageText(const char* key);
    static bool IsDeletePage(const CMenuManager* menu);
    static void ClampDeleteSelection(CMenuManager* menu);

    static void LoadModLoaderConfigFallback();
    static const char* GetModLoaderConfigFallbackValue(CMenuManager* menu, int32_t entryIndex);
};
#endif
