#pragma once

// ============================================================================
// Target Game Validation
// ============================================================================
#if (defined(GTA3) + defined(GTAVC) + defined(GTASA)) != 1
    #error "Exactly one of GTA3, GTAVC, or GTASA must be defined."
#endif

// ============================================================================
// Feature & Variant Flags (0 / 1)
// ============================================================================
#if defined(GTA3)
    #define SKYUI_GTA3_MAP 1
    #define SKYUI_HAS_SKIP_INTRO 1
    #if defined(SKYUI_LCS)
        #define SKYUI_IS_LCS 1
    #else
        #define SKYUI_IS_LCS 0
    #endif
    #if defined(SKYUI_LEGACY_FRAME_LIMITER)
        #define SKYUI_HAS_FRAME_LIMITER 1
    #else
        #define SKYUI_HAS_FRAME_LIMITER 0
    #endif
#else
    #define SKYUI_GTA3_MAP 0
    #define SKYUI_HAS_SKIP_INTRO 0
    #define SKYUI_IS_LCS 0
    #define SKYUI_HAS_FRAME_LIMITER 0
#endif

// ============================================================================
// GInput API Target Mapping
// ============================================================================
#if defined(GTA3)
    #define GINPUT_COMPILE_III_VERSION
#elif defined(GTAVC)
    #define GINPUT_COMPILE_VC_VERSION
#elif defined(GTASA)
    #define GINPUT_COMPILE_SA_VERSION
#endif

// ============================================================================
// Compiler & ABI Macros
// ============================================================================
#if defined(__MINGW32__)
    #define SKY_FASTCALL_LAMBDA __attribute__((fastcall))
    #define SKYUI_EXPORT_CLASS
#else
    #define SKY_FASTCALL_LAMBDA
    #define SKYUI_EXPORT_CLASS __declspec(dllexport)
#endif
