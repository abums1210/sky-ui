#pragma once
#include "BuildConfig.h"

#if SKYUI_IS_LCS || defined(GTAVC)
#include "plugin.h"
#include "CMenuManager.h"
#include <string>
#include <vector>

class Skins {
public:
    static inline std::vector<CPlayerSkinData> playerSkins = {};
    static inline float playerRotation = -25.0f;
    static inline float playerRotationLerp = -25.0f;
    static inline bool playerSkinAnim = false;
    static inline int32_t currPlayerSkinPage = 0;
    static inline int32_t currPlayerSkin = 0;
    static inline float playerZoom = 1.0f;
    static inline float playerZoomLerp = 1.0f;

#if SKYUI_IS_LCS
    static void SetLCSFontStyle(bool white = false);
#endif
    static std::string RemoveEx(std::string str);
    static void ClearSkins();
    static void PushSkin(uint32_t id, const char* name, const char* displayName, const char* date);
    static void ScanPlayerSkins();
    static void ApplySkin(CMenuManager* _this, CPlayerSkinData* skin);
    static int32_t GetLastSkinOnCurrentPage();
    static int32_t GetLastPage();
    static RpAtomic* GetAnimHierarchyCallback(RpAtomic* atomic, void* data);
    static RpHAnimHierarchy* GetAnimHierarchyFromSkinClump(RpClump* clump);
    static RpClump* GetClump(const char* img, const char* dir, const char* dff);
    static RpAtomic* IsSkinnedCb(RpAtomic* atomic, void* data);
    static bool IsClumpSkinned(RpClump* clump);
    static void RenderClump(RpClump* clump);
    static void DrawPlayerSetupScreen(CMenuManager* _this);
    static void RenderFrontendPlayer(CMenuManager* _this, float rot);
};
#endif
