#pragma once
#include "BuildConfig.h"

#if defined(GTASA)
#include "plugin.h"
#include "CMenuManager.h"
#include "CPad.h"
#include <cstdint>

struct SkyMapPatchSite {
    uintptr_t addr;
    uint8_t len;
    uint8_t stock[10];
};

struct SkyMapDumpRange {
    uint32_t start;
    uint32_t size;
};

struct SkyWatchArgs {
    HANDLE thread;
    uintptr_t a0, a1, a2;
};

struct SkyMapDragInputMask {
    CPad* pad = nullptr;
    bool active = false;
    bool savedNew = false;
    bool savedOld = false;
    explicit SkyMapDragInputMask(CMenuManager* menu);
    ~SkyMapDragInputMask();
};

struct SkyNativeWheelMask {
    CPad* pad = nullptr;
    bool active = false;
    bool nu = false, nd = false, ou = false, od = false;
    explicit SkyNativeWheelMask(CMenuManager* menu);
    ~SkyNativeWheelMask();
};

class Map {
public:
    static inline bool  skyMapDragEnabled = true;
    static inline float skyMapDragScale   = 1.0f;
    static inline bool  skyMapDragMoved   = false;

    static inline bool  skyMapZoomEnabled      = true;
    static inline bool  skyMapGridSnap         = true;
    static inline float skyMapGridThickness    = 0.0f;
    static inline bool  skyMapGridFollowCursor = true;
    static inline float skyMapZoomMax          = 1100.0f;
    static inline float skyMapZoomMin          = 140.0f;
    static inline float skyMapZoomScale        = 0.0025f;
    static inline bool  skyMapZoomOwnInput     = true;
    static inline float skyMapZoomStep         = 20.0f;
    static inline bool  skyZoomOwned           = false;
    static inline float skyZoomValue           = 0.0f;
    static inline bool  skyMapZoomToCursor     = true;
    static inline CVector2D skyZoomK         = { 0.0f, 0.0f };
    static inline int   skyZoomRejectFrames    = 0;
    static inline bool  skyMapLockPosition     = true;
    static inline bool  skyMapZoomSmooth       = true;
    static inline float skyMapZoomSmoothSpeed  = 14.0f;
    static inline float skyMapZoomPadSpeed     = 6.0f;
    static inline float skyPadZoomIn           = 0.0f;
    static inline float skyPadZoomOut          = 0.0f;
    static inline bool  skyZoomPadAnchor       = false;
    static inline CVector2D skyPadScrollPend = { 0.0f, 0.0f };
    static inline float skyMapPadScrollGlide   = 10.0f;
    static inline int   skyMapLastDevice       = 0;
    static inline bool  skyMapEdgeStop         = true;
    static inline float skyMapEdgeMargin       = 0.0f;
    static inline int   skyScrollSignX         = 0;
    static inline int   skyScrollSignY         = 0;
    static inline float skyMapPadScrollSpeed   = 2.0f;
    static inline float skyMapPadScrollRefZoom = 700.0f;
    static inline float skyZoomTarget          = 0.0f;
    static inline CVector2D skyZoomAnchor    = { 0.0f, 0.0f };
    static inline bool  skyZoomAnchorSet       = false;
    static inline bool  skyZoomPrevValid       = false;
    static inline CVector2D skyZoomPrevBase  = { 0.0f, 0.0f };

#ifdef _DEBUG
    static inline bool  skyMapZoomDebug        = false;
    static inline int   skyZoomDbgLines        = 0;
    static inline int   skyZoomDbgTail         = 0;
    static inline int   skyZoomDbgFrame        = 0;
#endif

    static inline bool  skyProbeActive         = false;
    static inline bool  skyProbeResultValid    = false;
    static inline int   skyProbeDir            = 0;
    static inline float skyProbeZoomUsed       = 0.0f;
    static inline float skyProbeSavedZoom      = 0.0f;
    static inline CVector2D skyProbeSavedBase = { 0.0f, 0.0f };
    static inline CVector2D skyProbeAnchor    = { 0.0f, 0.0f };

    static inline bool  skyClampPrevValid      = false;
    static inline float skyClampPrevZoom       = 0.0f;
    static inline CVector2D skyClampPrevBase  = { 0.0f, 0.0f };

#ifdef _DEBUG
    static inline bool   skyMapZoomWatch       = false;
    static inline bool   skyMapZoomWatchReads  = false;
    static inline bool   skyMapZoomDumpCode    = false;
    static inline HANDLE skyWatchLogFile       = INVALID_HANDLE_VALUE;
    static inline volatile LONG skyWatchLines  = 0;
    static inline SkyWatchArgs skyWatchArgs    = {};
#endif
    static inline int    skyMapZoomUnhookWsf   = 2;

    static constexpr float SKY_PROBE_CX = 426.667f;
    static constexpr float SKY_PROBE_CY = 224.0f;

    static void SyncFromSettings();
#ifdef _DEBUG
    static void ZoomLog(const char* fmt, ...);
    static LONG CALLBACK ZoomWatchHandler(PEXCEPTION_POINTERS ep);
    static DWORD WINAPI ZoomWatchThread(LPVOID);
    static void InstallZoomWatch();
    static void DumpCode();
#endif
    static bool DragActive(CMenuManager* menu);
    static void UpdateDrag(CMenuManager* menu);
    static void InstallZoomRange();
    static bool NavInputActive();
    static void UpdateZoom(CMenuManager* menu);
    static void PadZoomBeforeProcess(CMenuManager* menu);
    static bool PadInUse();
    static void ApplyWsfHooks(bool wantUnhook);
    static void ProbeBeforeProcess(CMenuManager* menu);
    static void ProbeAfterProcess(CMenuManager* menu);
    static void ClampNativeZoom(CMenuManager* menu);
    static void UnhookWsfClamp();
    static void RecordBase(CMenuManager* menu);
};
#endif
