// SKYUI_GALLERY_ANY_FILENAME_V4_FIXED
#ifdef GTA3
#define GTA3_MENU_MAP
#ifdef SKYUI_LCS
#define LC01
#endif
#ifdef SKYUI_LEGACY_FRAME_LIMITER
#define FRAME_LIMITER
#endif
#define GAMEPAD_SKIP_INTRO
#endif
#include <cstdlib>

#include "plugin.h"
#include "CKeyGen.h"
#include "CMenuManager.h"
#include "CPad.h"
#include "CFont.h"
#include "CText.h"
#include "CStats.h"
#include "CCamera.h"
#include "CGame.h"
#include "CTxdStore.h"
#include "CWorld.h"
#include "CModelInfo.h"
#include "CAnimManager.h"
#include "CDirectory.h"
#include "CFileMgr.h"
#include "CGeneral.h"
#include "Colors.h"
#include "LoadingScreen.h"


#include "PrivateText.h"
#include "Timer.h"
#include "extensions\ScriptCommands.h"

#ifdef GTA3
#include "cDMAudio.h"
#include "CPlayerSkin.h"
#include "CScene.h"
#include "dxsdk/d3d8.h"
#include "CCivilianPed.h"
#include "CPopulation.h"
#include "CCutsceneMgr.h"
#include "CClumpModelInfo.h"
#include "CPed.h"
#include "cSampleManager.h"

#include "eAnimations.h"
#include "CAnimBlendAssociation.h"
#include "RpAnimBlend.h"
#elif GTAVC
#include "cDMAudio.h"
#include "CPlayerSkin.h"
#include "CScene.h"
#include "dxsdk/d3d8.h"
#elif GTASA
#include "CAudioEngine.h"
#include "d3d9.h"
#include "CHud.h"
#include "CRadar.h"
#include "CMessages.h"
#endif

#include "Utility.h"
#include "PrivateSprites.h"
#include "EmbeddedSprites.h"

#include "ModuleList.hpp"

#include <shlobj.h>
#pragma comment(lib, "shell32.lib")

#include "GInputNative.h"
#include "SkyUISettings.h"
#include "MenuNavigation.h"
#include "CallbackRegistry.h"
#include "GalleryFiles.h"
#include "FrontendTextCalls.h"
#include <filesystem>
#ifdef GTASA
#include <cstdio>
#endif

//#include "SkyUIAPI.h"

#pragma warning(disable : 4251 4081)
#if defined(__MINGW32__)
#define SKY_FASTCALL_LAMBDA __attribute__((fastcall))
#else
#define SKY_FASTCALL_LAMBDA
#endif

#if defined(__MINGW32__)
#define SKYUI_EXPORT_CLASS
#else
#define SKYUI_EXPORT_CLASS __declspec(dllexport)
#endif
class SKYUI_EXPORT_CLASS SkyUI {
public:
#ifdef GTA3
    static inline plugin::ThiscallEvent <plugin::AddressList<0x48E721, plugin::H_CALL, 0x48C8A4, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onProcess;
    static inline plugin::ThiscallEvent <plugin::AddressList<0x47AB12, plugin::H_CALL, 0x47AB07, plugin::H_CALL, 0x47AAFE, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onDrawStandardMenu;
    static inline plugin::CdeclEvent <plugin::AddressList<0x582E3C, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickNone, void(int32_t, int32_t)> onProcessGameState7;
    static inline plugin::ThiscallEvent <plugin::AddressList<0x485183, plugin::H_CALL, 0x5816A5, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onLoadAllMenuTextures;
    static inline plugin::ThiscallEvent <plugin::AddressList<0x47A1F3, plugin::H_CALL, 0x485682, plugin::H_CALL, 0x48ABA0, plugin::H_CALL, 0x48C71D, plugin::H_CALL,
        0x58163D, plugin::H_CALL, 0x582F62, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onUnloadMenuTextures;

#elif GTAVC
    static inline plugin::ThiscallEvent <plugin::AddressList<0x4A3299, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onDrawRedefinePage;
    static inline plugin::ThiscallEvent <plugin::AddressList<0x4A4433, plugin::H_CALL, 0x4A5C88, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onProcess;
    static inline plugin::ThiscallEvent <plugin::AddressList<0x4A325E, plugin::H_CALL, 0x4A32AD, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*, int)> onDrawStandardMenu;
    static inline plugin::ThiscallEvent <plugin::AddressList<0x49902A, plugin::H_CALL, 0x4990A1, plugin::H_CALL, 0x601875, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onLoadAllMenuTextures;
    static inline plugin::ThiscallEvent <plugin::AddressList<0x498FF5, plugin::H_CALL, 0x4A3E0E, plugin::H_CALL, 0x4A4821, plugin::H_CALL, 0x60050C, plugin::H_CALL,
        0x601781, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onUnloadMenuTextures;

#elif GTASA
    static inline plugin::ThiscallEvent <plugin::AddressList<0x53BF44, plugin::H_CALL, 0x53E7A5, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onProcess;
    static inline plugin::ThiscallEvent <plugin::AddressList<0x57BA58, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*, uint8_t)> onDrawStandardMenu;
    static inline plugin::ThiscallEvent <plugin::AddressList<0x576ED3, plugin::H_CALL, 0x576FA3, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onLoadAllMenuTextures;
    static inline plugin::ThiscallEvent <plugin::AddressList<0x53C5EE, plugin::H_CALL, 0x576D0E, plugin::H_CALL, 0x579465, plugin::H_CALL, 0x748DE0, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickN<CMenuManager*, 0>, void(CMenuManager*)> onUnloadMenuTextures;
#endif

    static inline plugin::Timer timer = {};

    // SKYUI_INI_HOT_RELOAD_V3
    // Poll while the frontend processes, but update only draw-time layout.
    static inline void PollIniHotReload() {
        static DWORD nextCheck = 0;
        static FILETIME lastWrite = {};
        static DWORD lastSize = 0;
        static bool initialized = false;

        const DWORD now = GetTickCount();
        if (static_cast<LONG>(now - nextCheck) < 0)
            return;

        nextCheck = now + 500;

        if (skyMenuOptions.path.empty())
            return;

        WIN32_FILE_ATTRIBUTE_DATA info = {};
        if (!GetFileAttributesExA(
                skyMenuOptions.path.c_str(),
                GetFileExInfoStandard, &info))
            return;

        if (!initialized) {
            lastWrite = info.ftLastWriteTime;
            lastSize = info.nFileSizeLow;
            initialized = true;
            return;
        }

        if (CompareFileTime(&lastWrite, &info.ftLastWriteTime) == 0 &&
            lastSize == info.nFileSizeLow)
            return;

        SkyMenuOptions updated = skyMenuOptions;
        updated.ReloadLayoutOnly();
        skyMenuOptions.ApplyLayoutFrom(updated);
        // SKYUI_CONTROLS_HELPER_HOT_RELOAD_V2
        // Reload only controls-page helper placement/state on INI modification.
        // Do not call Load(): it also reloads startup-only gameplay settings.
        const char* controlsIni = skyMenuOptions.path.c_str();
        skyMenuOptions.controlsHelperEnabled =
            GetPrivateProfileIntA("CONTROLS_HELPER", "enabled", 1, controlsIni) != 0;
        auto reloadControlsFloat = [controlsIni](const char* key, float fallback) -> float {
            char value[64] = {};
            GetPrivateProfileStringA("CONTROLS_HELPER", key, "", value,
                                     sizeof(value), controlsIni);
            if (!value[0]) return fallback;
            char* end = nullptr;
            const float parsed = std::strtof(value, &end);
            return (end == value) ? fallback : parsed;
        };
        skyMenuOptions.controlsHelperLeftOffsetX = reloadControlsFloat("left_offset_x", 0.0f);
        skyMenuOptions.controlsHelperLeftOffsetY = reloadControlsFloat("left_offset_y", 0.0f);
        skyMenuOptions.controlsHelperRightOffsetX = reloadControlsFloat("right_offset_x", 0.0f);
        skyMenuOptions.controlsHelperRightOffsetY = reloadControlsFloat("right_offset_y", 0.0f);
        skyMenuOptions.controlsHelperRowSpacing = std::clamp(
            reloadControlsFloat("row_spacing", 17.0f), 5.0f, 60.0f);

        ReloadGalleryDeleteCursorSettings();

        ReloadGalleryTopRowSettings();
        ReloadGalleryPositionSettings();
        ReloadGalleryDeleteCursorSettings();
        lastWrite = info.ftLastWriteTime;
        lastSize = info.nFileSizeLow;
    }




#define CONSOLE_MENU_SCALE_X (0.5f)
#define CONSOLE_MENU_SCALE_Y (1.0f)
#if defined(GTA3) && defined(LC01)
#define MENU_OFFSET_Y (12.0f)
#else
#define MENU_OFFSET_Y (0.0f)
#endif

    enum {
        INPUT_TAB,
        INPUT_STANDARD,
    };

    enum {
        STATE_NONE = -1,
        STATE_OPENING,
        STATE_CLOSING,
        STATE_IDLE,
    };

#ifdef GTA3
#ifdef GTA3_MENU_MAP
    enum {
        MENUPAGE_MAP = MENUPAGE_NO_MEMORY_CARD,
    };
#endif
#endif

    enum {
        MENUPAGE_CONTROLLER_PS2 = MENUPAGE_JOYPAD_SETTINGS,
    };

#ifdef GTASA
    enum {
        MENUPAGE_GALLERY = MENUPAGE_MAIN_MENU,
        MENUPAGE_MODLOADER = 44,
    };

#endif

#define TABS_SPACING (20.0f)

    enum {
#if defined GTA3 && !defined(LC01)
#ifdef GTA3_MENU_MAP
        TAB_MAP,
#endif
        TAB_STA,
        TAB_SAV,
        TAB_BRI,
        TAB_CON,
        TAB_AUD,
        TAB_DIS,
        TAB_LAN,
#elif defined(GTAVC) || (defined(GTA3) && defined(LC01))
        TAB_MAP,
        TAB_BRI,
        TAB_SAV,
        TAB_STA,
        TAB_CON,
        TAB_AUD,
        TAB_DIS,
        TAB_PS,
#elif defined(GTASA)
        TAB_SAV,
        TAB_BRI,
        TAB_MAP,
        TAB_STA,
        TAB_CON,
        TAB_AUD,
        TAB_GAL,
        TAB_DIS,
        TAB_GRA,
#endif
        NUM_TABS
    };

    enum {
#ifdef GTA3
        FE_SOUND_ESC = 149,
        FE_SOUND_ENTER = 150,
        FE_SOUND_SWITCH = 151,
        FE_SOUND_BACK = 153,
#elif GTAVC
        FE_SOUND_ESC = 169,
        FE_SOUND_ENTER = 196,
        FE_SOUND_SWITCH = 195,
        FE_SOUND_BACK = 197,
#elif GTASA
        FE_SOUND_ESC = 2,
        FE_SOUND_ENTER = 1,
        FE_SOUND_SWITCH = 3,
        FE_SOUND_BACK = 2,
#endif
    };

    enum {
#ifdef GTASA
        FIRST_MENUACTION = 102,
#else
        FIRST_MENUACTION = 127,
#endif
        MENUACTION_CONTROLLER_CONFIG = FIRST_MENUACTION,
        MENUACTION_CONTROLLER_DISPLAY,
        MENUACTION_CONTROLLER_VIBRATION,
        MENUACTION_SWITCH_DISPLAY_ADVANCED,
        MENUACTION_CHANGELANG,
#ifdef GTASA
        MENUACTION_SKYUI_ASPECT,
#endif
    };

    static inline bool initialised = false;
    static inline uint8_t currentInput = INPUT_TAB;
    static inline uint8_t currentTab = TAB_SAV;
    static inline uint32_t menuAlpha = 0;
    static inline float menuOffsetX = 0.0f;
    static inline int8_t menuState = STATE_NONE;
    static inline uint32_t previousTimeInMilliseconds = 0;
    static inline int32_t timeToWaitBeforeStateChange = 0;
    static inline std::array<std::string, 10> helpTexts = {};
    static inline bool menuActive = false;
    static inline bool saveMenuActive = false;
#ifdef GTASA
    // SKYUI_SAVE_V9_ACTIVE_CONTEXT
    // On SA save-picker frames the native m_bSaveMenuActive can be false
    // while the frontend and SkyUI save context are still active.
    // Do not gate hitboxes, click capture, or Back on that native flag.
    static inline bool IsSkySavePicker(const CMenuManager* menu) {
        return menu && saveMenuActive && menu->m_bMenuActive &&
            menu->m_nCurrentMenuPage == MENUPAGE_CHOOSE_SAVE_SLOT;
    }
    // SKYUI_SAVE_TAB_INPUT_V4_STATE
    // Cache the real text hitboxes while they are drawn, then consume
    // tab clicks before GTA processes the native save-slot selection.
    static inline std::array<CRect, NUM_TABS> saveTabHitboxes = {};
    static inline std::array<bool, NUM_TABS> saveTabHitboxesValid = {};
    static inline int32_t saveTabPendingNavigation = -1;
    // SKYUI_SAVE_TAB_INPUT_V5_EARLY_GUARD
    // -1: no captured mouse press; -2: footer/background press;
    // nonnegative: a pressed tab which owns the click until release.
    static inline int32_t saveTabCapturedMouse = -1;
    static inline bool saveTabInputBlockedFrame = false;
    static inline bool saveTabDebugPageSeen = false;
    // SKYUI_SAVE_POINTER_OWNER_V6
    // Native Save Game must not hit-test a pointer owned by the SkyUI footer.
    // Save the real frontend cursor across CMenuManager::Process and restore
    // it in onProcess.after, before our custom tabs are rendered.
    static inline bool saveTabNativePointerMasked = false;
    static inline float saveTabMouseX = 0.0f;
    static inline float saveTabMouseY = 0.0f;
    static inline float saveTabOldMouseX = 0.0f;
    static inline float saveTabOldMouseY = 0.0f;
    static inline float saveTabTempMouseX = 0.0f;
    static inline float saveTabTempMouseY = 0.0f;
    static inline bool saveTabShowMouse = false;
    static inline short saveTabNewLmb = 0;
    static inline short saveTabOldLmb = 0;

    static inline void TraceSaveTabInput(const char* stage, int32_t tab,
                                         const CMenuManager* menu) {
        // Temporary diagnostic for the native Save Game input path.
        // Written only on page entry, capture, release and navigation.
        // SKYUI_SAVE_V8_ROBUST_TRACE: file path independent of INI location.
        // The output is always under the current Windows user's Temp folder.
        char tempDir[MAX_PATH] = {};
        const DWORD tempLen = GetTempPathA(MAX_PATH, tempDir);
        if (tempLen == 0 || tempLen >= MAX_PATH) return;
        std::string logPath = std::string(tempDir) + "SkyUI_SaveInputTraceV8.log";
        FILE* f = nullptr;
        if (fopen_s(&f, logPath.c_str(), "a") != 0 || !f)
            return;
        if (!menu) {
            std::fprintf(f, "tick=%lu event=%s tab=%d ini=%s (ASI constructor)\n",
                static_cast<unsigned long>(GetTickCount()), stage, tab,
                skyMenuOptions.path.c_str());
            std::fclose(f);
            return;
        }
        std::fprintf(f,
            "tick=%lu event=%s tab=%d page=%d skySave=%d nativeSave=%d "
            "mouse=(%.1f,%.1f) selected=%d hover=%d frontend=%d shut=%d start=%d\n",
            static_cast<unsigned long>(GetTickCount()), stage, tab,
            static_cast<int>(menu->m_nCurrentMenuPage),
            saveMenuActive ? 1 : 0, menu->m_bSaveMenuActive ? 1 : 0,
            static_cast<double>(menu->m_nMousePosX),
            static_cast<double>(menu->m_nMousePosY),
            static_cast<int>(menu->m_nCurrentMenuEntry),
            static_cast<int>(menu->m_nHoverOption),
            menu->m_bMenuActive ? 1 : 0,
            menu->m_bShutDownFrontEndRequested ? 1 : 0,
            menu->m_bStartUpFrontEndRequested ? 1 : 0);
        std::fclose(f);
    }
#endif
    static inline bool justEnteredTab = false;
    static inline uint32_t currentEntryOnLoopHackyHacky = 0;
#ifdef GTAVC
    static inline CMenuPoly selectedItemPoly = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    static inline CMenuPoly tempItemPoly = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    static inline bool updateItemPoly = true;

    static inline CMenuPoly currBackgroundPoly = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    static inline CMenuPoly tempBackgroundPoly = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    static inline bool updateBackPoly = true;
#endif

    static inline int32_t previousMenuEntry = -1;
    static inline int32_t previousMenuPage = -1;
    static inline int32_t previousLanguage = -1;

#if defined(GTA3) && defined(GTA3_MENU_MAP)
    static inline bool menuMap = false;
#endif



    static inline SkyUISettings menuSettings{skyMenuOptions};
    static inline int settingsOwnerPage = -1;
    static inline SkyMenuNavigation settingsNavigation;
    static inline bool SettingsActive() { return menuSettings.active; }
    static inline bool KnownMenu(const CMenuManager* menu) {
        return menu && int(menu->m_nCurrentMenuPage) >= 0 && int(menu->m_nCurrentMenuPage) < NUM_MENU_PAGES &&
            int(menu->m_nCurrentMenuEntry) >= 0 && int(menu->m_nCurrentMenuEntry) < NUM_ENTRIES;
    }

#ifdef GTASA
#define PAD_IV_CONTROLS_MODE (1)
#else
#define PAD_IV_CONTROLS_MODE (4)
#endif

#if (defined(GTA3) && defined(LC01)) || defined(GTAVC)
    // Defer game-code constructors until after supported-version initialization.
    static CSprite2d& SkinSelSprite() { static CSprite2d sprite; return sprite; }

    static inline bool playerSkinInitialised = false;
    static inline float previousFOV = 42.0f;
#endif

    static inline bool modLoader = false;
#ifdef GTASA
    // SKYUI_NATIVE_DELETE_PAGE_V593: navigation-only test using ModLoader's
    // existing shared page table. We NEVER create or re-patch the GTA table.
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

    static inline int32_t skyNativeDeleteTestPageId = -1;
    // SKYUI_NATIVE_DELETE_V598: preceding native scope-choice page.
    static inline int32_t skyNativeDeleteChoicePageId = -1;
    // SKYUI_CAMERA_NATIVE_SUCCESS_V202
    static inline int32_t skyNativeCameraSuccessPageId = -1;
    // SKYUI_GALLERY_REMOVED_SUCCESS_V205
    static inline int32_t skyNativePhotoRemovedPageId = -1;

    // Opens only an EXISTING shared memory object; no new mapping/heap/table.
    // The table is game/ModLoader-owned and persists after UnmapViewOfFile.
    static inline bool TryRegisterNativeDeleteTestPage() {
        if (skyNativeDeleteTestPageId >= 0)
            return true;
        if (!modLoader)
            return false;

        HANDLE handle = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, "GTA_PLUGIN_SDK");
        if (!handle)
            return false;

        void* view = MapViewOfFile(handle, FILE_MAP_ALL_ACCESS, 0, 0, 0);
        if (!view) {
            CloseHandle(handle);
            return false;
        }

        bool success = false;
        const auto* controller = reinterpret_cast<const SkyNativeMenuControllerBlock*>(view);
        if (controller->version == 1 &&
            controller->data != nullptr &&
            controller->dataSize >= sizeof(SkyNativeSharedMenuBlock)) {

            auto* shared = reinterpret_cast<SkyNativeSharedMenuBlock*>(controller->data);
            const auto* liveTable = *reinterpret_cast<CMenuScreen**>(0x576B38);

            // ModLoader's registry must already own the patched live table.
            if (shared->pages && shared->pages == liveTable &&
                shared->usedPages >= 47 && shared->usedPages < 126) {

                // SKYUI_NATIVE_QUIT_CLONE_V594: borrow the full, native Quit Game
                // page layout; never overwrite the original game page.
                // Navigation-only milestone: keep original native text temporarily.
                const int32_t newId = shared->usedPages;
                auto* page = &shared->pages[newId];
                *page = shared->pages[MENUPAGE_EXIT];
                page->m_nPreviousPage = MENUPAGE_GALLERY;
                page->m_nParentEntry = 0;

                // IMPORTANT: Replace all copied actions before exposing the page.
                // No copied Quit Game action is permitted to run in our page.
                int noCount = 0, yesCount = 0;
                int noRow = -1, yesRow = -1;
                for (int i = 0; i < NUM_ENTRIES; ++i) {
                    auto& entry = page->m_aEntries[i];
                    const bool isNo = strcmp(entry.m_EntryName, "FEM_NO") == 0;
                    const bool isYes = strcmp(entry.m_EntryName, "FEM_YES") == 0;
                    // SKYUI_NATIVE_DELETE_V597: hide ONLY the cloned question
                    // entry; render it as a non-interactive subtitle below.
                    if (strcmp(entry.m_EntryName, "FEQ_SRE") == 0) {
                        // SKYUI_NATIVE_DELETE_V5910_FINAL
                        // Keep the native non-selectable question entry.
                        entry.m_nAction = 1;
                        continue;
                    }
                    if (isNo) { ++noCount; noRow = i; }
                    if (isYes) { ++yesCount; yesRow = i; }
                    entry.m_nAction = 0;
                    entry.m_nTargetMenu = MENUPAGE_GALLERY;
                    if (isNo || isYes) {
                        entry.m_nAction = 5; // native screen switch; NO deletion
                        entry.m_nSaveSlot = 11;
                    }
                }
                // Fail closed if the game uses unexpected quit-page entries.
                // Do not register an incomplete or incorrectly mapped page.
                if (noCount != 1 || yesCount != 1) {
                    memset(page, 0, sizeof(*page));
                    UnmapViewOfFile(view);
                    CloseHandle(handle);
                    return false;
                }

                // SKYUI_NATIVE_DELETE_V598: page 1 chooses deletion scope;
                // page 2 confirms it. Both are native ModLoader pages.
                const int32_t choiceId = newId + 1;
                auto* choice = &shared->pages[choiceId];
                *choice = *page;
                choice->m_nPreviousPage = MENUPAGE_GALLERY;
                choice->m_nParentEntry = 0;
                page->m_nPreviousPage = choiceId;
                for (int i = 0; i < NUM_ENTRIES; ++i) {
                    auto& e = choice->m_aEntries[i];
                    if (i == noRow) {
                        strcpy_s(e.m_EntryName, sizeof(e.m_EntryName), "SK_DONE");
                        e.m_nTargetMenu = newId;
                    } else if (i == yesRow) {
                        strcpy_s(e.m_EntryName, sizeof(e.m_EntryName), "SK_DALL");
                        e.m_nTargetMenu = newId;
                    }
                    // The confirmation NO goes back to options;
                    // YES goes back to Gallery and is processed safely after.
                    if (i == noRow) page->m_aEntries[i].m_nTargetMenu = choiceId;
                }
                shared->usedPages = static_cast<int16_t>(newId + 2);
                skyNativeDeleteNoRow = noRow;
                skyNativeDeleteYesRow = yesRow;
                skyNativeDeleteChoicePageId = choiceId;
                skyNativeDeleteTestPageId = newId;
                success = true;
            }
        }
        UnmapViewOfFile(view);
        CloseHandle(handle);
        return success;
    }

    // SKYUI_CAMERA_NATIVE_SUCCESS_V202: allocate a real ModLoader-owned native page.
    // Clone the already sanitized Delete-confirmation page, never Quit Game actions.
    static inline bool TryRegisterNativeCameraSuccessPage() {
        if (skyNativeCameraSuccessPageId >= 0) return true;
        if (!modLoader || !TryRegisterNativeDeleteTestPage()) return false;
        HANDLE handle = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, "GTA_PLUGIN_SDK");
        if (!handle) return false;
        void* view = MapViewOfFile(handle, FILE_MAP_ALL_ACCESS, 0, 0, 0);
        if (!view) { CloseHandle(handle); return false; }
        bool ok = false;
        const auto* ctrl = reinterpret_cast<const SkyNativeMenuControllerBlock*>(view);
        if (ctrl->version == 1 && ctrl->data && ctrl->dataSize >= sizeof(SkyNativeSharedMenuBlock)) {
            auto* shared = reinterpret_cast<SkyNativeSharedMenuBlock*>(ctrl->data);
            auto* live = *reinterpret_cast<CMenuScreen**>(0x576B38);
            if (shared->pages && shared->pages == live && shared->usedPages >= 49 &&
                shared->usedPages < 126 && skyNativeDeleteTestPageId >= 0) {
                const int id = shared->usedPages;
                auto* dest = &shared->pages[id];
                *dest = shared->pages[skyNativeDeleteTestPageId];
                dest->m_nPreviousPage = MENUPAGE_GALLERY;
                dest->m_nParentEntry = 0;
                int okCount = 0;
                for (int i = 0; i < NUM_ENTRIES; ++i) {
                    auto& e = dest->m_aEntries[i];
                    if (strcmp(e.m_EntryName, "FEM_YES") == 0) {
                        strcpy_s(e.m_EntryName, sizeof(e.m_EntryName), "SK_COK");
                        e.m_nAction = 5; // inert native switch to this same page; SkyUI handles OK.
                        e.m_nTargetMenu = id;
                        ++okCount;
                    } else if (strcmp(e.m_EntryName, "FEQ_SRE") == 0) {
                        e.m_nAction = 1; // informational native question row
                    } else {
                        e.m_EntryName[0] = '\0';
                        e.m_nAction = 0;
                    }
                }
                if (okCount == 1) {
                    shared->usedPages = static_cast<int16_t>(id + 1);
                    skyNativeCameraSuccessPageId = id;
                    ok = true;
                } else {
                    memset(dest, 0, sizeof(*dest));
                }
            }
        }
        UnmapViewOfFile(view);
        CloseHandle(handle);
        return ok;
    }
    static inline bool IsNativeCameraSuccessPage(const CMenuManager* menu) {
        return menu && skyNativeCameraSuccessPageId >= 0 &&
            menu->m_nCurrentMenuPage == skyNativeCameraSuccessPageId;
    }

    // SKYUI_GALLERY_REMOVED_SUCCESS_V205: clone the WORKING camera success page.
    static inline bool TryRegisterNativePhotoRemovedPage() {
        if (skyNativePhotoRemovedPageId >= 0) return true;
        if (!modLoader || !TryRegisterNativeCameraSuccessPage()) return false;
        HANDLE handle = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, "GTA_PLUGIN_SDK");
        if (!handle) return false;
        void* view = MapViewOfFile(handle, FILE_MAP_ALL_ACCESS, 0, 0, 0);
        if (!view) { CloseHandle(handle); return false; }
        bool ok = false;
        const auto* ctrl = reinterpret_cast<const SkyNativeMenuControllerBlock*>(view);
        if (ctrl->version == 1 && ctrl->data && ctrl->dataSize >= sizeof(SkyNativeSharedMenuBlock)) {
            auto* shared = reinterpret_cast<SkyNativeSharedMenuBlock*>(ctrl->data);
            auto* live = *reinterpret_cast<CMenuScreen**>(0x576B38);
            if (shared->pages && shared->pages == live && shared->usedPages >= 50 &&
                shared->usedPages < 126 && skyNativeCameraSuccessPageId >= 0) {
                const int id = shared->usedPages;
                auto* dest = &shared->pages[id];
                *dest = shared->pages[skyNativeCameraSuccessPageId];
                dest->m_nPreviousPage = MENUPAGE_GALLERY;
                dest->m_nParentEntry = 0;
                int count = 0;
                for (int i = 0; i < NUM_ENTRIES; ++i) {
                    auto& e = dest->m_aEntries[i];
                    if (strcmp(e.m_EntryName, "SK_COK") == 0) {
                        strcpy_s(e.m_EntryName, sizeof(e.m_EntryName), "SK_ROK");
                        e.m_nAction = 5;
                        e.m_nTargetMenu = id;
                        ++count;
                    }
                }
                if (count == 1) {
                    shared->usedPages = static_cast<int16_t>(id + 1);
                    skyNativePhotoRemovedPageId = id;
                    ok = true;
                } else memset(dest, 0, sizeof(*dest));
            }
        }
        UnmapViewOfFile(view);
        CloseHandle(handle);
        return ok;
    }
    static inline bool IsNativePhotoRemovedPage(const CMenuManager* menu) {
        return menu && skyNativePhotoRemovedPageId >= 0 &&
            menu->m_nCurrentMenuPage == skyNativePhotoRemovedPageId;
    }

    static inline bool NativeDeleteTestEnabled() {
        return !skyMenuOptions.path.empty() &&
            GetPrivateProfileIntA("GALLERY_DELETE", "native_page_test", 0,
                                  skyMenuOptions.path.c_str()) == 1;
    }


#endif

#ifdef GTASA
    // Tracks ModLoader sessions opened from GAME through SkyUI F1.
    static inline bool modLoaderReturnPending = false;
    static inline int32_t modLoaderPendingTab = -1;

    struct ModLoaderConfigFallback {
        bool loaded = false;
        bool enableLog = false;
        bool immediateFlush = false;
        bool autoRefresh = false;
        uint64_t maxLogSize = 5242880;
        char maxLogSizeText[32] = {};
    };

    static inline ModLoaderConfigFallback modLoaderConfigFallback;

    static inline void LoadModLoaderConfigFallback() {
        const char* path =
            GAME_PATH((char*)"modloader\\.data\\config.ini");

        modLoaderConfigFallback.enableLog =
            GetPrivateProfileIntA(
                "Config",
                "EnableLog",
                0,
                path
            ) != 0;

        modLoaderConfigFallback.immediateFlush =
            GetPrivateProfileIntA(
                "Config",
                "ImmediateFlushLog",
                0,
                path
            ) != 0;

        modLoaderConfigFallback.autoRefresh =
            GetPrivateProfileIntA(
                "Config",
                "AutoRefresh",
                1,
                path
            ) != 0;

        char maxLogSize[32] = {};

        GetPrivateProfileStringA(
            "Config",
            "MaxLogSize",
            "5242880",
            maxLogSize,
            sizeof(maxLogSize),
            path
        );

        modLoaderConfigFallback.maxLogSize =
            _strtoui64(maxLogSize, nullptr, 10);

        snprintf(
            modLoaderConfigFallback.maxLogSizeText,
            sizeof(modLoaderConfigFallback.maxLogSizeText),
            "%lluMB",
            static_cast<unsigned long long>(
                modLoaderConfigFallback.maxLogSize / 1048576ULL
            )
        );

        modLoaderConfigFallback.loaded = true;
    }

    static inline const char* GetModLoaderConfigFallbackValue(
        CMenuManager* menu,
        int32_t entryIndex
    ) {
        if (!modLoader ||
            menu->m_nCurrentMenuPage != MENUPAGE_MODLOADER)
            return nullptr;

        auto* modLoaderScreens =
            *reinterpret_cast<CMenuScreen**>(0x576B38);

        if (!modLoaderScreens ||
            entryIndex < 0 ||
            entryIndex >= NUM_ENTRIES)
            return nullptr;

        if (!modLoaderConfigFallback.loaded)
            LoadModLoaderConfigFallback();

        const char* name =
            modLoaderScreens[MENUPAGE_MODLOADER]
                .m_aEntries[entryIndex]
                .m_EntryName;

        if (!strcmp(name, "ML_F0EL") || !strcmp(name, "SK_MLEL"))
            return modLoaderConfigFallback.enableLog
                ? textLoader.Get("FEM_ON")
                : textLoader.Get("FEM_OFF");

        if (!strcmp(name, "ML_F0LF") || !strcmp(name, "SK_MLLF"))
            return modLoaderConfigFallback.immediateFlush
                ? textLoader.Get("FEM_ON")
                : textLoader.Get("FEM_OFF");

        if (!strcmp(name, "ML_F0LS") || !strcmp(name, "SK_MLLS"))
            return modLoaderConfigFallback.maxLogSizeText;

        if (!strcmp(name, "ML_F0RA") || !strcmp(name, "SK_MLRA"))
            return modLoaderConfigFallback.autoRefresh
                ? textLoader.Get("FEM_ON")
                : textLoader.Get("FEM_OFF");

        return nullptr;
    }

// DrawSaModLoaderChrome calculates these rectangles.
// userInput consumes clicks from them before ModLoader sees the mouse click.
static inline CRect modLoaderTabHitboxes[5];
static inline bool modLoaderTabHitboxesValid = false;
#endif

    static inline bool ShowControllerPrompts() {
        return skyMenuOptions.ControllerPrompts(HasPadInHands());
    }

    static inline bool ShowControllerNavigationPrompts() {
        // Navigation artwork only:
        //   0 = Automatic  -> follow physical controller state
        //   1 = PC         -> force PC navigation artwork
        //   2 = Controller -> force controller navigation artwork
        switch (skyMenuOptions.promptMode) {
        case 1:
            return false;
        case 2:
            return true;
        case 0:
           return HasPadInHands();
        }
    }

    static inline bool HasNativePadActivity() {
#ifdef GTASA
        CPad* pad = CPad::GetPad(0);

        if (!pad)
            return false;

        const auto& state = pad->NewState;

        // Standalone SkyUI controller detection.
        // GTA SA already exposes controller input through CPad.
        return false;
            
#else
        
#endif
    }
    // GInput is optional, but controller mode is available only when
    // the external GInput plugin exposes its runtime interface.
    // SkyUI does not own GInput settings or INI state.
    static inline IGInputPad* skyGInputPad = nullptr;
    static inline bool skyGInputChecked = false;

    static inline bool SkyControllerSystemAvailable() {
        if (!skyGInputChecked) {
            skyGInputChecked = true;

            IGInputPad* pad = nullptr;
            const bool loaded = GInput_Load(&pad);


            if (loaded && pad) {
                skyGInputPad = pad;

            }
        }

        return skyGInputPad != nullptr;
    }

    static inline bool HasPadInHands() {
        const bool apiReady = SkyControllerSystemAvailable();

        const bool connected =
            apiReady && SkyGInputIsConnected(skyGInputPad);

        const bool lastInputWasPad =
            connected && SkyGInputHasPad(skyGInputPad);

        const bool result =
            connected && lastInputWasPad;


        return result;
    }

#ifdef GTASA
    struct tGalleryPhoto {
        std::filesystem::path path;
        RwTexture* texture;
        bool attempted;
    };

    static inline bool scanGalleryPhotos = true;
    static inline int32_t numGalleryPhotos = 0;
    static inline std::vector<tGalleryPhoto> galleryPhotos;
    static inline int32_t currentGalleryPhoto = 0;

// SKYUI_GALLERY_V3
// false = 3x2 thumbnail browser
// true  = full-size selected photograph
static inline bool galleryFullView = false;
// SKYUI_GALLERY_FULLVIEW2_V206: standalone interactive photo-view state.
static inline bool galleryFullView2 = false;
// SKYUI_GALLERY_POSITION_CONFIG_V210
// Default offsets are zero: retain the proven V2.0.9 layout.
static inline float savePhotoQuestionX = 0.0f;
static inline float savePhotoQuestionY = 0.0f;
static inline float savePhotoYesX = 0.0f;
static inline float savePhotoYesY = 0.0f;
static inline float savePhotoNoX = 0.0f;
static inline float savePhotoNoY = 0.0f;
static inline float fullView2LeftX = 0.0f;
static inline float fullView2LeftY = 0.0f;
static inline float fullView2CenterX = 0.0f;
static inline float fullView2CenterY = 0.0f;
static inline float fullView2RightX = 0.0f;
static inline float fullView2RightY = 0.0f;
static inline float fullView2RowSpacing = 0.0f;

static inline void ReloadGalleryPositionSettings() {
    if (skyMenuOptions.path.empty()) return;
    const char* ini = skyMenuOptions.path.c_str();
    auto read = [ini](const char* section, const char* key, float fallback) -> float {
        char buf[64] = {};
        GetPrivateProfileStringA(section, key, "", buf, sizeof(buf), ini);
        if (!buf[0]) return fallback;
        char* end = nullptr;
        const float parsed = std::strtof(buf, &end);
        if (end == buf || *end != '\0' || !(parsed >= -500.0f && parsed <= 500.0f))
            return fallback;
        return parsed;
    };
    savePhotoQuestionX = read("SAVE_PHOTO_LAYOUT", "question_offset_x", 0.0f);
    savePhotoQuestionY = read("SAVE_PHOTO_LAYOUT", "question_offset_y", 0.0f);
    savePhotoYesX = read("SAVE_PHOTO_LAYOUT", "yes_offset_x", 0.0f);
    savePhotoYesY = read("SAVE_PHOTO_LAYOUT", "yes_offset_y", 0.0f);
    savePhotoNoX = read("SAVE_PHOTO_LAYOUT", "no_offset_x", 0.0f);
    savePhotoNoY = read("SAVE_PHOTO_LAYOUT", "no_offset_y", 0.0f);
    fullView2LeftX = read("GALLERY_FULLVIEW2_LAYOUT", "left_offset_x", 0.0f);
    fullView2LeftY = read("GALLERY_FULLVIEW2_LAYOUT", "left_offset_y", 0.0f);
    fullView2CenterX = read("GALLERY_FULLVIEW2_LAYOUT", "center_offset_x", 0.0f);
    fullView2CenterY = read("GALLERY_FULLVIEW2_LAYOUT", "center_offset_y", 0.0f);
    fullView2RightX = read("GALLERY_FULLVIEW2_LAYOUT", "right_offset_x", 0.0f);
    fullView2RightY = read("GALLERY_FULLVIEW2_LAYOUT", "right_offset_y", 0.0f);
    fullView2RowSpacing = read("GALLERY_FULLVIEW2_LAYOUT", "row_spacing_adjust", 0.0f);
}


// SKYUI_CAMERA_PREVIEW_CAPTURE_V13
// A completed camera save queues a preview request.
// Never open the GTA frontend inside the photo-save callback.
static inline bool cameraPreviewPending = false;
// SKYUI_CAMERA_PREVIEW_PAGE_V14
static inline bool cameraPreviewActive = false;
// SKYUI_CAMERA_SAVE_SUCCESS_V20
static inline bool cameraPreviewSaveSuccessActive = false;

// SKYUI_CAMERA_PREVIEW_AUTO_V15
static inline bool cameraPreviewStartupRequested = false;
static inline bool cameraPreviewOpenedFrontend = false;
static inline std::filesystem::path cameraPreviewPendingPath;

// SKYUI_CAMERA_SAVE_CONFIRM_V19
static inline std::filesystem::path cameraSaveConfirmPath;

// SKYUI_CAMERA_CAPTURE_TRACE_V16
static inline void CameraPreviewTrace(const char* stage) {
    char tempDir[MAX_PATH] = {};
    const DWORD length = GetTempPathA(MAX_PATH, tempDir);
    if (!length || length >= MAX_PATH) return;

    const std::string logPath =
        std::string(tempDir) + "SkyUI_CameraCapture_V16.log";

    FILE* f = nullptr;
    if (fopen_s(&f, logPath.c_str(), "a") != 0 || !f)
        return;

    std::fprintf(f,
        "tick=%lu stage=%s pending=%d active=%d requested=%d menu=%d path=%s\n",
        static_cast<unsigned long>(GetTickCount()),
        stage ? stage : "unknown",
        cameraPreviewPending ? 1 : 0,
        cameraPreviewActive ? 1 : 0,
        cameraPreviewStartupRequested ? 1 : 0,
        FrontEndMenuManager.m_bMenuActive ? 1 : 0,
        cameraPreviewPendingPath.string().c_str());

    std::fclose(f);
}
    // SKYUI_GALLERY_DELETE_CONFIRM_V1: modal remains on the Gallery page.
    static inline bool galleryDeleteConfirmActive = false;
    static inline bool galleryDeleteChoiceYes = false;
    static inline bool galleryConsumeNativeInputFrame = false;
    static inline std::filesystem::path galleryDeleteTargetPath;
    static inline int32_t galleryDeleteTimer = 0;
#endif

    static inline SkyPrivateText textLoader = {};
#ifdef GTASA
    // SKYUI_NATIVE_DELETE_V598: all strings are page scoped, including native rows.
    // Both pages use GTA's native text/font system, not a custom modal.
    static inline int skyNativeDeleteScope = 0; // 0 one photo, 1 all photographs
    static inline const plugin::char_t* NativeDeletePageText(const char* key) {
        if (!key) return nullptr;
        if (skyNativePhotoRemovedPageId >= 0 &&
            FrontEndMenuManager.m_nCurrentMenuPage == skyNativePhotoRemovedPageId) {
            if (strcmp(key, "FEP_QUI") == 0) return "Gallery";
            if (strcmp(key, "FEQ_SRE") == 0)
                return "Photo removed successfully. Select OK to continue.";
            if (strcmp(key, "SK_ROK") == 0) return "OK";
            return nullptr;
        }
        if (skyNativeCameraSuccessPageId >= 0 &&
            FrontEndMenuManager.m_nCurrentMenuPage == skyNativeCameraSuccessPageId) {
            if (strcmp(key, "FEP_QUI") == 0) return "Gallery";
            if (strcmp(key, "FEQ_SRE") == 0)
                return "Save Successful. Select OK to continue.";
            if (strcmp(key, "SK_COK") == 0) return "OK";
            return nullptr;
        }
        if (skyNativeDeleteTestPageId < 0) return nullptr;
        const int page = FrontEndMenuManager.m_nCurrentMenuPage;
        if (page != skyNativeDeleteTestPageId &&
            page != skyNativeDeleteChoicePageId) return nullptr;
        if (strcmp(key, "FEP_QUI") == 0) return "Delete Photo";
        if (strcmp(key, "SK_DONE") == 0) return "ONE PHOTO";
        if (strcmp(key, "SK_DALL") == 0) return "ALL PHOTOS";
        if (strcmp(key, "FEQ_SRE") == 0) {
            if (page == skyNativeDeleteChoicePageId)
                return "Do you wish to delete one photograph or all photographs from your Gallery?";
            return skyNativeDeleteScope == 1
                ? "Are you sure you wish to delete all photographs?"
                : "Are you sure you wish to delete this photograph?";
        }
        return nullptr;
    }
    // Capture only deliberate YES confirmation; BACK/NO can never delete.
    static inline bool skyNativeDeleteYesPressed = false;
    // SKYUI_NATIVE_DELETE_V596: the question is informational; NO and YES
    // are the only selectable native entries, for mouse, keyboard and pad.
    static inline int skyNativeDeleteNoRow = -1;
    static inline int skyNativeDeleteYesRow = -1;
    static inline bool IsNativeDeletePage(const CMenuManager* menu) {
        return menu && skyNativeDeleteTestPageId >= 0 &&
            (menu->m_nCurrentMenuPage == skyNativeDeleteTestPageId ||
             menu->m_nCurrentMenuPage == skyNativeDeleteChoicePageId);
    }
    static inline void ClampNativeDeleteSelection(CMenuManager* menu) {
        if (!IsNativeDeletePage(menu) || skyNativeDeleteNoRow < 0 ||
            skyNativeDeleteYesRow < 0) return;
        const int row = menu->m_nCurrentMenuEntry;
        if (row != skyNativeDeleteNoRow && row != skyNativeDeleteYesRow) {
            // Only NO and YES are interactive. Default to NO.
            menu->m_nCurrentMenuEntry = skyNativeDeleteNoRow;
            menu->m_nHoverOption = skyNativeDeleteNoRow;
        }
    }
#endif

    static inline SkyPrivateSprites frontendSprites = {};
#ifdef GTASA
    static inline SkyPrivateSprites hudSprites = {};

    enum ePcButtonSprite {
        PCBTN_ENTER,
        PCBTN_MOUSE_LEFT,
        PCBTN_ESCAPE,
        PCBTN_F1,
        PCBTN_DELETE,
        PCBTN_MOUSE_WHEEL,
        PCBTN_L,
        PCBTN_MOUSE_RIGHT,
        PCBTN_LEFT,
        PCBTN_RIGHT,
        PCBTN_UP,
        PCBTN_DOWN,
        PCBTN_SPACE,
        PCBTN_F5, // SKYUI_GALLERY_HELPER_V34
        PCBTN_PAGEUP,
        PCBTN_PAGEDOWN,
        NUM_PC_BTNS
    };

    static inline std::array<CSprite2d, NUM_PC_BTNS> pcbtnsSprites = {};
    static inline const char* pcbtnsSpritesNames[NUM_PC_BTNS] = {
        "padenter",
        "1",
        "27",
        "112",
        "46",
        "MWH",
        "L",
        "2",
        "37",
        "39",
        "38",
        "40",
        "32",
        "116", // F5
        "33",  // Page Up
        "34"   // Page Down
    };

    // SkyUI frontend helper texture from models\fronten_SkyUI.txd.
    static inline bool skyFrontendTxdAvailable = false;
    static inline int32_t skyFrontendTxdSlot = -1;
    static inline CSprite2d skyPs3SelectSprite = {};

    // SKYUI_GALLERY_MODAL_LAYOUT_V54 Ã¢â‚¬â€ live [GALLERY_DELETE] cursor settings.
    // Coordinates are relative to the active NO/YES line, in SkyUI's scaled units.
    static inline float galleryDeleteCursorOffsetX = 0.0f;
    static inline float galleryDeleteCursorOffsetY = 0.0f;
    static inline float galleryDeleteCursorWidth = 22.0f;
    static inline float galleryDeleteCursorHeight = 36.0f;

    static inline void ReloadGalleryDeleteCursorSettings() {
        if (skyMenuOptions.path.empty()) return;
        const char* ini = skyMenuOptions.path.c_str();
        auto read = [ini](const char* key, float fallback,
                          float minimum, float maximum) -> float {
            char value[64] = {};
            GetPrivateProfileStringA("GALLERY_DELETE", key, "", value,
                                     sizeof(value), ini);
            if (!value[0]) return fallback;
            char* end = nullptr;
            const float parsed = std::strtof(value, &end);
            if (end == value || *end != '\0' ||
                !(parsed >= minimum && parsed <= maximum))
                return fallback;
            return parsed;
        };
        galleryDeleteCursorOffsetX = read("cursor_offset_x", 0.0f, -200.0f, 200.0f);
        galleryDeleteCursorOffsetY = read("cursor_offset_y", 0.0f, -120.0f, 120.0f);
        galleryDeleteCursorWidth   = read("cursor_width", 22.0f, 8.0f, 80.0f);
        galleryDeleteCursorHeight  = read("cursor_height", 36.0f, 12.0f, 100.0f);
    }

    // SKYUI_GALLERY_V58_TOP_ROW_CONFIG
    // Independent status and save-helper offsets; shared text appearance.
    static inline float galleryTopStatusX = -200.0f;
    static inline float galleryTopStatusY = 0.0f;
    static inline float galleryTopSaveX = 0.0f;
    static inline float galleryTopSaveY = 0.0f;
    static inline float galleryTopTextScaleX = 0.30f;
    static inline float galleryTopTextScaleY = 0.70f;
    static inline int galleryTopTextR = 225;
    static inline int galleryTopTextG = 225;
    static inline int galleryTopTextB = 225;

    static inline void ReloadGalleryTopRowSettings() {
        if (skyMenuOptions.path.empty()) return;
        const char* ini = skyMenuOptions.path.c_str();
        auto readFloat = [ini](const char* key, float fallback,
                               float minVal, float maxVal) -> float {
            char value[64] = {};
            GetPrivateProfileStringA("GALLERY_TOP_ROW", key, "", value,
                                     sizeof(value), ini);
            if (!value[0]) return fallback;
            char* end = nullptr;
            const float n = std::strtof(value, &end);
            if (end == value || *end != '\0' || !(n >= minVal && n <= maxVal))
                return fallback;
            return n;
        };
        auto readRgb = [ini](const char* key) -> int {
            return std::clamp(
                static_cast<int>(GetPrivateProfileIntA(
                    "GALLERY_TOP_ROW", key, 225, ini)), 0, 255);
        };
        galleryTopStatusX = readFloat("status_offset_x", -200.0f, -1000.0f, 1000.0f);
        galleryTopStatusY = readFloat("status_offset_y", 0.0f, -500.0f, 500.0f);
        galleryTopSaveX = readFloat("save_offset_x", 0.0f, -1000.0f, 1000.0f);
        galleryTopSaveY = readFloat("save_offset_y", 0.0f, -500.0f, 500.0f);
        galleryTopTextScaleX = readFloat("text_scale_x", 0.30f, 0.05f, 2.0f);
        galleryTopTextScaleY = readFloat("text_scale_y", 0.70f, 0.05f, 2.0f);
        galleryTopTextR = readRgb("text_color_r");
        galleryTopTextG = readRgb("text_color_g");
        galleryTopTextB = readRgb("text_color_b");
    }

    static inline bool pcbtnsAvailable = false;
    static inline int32_t pcbtnsTxdSlot = -1;
    enum eControllerButtonSprite {
        CTRBTN_A,          // cross / A
        CTRBTN_B,          // circle / B
        CTRBTN_X,          // square / X
        CTRBTN_Y,          // triangle / Y

        CTRBTN_L1,
        CTRBTN_L2,
        CTRBTN_L3,

        CTRBTN_R1,
        CTRBTN_R2,
        CTRBTN_R3,

        CTRBTN_DLR,
        CTRBTN_DUD,

        CTRBTN_UP,
        CTRBTN_DOWN,
        CTRBTN_LEFT,
        CTRBTN_RIGHT,

        NUM_CONTROLLER_BTNS
    };

    static inline const char* controllerBtnSpriteNames[NUM_CONTROLLER_BTNS] = {
        "cross",
        "circle",
        "square",
        "triangle",

        "l1",
        "l2",
        "l3",

        "r1",
        "r2",
        "r3",

        "dlr",
        "dud",

        "up",
        "down",
        "left",
        "right"
    };

    static inline std::array<CSprite2d, NUM_CONTROLLER_BTNS> x360btnsSprites = {};
    static inline std::array<CSprite2d, NUM_CONTROLLER_BTNS> ps3btnsSprites = {};

    static inline bool x360btnsAvailable = false;
    static inline bool ps3btnsAvailable = false;

    static inline int32_t x360btnsTxdSlot = -1;
    static inline int32_t ps3btnsTxdSlot = -1;

    static inline bool controllerPlayStationButtons = false;

#endif

    struct tMenuTab {
        char str[8];
        float x, y;
        uint8_t targetPage;
    };


    static inline std::vector<tMenuTab> tabs = {
#if defined(GTA3) && !defined(LC01)
#ifdef GTA3_MENU_MAP
#define MAP_TAB_OFFSET_X + 66.0f
        { "FEH_MAP", 26.0f MAP_TAB_OFFSET_X, DEFAULT_SCREEN_HEIGHT - 40.0f, MENUPAGE_MAP },
#else
#define MAP_TAB_OFFSET_X + 0.0f
#endif
        { "FEH_STA", 92.0f  MAP_TAB_OFFSET_X, DEFAULT_SCREEN_HEIGHT - 40.0f, MENUPAGE_STATS },
        { "FEH_LOA", 158.0f MAP_TAB_OFFSET_X, DEFAULT_SCREEN_HEIGHT - 40.0f, MENUPAGE_NEW_GAME },
        { "FEH_BRI", 224.0f MAP_TAB_OFFSET_X, DEFAULT_SCREEN_HEIGHT - 40.0f, MENUPAGE_BRIEFS },
        { "FEH_CON", 290.0f MAP_TAB_OFFSET_X, DEFAULT_SCREEN_HEIGHT - 40.0f, MENUPAGE_CONTROLLER_PC },
        { "FEH_AUD", 356.0f MAP_TAB_OFFSET_X, DEFAULT_SCREEN_HEIGHT - 40.0f, MENUPAGE_SOUND_SETTINGS },
        { "FEH_DIS", 422.0f MAP_TAB_OFFSET_X, DEFAULT_SCREEN_HEIGHT - 40.0f, MENUPAGE_DISPLAY_SETTINGS },
        { "FEH_LAN", 488.0f MAP_TAB_OFFSET_X, DEFAULT_SCREEN_HEIGHT - 40.0f, MENUPAGE_LANGUAGE_SETTINGS },

#elif defined(GTAVC) || (defined(GTA3) && defined(LC01))
        { "FEH_MAP", 0.0f, 0.0f, MENUPAGE_MAP },
        { "FEH_BRI", 0.0f, 0.0f, MENUPAGE_BRIEFS },
        { "FEH_LOA", 0.0f, 0.0f, MENUPAGE_NEW_GAME },
        { "FEH_STA", 0.0f, 0.0f, MENUPAGE_STATS },
        { "FEH_CON", 0.0f, 0.0f, MENUPAGE_CONTROLLER_PC },
        { "FEH_AUD", 0.0f, 0.0f, MENUPAGE_SOUND_SETTINGS },
        { "FEH_DIS", 0.0f, 0.0f, MENUPAGE_DISPLAY_SETTINGS },
        { "FEH_PS",  0.0f, 0.0f, MENUPAGE_SKIN_SELECT },
#elif GTASA
        { "FEH_LOA", 0.0f, 0.0f, MENUPAGE_NEW_GAME },
        { "FEH_BRI", 0.0f, 0.0f, MENUPAGE_BRIEFS },
        { "FEH_MAP", 0.0f, 0.0f, MENUPAGE_MAP },
        { "FEH_STA", 0.0f, 0.0f, MENUPAGE_STATS },
        { "FEH_CON", 0.0f, 0.0f, MENUPAGE_CONTROLLER_PC },
        { "FEH_AUD", 0.0f, 0.0f, MENUPAGE_SOUND_SETTINGS },
        { "FEH_GAL", 0.0f, 0.0f, MENUPAGE_GALLERY },
        { "FEH_DIS", 0.0f, 0.0f, MENUPAGE_DISPLAY_SETTINGS },
        { "SK_GRA",  0.0f, 0.0f, MENUPAGE_DISPLAY_ADVANCED },
#endif
    };

    static inline bool GetWheelUp() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewMouseControllerState.wheelUp && !pad->OldMouseControllerState.wheelUp);
    }

    static inline bool GetWheelDown() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewMouseControllerState.wheelDown && !pad->OldMouseControllerState.wheelDown);
    }

    static inline bool GetLeft() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.DPadLeft && !pad->OldState.DPadLeft) || (pad->NewKeyState.left && !pad->OldKeyState.left);
    }

    static inline bool GetRight() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.DPadRight && !pad->OldState.DPadRight) || (pad->NewKeyState.right && !pad->OldKeyState.right);
    }

    static inline bool GetUp() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.DPadUp && !pad->OldState.DPadUp) || (pad->NewKeyState.up && !pad->OldKeyState.up);
    }

    static inline bool GetUpPressed() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.DPadUp) || (pad->NewKeyState.up);
    }

    static inline bool GetDown() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.DPadDown && !pad->OldState.DPadDown) || (pad->NewKeyState.down && !pad->OldKeyState.down);
    }

    static inline bool GetDownPressed() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.DPadDown) || (pad->NewKeyState.down);
    }

    static inline bool GetEnter() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.ButtonCross && !pad->OldState.ButtonCross) || (pad->NewKeyState.extenter && !pad->OldKeyState.extenter) || (pad->NewKeyState.enter && !pad->OldKeyState.enter);
    }

    // SKYUI_GALLERY_V211: START is reserved for global resume, not BACK.
    static inline bool GetEscGamePadOnly() {
#ifdef GTASA
        return false;
#else
        CPad* pad = CPad::GetPad(0);
        return pad->NewState.Start && !pad->OldState.Start;
#endif
    }

    static inline bool GetLMBPressed() {
        CPad* pad = CPad::GetPad(0);
        return pad->NewMouseControllerState.lmb;
    }

    static inline bool GetLMB() {
        CPad* pad = CPad::GetPad(0);
#if defined(GTASA) || defined(GTAVC)
        return !pad->NewMouseControllerState.lmb && pad->OldMouseControllerState.lmb;
#else
        return pad->NewMouseControllerState.lmb && !pad->OldMouseControllerState.lmb;
#endif
    }

    static inline bool GetEsc() {
        CPad* pad = CPad::GetPad(0);
        bool back = (!pad->NewState.ButtonTriangle && pad->OldState.ButtonTriangle);

        if (prefsConfigSetup == PAD_IV_CONTROLS_MODE) {
            back = (!pad->NewState.ButtonCircle && pad->OldState.ButtonCircle);
        }

        return back || (pad->NewKeyState.esc && !pad->OldKeyState.esc);
    }

    static inline void UpdateMouse(CMenuManager* _this) {
        if (!_this->m_bShowMouse
            && (_this->m_nMouseTempPosX != _this->m_nMousePosX ||
                _this->m_nMouseTempPosY != _this->m_nMousePosY)) {
            _this->m_bShowMouse = true;
        }

        _this->m_nMouseOldPosX = _this->m_nMousePosX;
        _this->m_nMouseOldPosY = _this->m_nMousePosY;
        _this->m_nMousePosX = _this->m_nMouseTempPosX;
        _this->m_nMousePosY = _this->m_nMouseTempPosY;

        if (_this->m_nMousePosX < 0)
            _this->m_nMousePosX = 0;
        if (_this->m_nMousePosX > SCREEN_WIDTH)
            _this->m_nMousePosX = SCREEN_WIDTH;
        if (_this->m_nMousePosY < 0)
            _this->m_nMousePosY = 0;
        if (_this->m_nMousePosY > SCREEN_HEIGHT)
            _this->m_nMousePosY = SCREEN_HEIGHT;

        CPad* pad = CPad::GetPad(0);
        if (GetLeft() ||
            GetRight() ||
            GetUp() ||
            GetDown() ||
            GetEsc() ||
            GetEnter() ||
            pad->NewKeyState.esc ||
            pad->NewKeyState.insert ||
            pad->NewKeyState.del ||
            pad->NewKeyState.home ||
            pad->NewKeyState.end ||
            pad->NewKeyState.pgup ||
            pad->NewKeyState.pgdn ||
            pad->NewKeyState.up ||
            pad->NewKeyState.down ||
            pad->NewKeyState.left ||
            pad->NewKeyState.right ||
            pad->NewKeyState.scroll ||
            pad->NewKeyState.pause ||
            pad->NewKeyState.numlock ||
            pad->NewKeyState.div ||
            pad->NewKeyState.mul ||
            pad->NewKeyState.sub ||
            pad->NewKeyState.add ||
            pad->NewKeyState.enter ||
            pad->NewKeyState.decimal ||
            pad->NewKeyState.num1 ||
            pad->NewKeyState.num2 ||
            pad->NewKeyState.num3 ||
            pad->NewKeyState.num4 ||
            pad->NewKeyState.num5 ||
            pad->NewKeyState.num6 ||
            pad->NewKeyState.num7 ||
            pad->NewKeyState.num8 ||
            pad->NewKeyState.num9 ||
            pad->NewKeyState.num0 ||
            pad->NewKeyState.back ||
            pad->NewKeyState.tab ||
            pad->NewKeyState.capslock ||
            pad->NewKeyState.extenter ||
            pad->NewKeyState.lshift ||
            pad->NewKeyState.rshift ||
            pad->NewKeyState.shift ||
            pad->NewKeyState.lctrl ||
            pad->NewKeyState.rctrl ||
            pad->NewKeyState.lmenu ||
            pad->NewKeyState.rmenu ||
            pad->NewKeyState.lwin ||
            pad->NewKeyState.rwin ||
            pad->NewKeyState.apps) {
            _this->m_bShowMouse = false;
        }
    }

    static inline uint8_t GetTargetPage() {
        uint8_t targetPage = tabs.at(currentTab).targetPage;

        if (saveMenuActive && targetPage == MENUPAGE_NEW_GAME) {
#ifdef GTA3
            targetPage = MENUPAGE_SAVE;
#elif GTAVC
            targetPage = MENUPAGE_CHOOSE_SAVE_SLOT;
#elif GTASA
            targetPage = MENUPAGE_CHOOSE_SAVE_SLOT;
#endif
        }

        return targetPage;
    }

    static inline uint8_t CheckHover(CMenuManager* _this, float x1, float x2, float y1, float y2) {
        CPad* pad = CPad::GetPad(0);

        uint8_t result = 0;

        if (!_this->m_bShowMouse)
            return 0;

        if (_this->m_nMousePosX > x1 && _this->m_nMousePosX < x2 &&
            _this->m_nMousePosY > y1 && _this->m_nMousePosY < y2) {
            result = 1;

            if (GetLMBPressed())
                result = 3;

            if (GetLMB())
                result = 2;
        }

        return result;
    }

    static inline uint8_t CheckHover(CMenuManager* _this, CRect rect) {
        return CheckHover(_this, rect.left, rect.right, rect.top, rect.bottom);
    }

    static inline void ClearInput() {
        CPad* pad = CPad::GetPad(0);
#ifdef GTA3
        const auto phase = pad->Phase;
#endif
        pad->Clear(0
#ifdef GTASA
        , false // Preserve SA pad Phase: this is input debouncing, not pad initialisation.
#endif
        );
#ifdef GTA3
        pad->Phase = phase;
#endif
    }

    static inline void SwitchMenuPage(CMenuManager* _this, int32_t page, bool refresh) {
        if (page < 0 || page >= NUM_MENU_PAGES) return;
        _this->m_nPreviousMenuPage = _this->m_nCurrentMenuPage;
        _this->m_nCurrentMenuPage = page;
        _this->m_nCurrentMenuEntry = 0;

#if (defined(GTA3) && defined(LC01)) || defined(GTAVC)
        currPlayerSkinPage = 0;
        currPlayerSkin = 0;
#endif

#ifdef GTAVC
        _this->m_nOptionHighlightTransitionBlend = 0;
        UpdateBackPoly(_this);
#endif

#if defined(GTA3) && defined(LC01)
        _this->m_nMenuFadeAlpha = 255;
#endif

#if (defined(GTA3) && !defined(LC01)) || defined(GTAVC)
        if (refresh) {
            _this->m_nMenuFadeAlpha = 0;
        }
#endif

#if (defined(GTA3) && defined(LC01)) || defined(GTAVC)
        if (page == MENUPAGE_SKIN_SELECT && !playerSkinInitialised) {
            auto playa = FindPlayerPed();

            if (!gpPlayerClump && playa) {
                CBaseModelInfo* mi = CModelInfo::GetModelInfo("player", 0);
                if (mi) {
                    RpClump* clump = (RpClump*)mi->CreateInstance();
                    if (clump) {
                        CWorld::Players[0].LoadPlayerSkin();

                        previousFOV = CDraw::ms_fFOV;
                        CDraw::ms_fFOV = 40.0f;

                        RpAnimBlendClumpInit(clump);

                        CAnimBlendAssociation* animAssoc = CAnimManager::AddAnimation(clump, playa->m_nAnimGroupId, 3);
                        gpPlayerClump = clump;
                    }
                }
            }

            _this->m_bSkinsEnumerated = false;
            playerRotation = -25.0f;
            playerRotationLerp = -25.0f;
            playerZoom = 1.0f;
            playerZoomLerp = 1.0f;
            playerSkinInitialised = true;
        }

        if (page != MENUPAGE_SKIN_SELECT && playerSkinInitialised) {
            if (gpPlayerClump) {
                RpClumpDestroy(gpPlayerClump);
                gpPlayerClump = nullptr;
            }
            CDraw::ms_fFOV = previousFOV;

            playerSkinInitialised = false;
        }
#endif
    }

#ifdef GTAVC
    static inline void UpdateBackPoly(CMenuManager* _this) {
        if (!updateBackPoly)
            return;

        const float me = 16.0f;


        float x = DEFAULT_SCREEN_WIDTH / 2;
        float y = DEFAULT_SCREEN_HEIGHT / 2;
        float halfw = (DEFAULT_SCREEN_WIDTH - 64.0f) / 2;
        float halfh = (DEFAULT_SCREEN_HEIGHT - 64.0f) / 2;

        float topOffset = (24.0f);
        float bottomOffset = (58.0f);
        float leftRightOffset = (16.0f);

        tempBackgroundPoly.x1 = (x - halfw + leftRightOffset - plugin::RandomNumberInRange(-me / 2, me / 2));  tempBackgroundPoly.x2 = (x + halfw - leftRightOffset + plugin::RandomNumberInRange(-me / 2, me / 2));
        tempBackgroundPoly.y1 = (y - halfh + topOffset - plugin::RandomNumberInRange(-me / 2, me / 2));  tempBackgroundPoly.y2 = (y - halfh + topOffset - plugin::RandomNumberInRange(-me / 2, me / 2));

        tempBackgroundPoly.x3 = (x - halfw + leftRightOffset - plugin::RandomNumberInRange(-me / 2, me / 2));  tempBackgroundPoly.x4 = (596.0f);
        tempBackgroundPoly.y3 = (y + halfh - bottomOffset + plugin::RandomNumberInRange(-me / 2, me / 2));  tempBackgroundPoly.y4 = (366.0f);

        updateBackPoly = false;
    }

    static inline void UpdateItemPoly(CMenuManager* _this, float x, float y, float halfw, float halfh) {
        if (!updateItemPoly)
            return;

        const float me = 8.0f;

        tempItemPoly.x1 = (x - halfw - ScaleX(plugin::RandomNumberInRange(-me / 2, me / 2)));  tempItemPoly.x2 = (x + halfw + ScaleX(plugin::RandomNumberInRange(-me / 2, me / 2)));
        tempItemPoly.y1 = (y - halfh - ScaleY(plugin::RandomNumberInRange(-me / 2, me / 2)));  tempItemPoly.y2 = (y - halfh - ScaleY(plugin::RandomNumberInRange(-me / 2, me / 2)));

        tempItemPoly.x3 = (x - halfw - ScaleX(plugin::RandomNumberInRange(-me / 2, me / 2)));  tempItemPoly.x4 = (x + halfw + ScaleX(plugin::RandomNumberInRange(-me / 2, me / 2)));
        tempItemPoly.y3 = (y + halfh + ScaleY(plugin::RandomNumberInRange(-me / 2, me / 2)));  tempItemPoly.y4 = (y + halfh + ScaleY(plugin::RandomNumberInRange(-me / 2, me / 2)));

        updateItemPoly = false;
    }
#endif

    static inline void SwitchTab(CMenuManager* _this, uint8_t tab) {
        if (!IsTabAvailable(_this, tab))
            return;

        EscTab(_this, false);

        currentInput = INPUT_TAB;
        currentTab = tab;
#if defined(GTA3) || defined(GTAVC)
        DMAudio.PlayFrontEndSound(FE_SOUND_SWITCH, 0);
#elif GTASA
        AudioEngine.ReportFrontendAudioEvent(FE_SOUND_SWITCH, 0.0f, 1.0f);
#endif
#ifdef GTAVC
        updateBackPoly = true;
        updateItemPoly = true;
#endif

#ifdef GTAVC
        RestoreAllScreenHacks(_this, true);
#endif
    }

    static inline uint32_t GetAlpha(uint32_t a = 255) {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

#if defined(GTA3) && !defined(LC01)
        return std::min(menuAlpha, a);
#else
        return a;
#endif
    }

    static inline bool GetGTA3LCS() {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

#if defined(GTA3) && defined(LC01)
        return true;
#else
        return false;
#endif
    }

    static inline uint8_t GetCurrentInput() {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

        return currentInput;
    }

    typedef uint8_t(*MenuOptionCB)(uint32_t action, int8_t arrows, bool* back, bool enter);
    typedef plugin::char_t* (*MenuOptionStringsCB)(uint32_t action);

    static inline SkyCallbacks<MenuOptionCB> menuOptionCallbacks = {};
    static inline SkyCallbacks<MenuOptionStringsCB> menuOptionStringCallbacks = {};
    static inline std::unordered_map<uint32_t, uint32_t> menuOptionOrientationsMap = {};
    static inline SkyCallbacks<void(*)(bool)> saveOrLoadCallbacks = {};

#ifdef GTASA
    static inline bool pendingLanguageReinit = false;
#endif
    static inline void ProcessMenuOptionsCB(MenuOptionCB cb) {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

        menuOptionCallbacks.Add(cb);
    }

    static inline void ProcessMenuOptionsStringsCB(MenuOptionStringsCB cb) {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif
        menuOptionStringCallbacks.Add(cb);
    }

    static inline void AddEntryToMenuScreen(uint32_t screen, uint32_t entry, uint32_t action, const char* entryName, uint32_t targetScreen, uint32_t orientation) {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif
        if (screen >= NUM_MENU_PAGES || entry >= NUM_ENTRIES || !entryName ||
            strlen(entryName) >= sizeof(aScreens[screen].m_aEntries[entry].m_EntryName)) return;
        aScreens[screen].m_aEntries[entry].m_nAction = action;
        strcpy(aScreens[screen].m_aEntries[entry].m_EntryName, entryName);
        aScreens[screen].m_aEntries[entry].m_nSaveSlot = 0;
        aScreens[screen].m_aEntries[entry].m_nTargetMenu = targetScreen;
        menuOptionOrientationsMap[action] = orientation;
    }

    static inline void SaveOrLoadSettingsCB(void (*cb)(bool isLoading)) {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif
        saveOrLoadCallbacks.Add(cb);
    }

    static inline void EnterTab(CMenuManager* _this, int32_t i = -1, bool playSound = true) {
        if (saveMenuActive)
            return;

        if (i != -1 && !IsTabAvailable(_this, i)) return;
        if (i != -1)
            currentTab = i;
        else
            i = currentTab;

#ifdef GTA3
#elif GTAVC
        if (i == TAB_BRI)
            return;
#elif GTASA
        if (i == TAB_GAL) {
            if (numGalleryPhotos <= 0)
                return;
            else {
                scanGalleryPhotos = true;
            }
        }
#endif

        SwitchMenuPage(_this, GetTargetPage(), false);
        _this->m_nCurrentMenuEntry = 0;
        _this->m_nHoverOption = 0;

        currentInput = INPUT_STANDARD;

        if (i == TAB_AUD) {
#if defined(GTA3) || defined(GTAVC)
            DMAudio.PlayFrontEndTrack(_this->m_nPrefsRadioStation, 1);
#elif GTASA
            AudioEngine.StartRadio(_this->m_nPrefsRadioStation, 0);
#endif
        }

        if (playSound) {
#if defined(GTA3) || defined(GTAVC)
            DMAudio.PlayFrontEndSound(FE_SOUND_ENTER, 0);
#elif GTASA
            AudioEngine.ReportFrontendAudioEvent(FE_SOUND_ENTER, 0.0f, 1.0f);
#endif
        }
#ifdef GTAVC
        updateItemPoly = true;
#endif
        previousMenuEntry = -1;
        justEnteredTab = true;
    }

    static inline void ChangeState(int8_t state) {
        menuState = state;
        timeToWaitBeforeStateChange = CTimer::m_snTimeInMillisecondsPauseMode
#if defined(GTA3) && !defined(LC01)
            + 500
#endif
            ;
    }

    static inline void EscTab(CMenuManager* _this, bool playSound = true) {
#ifdef GTASA
        // SKYUI_GALLERY_FULLVIEW2_V207_BACK
        // Full View 2 -> Full View 1; the next BACK goes to thumbnails.
        if (_this->m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            currentInput == INPUT_STANDARD && galleryFullView2 &&
            !cameraPreviewActive) {
            galleryFullView2 = false;
            galleryFullView = true;
            ClearInput();
            return;
        }
#endif
        // SKYUI_GALLERY_V3
        // Back from full photograph returns to the thumbnail grid.
        if (_this->m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            currentInput == INPUT_STANDARD &&
            galleryFullView) {
            if (cameraPreviewActive && cameraPreviewOpenedFrontend) {
                cameraPreviewActive = false;
                cameraPreviewOpenedFrontend = false;
                cameraPreviewStartupRequested = false;
                cameraPreviewPending = false;
                cameraPreviewPendingPath.clear();

                galleryFullView = false;
                GalleryShutdown();
                scanGalleryPhotos = true;

                ChangeState(STATE_CLOSING);
                ClearInput();
                return;
            }

            cameraPreviewActive = false;
            galleryFullView = false;
            galleryFullView2 = false;
            return;
        }
#ifdef GTASA
        if (AudioEngine.IsRadioRetuneInProgress())
            return;
#endif

        if (saveMenuActive) {
            ChangeState(STATE_CLOSING);
            return;
        }

        currentInput = INPUT_TAB;
        if (playSound)
            ClearInput();

#ifdef GTASA
        if (currentTab == TAB_GAL) {
            GalleryShutdown();
            scanGalleryPhotos = true;
        }
#endif

        if (_this->m_nCurrentMenuPage == MENUPAGE_SOUND_SETTINGS) {
#if defined(GTA3) || defined(GTAVC)
            DMAudio.StopFrontEndTrack();
#elif GTASA
            AudioEngine.RetuneRadio(_this->m_nPrefsRadioStation);
            AudioEngine.StopRadio(0, 0);
#endif
        }

        if (playSound) {
#if defined(GTA3) || defined(GTAVC)
            DMAudio.PlayFrontEndSound(FE_SOUND_BACK, 0);
#elif GTASA
            AudioEngine.ReportFrontendAudioEvent(FE_SOUND_BACK, 0.0f, 1.0f);
#endif
        }
#ifdef GTAVC
        updateItemPoly = true;
#endif
        previousMenuEntry = -1;
        justEnteredTab = false;
    }

    static inline void EscMenuCompletely(CMenuManager* _this) {
        _this->RequestFrontEndShutDown();
        _this->SwitchMenuOnAndOff();
        ClearInput();
        Clear(_this);
#if defined(GTA3) || defined(GTAVC)
        DMAudio.PlayFrontEndSound(FE_SOUND_ESC, 0);
#endif
    }

    static inline void UpdateTab(CMenuManager* _this) {
#ifdef GTASA
        _this->m_bStandardInput = false;
#endif

        int firstTab = 0;
        int lastTab = tabs.size() - 1;
#if defined(GTAVC) || (defined(GTA3) && defined(LC01))
        if (!_this->m_bGameNotLoaded) {
            if (currentTab >= TAB_MAP && currentTab <= TAB_STA) {
                firstTab = TAB_MAP;
                lastTab = TAB_STA;
            }
            else if (currentTab >= TAB_CON && currentTab <= TAB_PS) {
                firstTab = TAB_CON;
                lastTab = TAB_PS;
            }
        }
#elif GTASA
        if (!_this->m_bGameNotLoaded) {
            // Loaded-game pause menu: navigate across all eight SA tabs.
            firstTab = TAB_SAV;
            lastTab = TAB_GRA;
        }
#endif

        int32_t tab = currentTab;
        if (GetLeft()) {
            while (true) {
                if (tab == firstTab)
                    tab = lastTab;
                else
                    tab--;

                if (IsTabAvailable(_this, tab)) {
                    break;
                }
            }

            SwitchTab(_this, tab);
        }
        else if (GetRight()) {
            while (true) {
                if (tab == lastTab)
                    tab = firstTab;
                else
                    tab++;

                if (IsTabAvailable(_this, tab)) {
                    break;
                }
            }

            SwitchTab(_this, tab);
        }

#if defined(GTAVC) || defined(GTASA) || (defined(GTA3) && defined(LC01))
        #ifdef GTASA
        // Vertical navigation follows the exact SA layout drawn by DrawFront:
        // initial frontend = 3 + 2 visible tabs; loaded game = 5 + 4.
        if (GetUp() || GetDown()) {
            std::vector<int32_t> visibleTabs;
            visibleTabs.reserve(tabs.size());

            for (int32_t i = 0; i < static_cast<int32_t>(tabs.size()); ++i) {
                if (IsTabAvailable(_this, i))
                    visibleTabs.push_back(i);
            }

            const int32_t firstRowCount =
                (visibleTabs.size() <= 5) ? 3 : 5;
            const int32_t secondRowCount =
                static_cast<int32_t>(visibleTabs.size()) - firstRowCount;

            int32_t visibleIndex = -1;
            for (int32_t i = 0;
                 i < static_cast<int32_t>(visibleTabs.size());
                 ++i) {
                if (visibleTabs[i] == currentTab) {
                    visibleIndex = i;
                    break;
                }
            }

            if (visibleIndex >= 0 && secondRowCount > 0) {
                int32_t targetIndex = -1;

                if (GetDown() && visibleIndex < firstRowCount) {
                    // Row 1 -> Row 2, preserving the visual column.
                    const int32_t column = visibleIndex;
                    targetIndex = firstRowCount +
                        std::min(column, secondRowCount - 1);
                }
                else if (GetUp() && visibleIndex >= firstRowCount) {
                    // Row 2 -> Row 1, preserving the visual column.
                    const int32_t column = visibleIndex - firstRowCount;
                    targetIndex = std::min(column, firstRowCount - 1);
                }

                if (targetIndex >= 0 &&
                    targetIndex < static_cast<int32_t>(visibleTabs.size())) {
                    SwitchTab(_this, visibleTabs[targetIndex]);
                }
            }
        }
        #else
        // Preserve the existing non-SA behavior.
        if (!_this->m_bGameNotLoaded) {
            if (GetDown() || GetUp()) {
                switch (currentTab) {
                case 0: tab = 4; break;
                case 1: tab = 5; break;
                case 2: tab = 6; break;
                case 3: tab = NUM_TABS - 1; break;
                case 4: tab = 0; break;
                case 5: tab = 1; break;
                case 6: tab = 2; break;
                case 7: tab = 3; break;
                }
                SwitchTab(_this, tab);
            }
        }
        #endif
#endif

        if (_this->m_nCurrentMenuPage != GetTargetPage())
            SwitchMenuPage(_this, GetTargetPage(), true);
        else {
            if (GetEnter()) {
                EnterTab(_this);
            }
            else if ((GetEsc() || GetEscGamePadOnly()) && !_this->m_bGameNotLoaded) {
                ChangeState(STATE_CLOSING);
            }
        }

        uint8_t hover = GetCheckHoverForStandardInput(_this);
        if (_this->m_bShowMouse) {
            if (hover == 2) {
                EnterTab(_this, currentTab, true);
            }
        }
    }

    static inline uint8_t GetCheckHoverForStandardInput(CMenuManager* _this) {
        if (justEnteredTab)
            return false;

#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif
#if (defined(GTA3) && !defined(LC01)) || defined(GTAVC)
        float x1 = ScaleXKeepCentered(32.0f);
        float x2 = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 32.0f);
        float y1 = ScaleY(32.0f);
        float y2 = ScaleY(DEFAULT_SCREEN_HEIGHT - 32.0f - 92.0f);
#elif defined(GTASA) || (defined(GTA3) && defined(LC01))
        float x1 = 0.0f;
        float x2 = SCREEN_WIDTH;
        float y1 = 0.0f;
        float y2 = ScaleY(DEFAULT_SCREEN_HEIGHT - 92.0f);

        if ((_this->m_nCurrentMenuPage == MENUPAGE_MAP || _this->m_nCurrentMenuPage == MENUPAGE_CHOOSE_SAVE_SLOT) && currentInput != INPUT_TAB)
            y2 = ScaleY(DEFAULT_SCREEN_HEIGHT);
#endif

        if (_this->m_nCurrentMenuPage == MENUPAGE_KEYBOARD_CONTROLS
            )
            return true;

        return _this->m_bShowMouse ? (CheckHover(_this, x1, x2, y1, y2)) : true;
    }

    static inline void UpdateStandard(CMenuManager* _this) {
#ifdef GTASA
        _this->m_bStandardInput = true;
#endif

        if (previousMenuPage != _this->m_nCurrentMenuPage) {
            //_this->m_nCurrentMenuEntry = 0;
            previousMenuPage = _this->m_nCurrentMenuPage;

#ifdef GTAVC
            updateItemPoly = true;
#endif
            justEnteredTab = false;
        }

        // A foreign menu can return to a tab root without switching SkyUI's
        // selected tab. Its native parent points to itself, so reconcile the
        // root before handling Back; leave foreign pages and child pages alone.
        if (!saveMenuActive) {
            for (size_t i = 0; i < tabs.size(); ++i) {
                if (tabs[i].targetPage == _this->m_nCurrentMenuPage) {
                    currentTab = static_cast<uint8_t>(i);
                    break;
                }
            }
        }

        if (_this->m_nCurrentMenuPage != GetTargetPage()
#ifdef GTAVC
            || IsCurrentScreenCustom(_this)
#endif
            ) {
#ifdef GTAVC
            if (GetEsc() && IsCurrentScreenCustom(_this))
                RestoreAllScreenHacks(_this, true);
#endif
        }
        else {
            if (GetEsc()) {
                EscTab(_this);
            }
            // Stats Enter/A stays in standard input so the active highlight is preserved.
        }
    }

    static inline int32_t GetTimeToWaitBeforeStateChange() {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

        return timeToWaitBeforeStateChange;
    }

    static inline float GetMenuOffsetX() {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

#if defined(GTA3) && !defined(LC01)
        return menuOffsetX;
#else
        return 0.0f;
#endif
    }

    static inline void PrintPlain(float x, float y, const std::string& text) {
#ifdef GTASA
        CFont::PrintString(x, y, text.c_str());
#else
        std::wstring wide(text.begin(), text.end());
        CFont::PrintString(x, y, wide.c_str());
#endif
    }

    static inline void PrintSettingsColumn(float x, float y, const std::string& text, float width) {
        CFont::SetScale(ScaleX(0.43f), ScaleY(0.85f));
#ifdef GTASA
        const float measured = CFont::GetStringWidth(text.c_str(), true);
#else
        const std::wstring wide(text.begin(), text.end());
        const float measured = CFont::GetStringWidth(wide.c_str(), true);
#endif
        if (measured > width && measured > 0.0f)
            CFont::SetScale(ScaleX(0.43f) * width / measured, ScaleY(0.85f));
        PrintPlain(x, y, text);
        CFont::SetScale(ScaleX(0.43f), ScaleY(0.85f));
    }


    static inline bool ProcessControllerSettings(CMenuManager* menu) {
        auto* pad = CPad::GetPad(0);
        const int page = menu->m_nCurrentMenuPage;

        // A foreign menu transition relinquishes the SkyUI options panel.
        if (menuSettings.active && page != settingsOwnerPage) {
            menuSettings.active = false;
            settingsNavigation.Reset();
            return false;
        }

        const bool displayPage = page == MENUPAGE_DISPLAY_SETTINGS;

        if (!displayPage && !menuSettings.active)
            return false;

        UpdateMouse(menu);

        const bool linkClick =
            !menuSettings.active &&
            menu->m_bShowMouse &&
            CheckHover(
                menu,
                ScaleXKeepCentered(36.0f),
                ScaleXKeepCentered(360.0f),
                ScaleY(359.0f),
                ScaleY(379.0f)
            ) == 2;

        const bool ownToggle =
            (pad->NewKeyState.FKeys[6] && !pad->OldKeyState.FKeys[6]) ||
            (displayPage &&
                (linkClick ||
                 (pad->NewState.Select && !pad->OldState.Select)));

        if (ownToggle && currentInput == INPUT_STANDARD) {
            if (menuSettings.active) {
                menuSettings.active = false;
                settingsNavigation.Reset();
            }
            else {
                menuSettings.active = true;
                settingsOwnerPage = page;
                settingsNavigation.Reset();
            }

            ClearInput();
            return true;
        }

        if (!menuSettings.active)
            return false;

        if (GetEsc() || GetEscGamePadOnly()) {
            menuSettings.active = false;
            settingsNavigation.Reset();
            ClearInput();
            return true;
        }

        SettingsPanel& settings = menuSettings;

        if ((pad->NewKeyState.home && !pad->OldKeyState.home) ||
            (pad->NewState.ButtonSquare && !pad->OldState.ButtonSquare)) {
            menuSettings.RestoreSelected();
            return true;
        }

        const int count = static_cast<int>(settings.options.size());

        const int navigation =
            settingsNavigation.Update(
                CTimer::m_snTimeInMillisecondsPauseMode,
                pad->NewState.LeftStickX,
                pad->NewState.LeftStickY,
                pad->NewState.DPadLeft || pad->NewKeyState.left,
                pad->NewState.DPadRight || pad->NewKeyState.right,
                pad->NewState.DPadUp || pad->NewKeyState.up,
                pad->NewState.DPadDown || pad->NewKeyState.down
            );

        if (navigation)
            menu->m_bShowMouse = false;

        if (navigation == 3 || GetWheelUp())
            settings.MoveSelection(-1);

        if (navigation == 4 || GetWheelDown())
            settings.MoveSelection(1);

        if ((pad->NewKeyState.pgup && !pad->OldKeyState.pgup) ||
            (pad->NewState.LeftShoulder1 && !pad->OldState.LeftShoulder1))
            settings.MoveSelection(-1, true);

        if ((pad->NewKeyState.pgdn && !pad->OldKeyState.pgdn) ||
            (pad->NewState.RightShoulder1 && !pad->OldState.RightShoulder1))
            settings.MoveSelection(1, true);

        const int first = settings.selection / 7 * 7;

        int edit =
            navigation == 1 ? -1 :
            navigation == 2 || GetEnter() ? 1 : 0;

        if (settingsNavigation.Repeated() &&
            !settings.Repeatable(settings.selection))
            edit = 0;

        if (menu->m_bShowMouse) {
            for (int i = first; i < std::min(first + 7, count); ++i) {
                float y = ScaleY(116.0f + (i - first) * 30.0f);

                if (CheckHover(
                        menu,
                        ScaleXKeepCentered(52.0f),
                        ScaleXKeepCentered(588.0f),
                        y,
                        y + ScaleY(25.0f)
                    ) == 2) {

                    settings.selection = i;

                    if (menu->m_nMousePosX >= ScaleXKeepCentered(454.0f))
                        edit =
                            menu->m_nMousePosX < ScaleXKeepCentered(518.0f)
                                ? -1
                                : 1;
                }
            }

            if (CheckHover(
                    menu,
                    ScaleXKeepCentered(52.0f),
                    ScaleXKeepCentered(174.0f),
                    ScaleY(337.0f),
                    ScaleY(354.0f)
                ) == 2)
                settings.MoveSelection(-1, true);

            if (CheckHover(
                    menu,
                    ScaleXKeepCentered(440.0f),
                    ScaleXKeepCentered(588.0f),
                    ScaleY(337.0f),
                    ScaleY(354.0f)
                ) == 2)
                settings.MoveSelection(1, true);

            if (CheckHover(
                    menu,
                    ScaleXKeepCentered(52.0f),
                    ScaleXKeepCentered(190.0f),
                    ScaleY(383.0f),
                    ScaleY(401.0f)
                ) == 2) {

                menuSettings.active = false;
                settingsNavigation.Reset();
                ClearInput();
                return true;
            }
        }

        if (edit)
            settings.Change(edit);

#ifdef GTAVC
        updateItemPoly = true;
        updateBackPoly = true;
#endif

        previousTimeInMilliseconds =
            CTimer::m_snTimeInMillisecondsPauseMode;

        return true;
    }
    static inline void DrawControllerSettings(CMenuManager*) {
        SettingsPanel& settings = menuSettings;
        CFont::SetAlphaFade(255.0f);
        CFont::SetSlant(0.0f);
#ifdef GTASA
        CFont::SetJustify(false);
        CFont::SetEdge(0);
#else
        CFont::SetJustifyOff();
#endif
        CSprite2d::DrawRect(CRect(0, 0, SCREEN_WIDTH, menuSettings.active ? float(SCREEN_HEIGHT) : ScaleY(404.0f)), CRGBA(14, 18, 25, 255));
        #ifdef GTASA
        CFont::SetBackground(false, false);
#else
        CFont::SetBackground(false);
#endif
        CFont::SetProportional(true);
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScale(ScaleX(0.43f), ScaleY(0.85f));
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetDropShadowPosition(0);
        CFont::SetColor(CRGBA(225, 225, 225, 255));
        PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(68.0f), "SkyUI options");
const int count = static_cast<int>(settings.options.size());
            const int first = settings.selection / 7 * 7;
            for (int i = first; i < std::min(first + 7, count); ++i) {
                float y = ScaleY(116.0f + (i - first) * 30.0f);
                if (i == settings.selection)
                    CSprite2d::DrawRect(CRect(ScaleXKeepCentered(46.0f), y - ScaleY(3.0f), ScaleXKeepCentered(594.0f), y + ScaleY(25.0f)), CRGBA(45, 76, 106, 255));
                CFont::SetOrientation(ALIGN_LEFT);
                PrintSettingsColumn(ScaleXKeepCentered(54.0f), y, settings.options[i].label, ScaleX(380.0f));
                std::string label = settings.ValueLabel(i);
                CFont::SetOrientation(ALIGN_RIGHT);
                PrintSettingsColumn(ScaleXKeepCentered(566.0f), y, label, ScaleX(86.0f));
                CFont::SetOrientation(ALIGN_LEFT);
                PrintPlain(ScaleXKeepCentered(454.0f), y, "-");
                PrintPlain(ScaleXKeepCentered(576.0f), y, "+");
            }
            CFont::SetOrientation(ALIGN_LEFT);
            CFont::SetScale(ScaleX(0.30f), ScaleY(0.65f));
            PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(337.0f), "< Previous page");
            PrintPlain(ScaleXKeepCentered(240.0f), ScaleY(337.0f), "Page " + std::to_string(first / 7 + 1) + " / " + std::to_string((count + 6) / 7));
            PrintPlain(ScaleXKeepCentered(440.0f), ScaleY(337.0f), "Next page >");
            PrintPlain(ScaleXKeepCentered(210.0f), ScaleY(386.0f), settings.status);
        if (menuSettings.active) {
            CFont::SetScale(ScaleX(0.28f), ScaleY(0.65f));
            PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(353.0f), ShowControllerPrompts() ?
                "Square/X: restore selected default" : "Home: restore selected default");
        }
        CFont::SetScale(ScaleX(0.32f), ScaleY(0.7f));
        PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(369.0f), ShowControllerPrompts() ?
            "Stick / D-pad: edit   L1/R1: page   Back: close" : "Arrows: edit   Click -/+: adjust   PgUp/PgDn: page");
        PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(386.0f), "< Back / Esc");
        if (menuSettings.active) {
            CFont::SetOrientation(ALIGN_LEFT);
            CFont::SetScale(ScaleX(0.5f * skyMenuOptions.tabScale), ScaleY(skyMenuOptions.tabScale));
            PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(407.0f), "Menu text preview");
            CFont::SetScale(ScaleX(0.35f * skyMenuOptions.helpScale), ScaleY(0.7f * skyMenuOptions.helpScale));
            PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(437.0f), "Help text preview - changes apply immediately");
        }
    }

    #ifdef GTASA
    // Common GTA SA helper-text resolver.
    //
    // The actual localized helper strings live in the game's GXT:
    //
    // FE_HLPH  Select
    // FE_HLPE  Back
    // FE_HLPW  Save Photo
    // FE_HLPG  Move
    // FE_HLPI  Move
    // FE_HLPA  Legend on/off
    // FE_HLPB  Zoom in/out
    // FE_HLPC  Target on/off
    // FE_HLPO  Scroll
    // FE_HLPT  Blip Menu
    // FE_HLPF  Scroll
    // FE_HLPM  Delete
    //
    // FEDS_SE / FEDS_BA / FEDSBAC are SkyUI helper-state aliases,
    // not the localized GXT entries themselves.
    static inline const plugin::char_t* GetGtaHelperText(
        const std::string& key
    ) {
        // Private gallery prompts have no native controller-glyph tokens.
        if (key == "SK_GDEL") return "DELETE";
        if (key == "SK_GUD") return "MOVE";
        // SKYUI_CAMERA_PREVIEW_SPRITES_V1
        if (key == "SK_GSKB") return "SKIP BACK";
        if (key == "SK_GSKF") return "SKIP FORWARD";
        if (key == "SK_GSCR") return "SCROLL";
        const char* gxtKey = key.c_str();

        if (key == "FEDS_SE") {
            gxtKey = "FE_HLPH";
        }
        else if (key == "FEDS_BA") {
            gxtKey = "FE_HLPE";
        }

        static std::string cleanText;

        const plugin::char_t* nativeText =
            TheText.Get(gxtKey);

        // SKYUI_MAP_PC_STRIP_CONTROLLER_CODES
        // PC map helpers use SkyUI's keyboard/mouse sprites.
        // Strip native GXT glyph tokens before GTA/GInput renders them.
        // Controller layouts 1 and 2 retain their existing behavior.
        if (FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP &&
            !ShowControllerNavigationPrompts()) {

            cleanText = nativeText ? nativeText : "";

            for (size_t pos = 0; pos < cleanText.size();) {
                if (cleanText[pos] == '~') {
                    const size_t close =
                        cleanText.find('~', pos + 1);

                    if (close != std::string::npos) {
                        cleanText.erase(pos, close - pos + 1);
                        continue;
                    }
                }

                ++pos;
            }

            return cleanText.c_str();
        }

        // The custom SkyUI controller renderer owns only:
        //
        //   FE_HLPH / FEDS_SE  -> SELECT
        //   FE_HLPE / FEDS_BA  -> Layout 1 BACK
        //   FE_HLPW / FEDSBAC  -> Layout 2 BACK
        //
        // For those helpers DrawControllerHelpPrompt() draws the
        // correct texture itself, and DrawHelpText() suppresses the
        // native PrintString() call when promptDrawn == true.
        //
        // All other controller helpers MUST retain GTA's native
        // ~...~ control codes because those codes carry the native
        // controller/navigation textures.

        const bool customControllerHelper =
            key == "FE_HLPH" ||
            key == "FEDS_SE" ||
            key == "FE_HLPE" ||
            key == "FEDS_BA" ||
            key == "FE_HLPW" ||
            key == "FEDSBAC";

        // Controller mode belongs entirely to GTA/GInput.
        // Preserve native ~...~ control codes so GInput can
        // select the correct physical controller glyph.
        const bool navigationHelper =
            key == "FE_HLPG" ||
            key == "FE_HLPI" ||
            key == "FE_HLPO" ||
            key == "FEDS_AM";

        const bool controllerOwnsHelper =
            navigationHelper
                ? ShowControllerNavigationPrompts()
                : ShowControllerPrompts();

        if (controllerOwnsHelper) {
            /*
             * Controller helpers normally remain GTA/GInput-owned.
             *
             * Layout 1 BACK is the single physical-glyph exception.
             * SkyUI draws CTRBTN_Y ("triangle") for this action.
             *
             * Do not return nativeText for this one case:
             * continuing into the existing stripping path removes
             * the native control code that would otherwise draw B.
             *
             * Layout 2 remains completely native/GInput-owned.
             */
            // SkyUI owns the BACK glyph in both controller layouts.
            //
            // Layout 1 -> CTRBTN_Y / Triangle
            // Layout 2 -> CTRBTN_B / Circle
            //
            // Do not return nativeText for either layout here,
            // otherwise GTA/GInput can draw a second BACK glyph.
            const bool skyUiBack =
                key == "FE_HLPE" ||
                key == "FEDS_BA" ||
                key == "FEDSBAC";

            // SkyUI draws its own glyph for SELECT and BACK.
            // Keep the localized GXT caption, but strip GTA/GInput's
            // embedded control glyph so we do not draw it twice.
            if (!customControllerHelper) {

                return nativeText;
            }
        }

        // PC mode belongs entirely to SkyUI.
        // Strip GTA control codes from every native helper string
        // so GInput cannot inject controller glyphs beside pcbtns.
        cleanText = nativeText ? nativeText : "";

        // Custom SkyUI controller prompts already draw their own
        // texture. Remove the native controller/icon control codes
        // from the text so GTA does not provide another icon path.
        for (size_t pos = 0; pos < cleanText.size();) {
            if (cleanText[pos] == '~') {
                const size_t close =
                    cleanText.find('~', pos + 1);

                if (close != std::string::npos) {
                    cleanText.erase(pos, close - pos + 1);
                    continue;
                }
            }

            ++pos;
        }

        return cleanText.c_str();
    }
#endif
static inline const plugin::char_t* GetHelpPrompt(const std::string& key) {
        // Controller-specific helper rendering resolves native GTA GXT keys directly.
        const char* replacement = nullptr;
#ifdef GTAVC
        if (key == "FEI_BTX") replacement = "SK_KEYE";
        else if (key == "FEI_BTT" || key == "FEI_BTC" || key == "FEI_STA") replacement = "SK_KEYB";
        else if (key == "FEI_BTD" || key == "FEI_BTU") replacement = "SK_KEYA";
        else if (key == "FEI_R1B") replacement = "SK_KEYZ";
#else
        // Native GTA SA helper strings must come directly from the
        // currently selected GTA GXT language. Do not route these
        // through SkyUI's SK_* text catalog.
        if (
            key == "FEDS_SE" ||
            key == "FE_HLPH"
        )
            return TheText.Get("FE_HLPH");

        if (
            key == "FEDS_BA" ||
            key == "FE_HLPE"
        )
            return TheText.Get("FE_HLPE");

        if (key == "FEDSBAC")
            return TheText.Get("FE_HLPE");

        if (key == "FE_HLPW")
            return TheText.Get("FE_HLPW");

        if (
            key == "FEDS_AM" ||
            key == "FE_HLPG" ||
            key == "FE_HLPI"
        )
            return TheText.Get("FE_HLPG");

        if (key == "FE_HLPA")
            return TheText.Get("FE_HLPA");

        if (key == "FE_HLPB")
            return TheText.Get("FE_HLPB");

        if (key == "FE_HLPC")
            return TheText.Get("FE_HLPC");

        if (key == "FE_HLPO")
            return TheText.Get("FE_HLPO");

        if (key == "FE_HLPT")
            return TheText.Get("FE_HLPT");

        if (key == "FE_HLPF")
            return TheText.Get("FE_HLPF");

        if (key == "FE_HLPM")
            return TheText.Get("FE_HLPM");

        // SkyUI-only helpers continue using the SkyUI catalog.
        if (key == "SK_MODL")
            return textLoader.Get("SK_MODL");


        if (key == "SK_ASPR")
            return textLoader.Get("SK_ASPR");

        return TheText.Get(key.c_str());
#endif
        return textLoader.Get(key.c_str());
    }

    static inline void Process(CMenuManager* _this) {
#ifdef GTASA
        // ModLoader page 44 is external to SkyUI's aScreens[], so handle
        // its SkyUI helper state before the KnownMenu() guard.
        if (_this->m_nCurrentMenuPage == MENUPAGE_MODLOADER) {
            justEnteredTab = false;
            ClearHelpText();
            SetHelpText(0, "FEDS_SE");
            SetHelpText(1, "FEDS_BA");
            SetHelpText(4, "FE_HLPG");
            return;
        }
#endif
        // SKYUI_NATIVE_DELETE_PAGE_V593: native external page owns its own input.
#ifdef GTASA
        if (IsNativeCameraSuccessPage(_this) || IsNativePhotoRemovedPage(_this)) {
            justEnteredTab = false;
            ClearHelpText();
            SetHelpText(0, "FE_HLPH"); // SELECT
            SetHelpText(1, "FE_HLPE"); // BACK (layout aware)
            return;
        }
        if (IsNativeDeletePage(_this)) {
            // SKYUI_NATIVE_DELETE_V597: standard SkyUI SELECT/BACK/MOVE helpers.
            justEnteredTab = false;
            ClearHelpText();
            SetHelpText(0, "FE_HLPH");
            SetHelpText(1, "FE_HLPE");
            SetHelpText(4, "FE_HLPG");
            return;
        }
        // Native return is finalized in onProcess.after, after GTA has
        // executed the selected action and updated the active page.
#endif
        if (!KnownMenu(_this)) {
            menuSettings.active = false;
            settingsNavigation.Reset();
            return;
        }
        justEnteredTab = false;
        ClearHelpText();


#ifdef GTASA
        // Game page: F1 on PC or L1/LB on controller opens ModLoader directly.
        const bool modLoaderShortcut =
            (CPad::NewKeyState.FKeys[0] && !CPad::OldKeyState.FKeys[0]) ||
            (
                HasPadInHands() &&
                CPad::GetPad(0)->NewState.LeftShoulder1 &&
                !CPad::GetPad(0)->OldState.LeftShoulder1
            );

        if (modLoader &&
            _this->m_nCurrentMenuPage == MENUPAGE_NEW_GAME &&
            modLoaderShortcut) {

            modLoaderConfigFallback.loaded = false;
            LoadModLoaderConfigFallback();

            modLoaderReturnPending = true;
            currentInput = INPUT_STANDARD;
            _this->m_bStandardInput = true;

            _this->SwitchToNewScreen(MENUPAGE_MODLOADER);
            return;
        }

        if (_this->m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            !cameraPreviewActive &&
            !cameraPreviewStartupRequested &&
            !galleryDeleteConfirmActive &&
            ((CPad::NewKeyState.FKeys[4] && !CPad::OldKeyState.FKeys[4]) ||
             (HasPadInHands() && CPad::GetPad(0)->NewState.ButtonSquare && !CPad::GetPad(0)->OldState.ButtonSquare))) {
            _this->m_bPrefsSavePhotos = !_this->m_bPrefsSavePhotos;
            _this->SaveSettings();
        }
#endif
        if (ProcessControllerSettings(_this)) return;
        bool classicControls = prefsConfigSetup != PAD_IV_CONTROLS_MODE;

#ifdef GTA3
        switch (currentTab) {
        default:
            SetHelpText(0, "FEDS_SE");

            if (!(currentInput == INPUT_TAB && _this->m_bGameNotLoaded)) {
                SetHelpText(1, "FEDS_BA");

#ifndef LC01
                if (HasPadInHands() && !_this->m_bGameNotLoaded)
                    SetHelpText(2, "FEDS_ST");
#endif
            }

            if (currentInput == INPUT_TAB)
                SetHelpText(4, "FEDS_AM");
            else
                SetHelpText(4, "FEDSAS4");
            break;
        case TAB_STA:
            if (currentInput == INPUT_TAB) {
                SetHelpText(0, "FEDS_SE");
                SetHelpText(1, "FEDS_BA");
                SetHelpText(4, "FEDS_AM");
            }
            else {
                SetHelpText(0, "FEDS_BA");
                SetHelpText(4, "FEDSSC1");
                SetHelpText(5, "FEDSSC2");
            }
            break;
        case TAB_BRI:
            SetHelpText(0, "FEDS_ST");
            SetHelpText(4, "FEDS_AM");
            break;
        case TAB_MAP:
            if (currentInput == INPUT_STANDARD) {
                SetHelpText(0, "FEDS_BA");

#ifdef LC01
                SetHelpText(2, "FE_HLPA");
                SetHelpText(3, "FE_HLPB");
                SetHelpText(4, "FE_HLPC");
#else
                SetHelpText(1, "FE_HLPG");
                SetHelpText(3, "FE_HLPA");
                SetHelpText(4, "FE_HLPB");
                SetHelpText(5, "FE_HLPC");
#endif

            }
            else {
                SetHelpText(0, "FEDS_SE");
                SetHelpText(1, "FEDS_BA");
                SetHelpText(4, "FEDS_AM");
            }
            break;
        }
#elif GTAVC
        if (currentInput == INPUT_STANDARD) {
            if (previousMenuEntry != _this->m_nCurrentMenuEntry) {
                updateItemPoly = true;
                previousMenuEntry = _this->m_nCurrentMenuEntry;
            }

            const CMenuScreen& s = aScreens[_this->m_nCurrentMenuPage];
            const CMenuScreen::CMenuEntry& e = s.m_aEntries[_this->m_nCurrentMenuEntry];

            const wchar_t* str = textLoader.Get(e.m_EntryName);
            float strWidth = CFont::GetStringWidth(str, true) / 2;
            if (_this->m_nPrefsLanguage != 0)
                strWidth += ScaleX(16.0f);

            float x = ScaleXKeepCentered(e.m_nX);
            float y = ScaleY((e.m_nY * DEFAULT_SCREEN_HEIGHT / 448.0f) + 12.0f);

            if (e.m_nAlign == 1) {
                strWidth = ScaleX((DEFAULT_SCREEN_WIDTH / 2) - 82.0f);
                x = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH / 2);
            }
            else if (e.m_nAlign == 2) {
                x -= strWidth;
            }

            UpdateItemPoly(_this, x, y, ScaleX(8.0f) + strWidth, ScaleY(14.0f));
        }

        SetHelpText(0, "FEI_BTX");
        SetHelpText(1, classicControls ? "FEI_BTT" : "FEI_BTC");
        SetHelpText(2, "FEI_STA");
        SetHelpText(3, "FEI_BTD");

        SetHelpText(5, "FEI_SEL");
        SetHelpText(6, "FEI_BAC");
        SetHelpText(7, "FEI_RES");
        SetHelpText(8, "FEI_NAV");

        if (currentInput == INPUT_STANDARD) {
            switch (currentTab) {
            case TAB_STA:
                SetHelpText(3, "FEI_BTU");
                SetHelpText(5, "FEI_BAC");
                SetHelpText(8, "FEI_SCR");
                break;
            case TAB_MAP:
                SetHelpText(4, "FEI_R1B");
                SetHelpText(8, "FEI_SCR");
                SetHelpText(9, "FEI_ZOO");
                break;
            }
        }

        const float f = skyMenuOptions.Blend(CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds);
        selectedItemPoly.x1 = std::lerp(selectedItemPoly.x1, tempItemPoly.x1, f);
        selectedItemPoly.y1 = std::lerp(selectedItemPoly.y1, tempItemPoly.y1, f);
        selectedItemPoly.x2 = std::lerp(selectedItemPoly.x2, tempItemPoly.x2, f);
        selectedItemPoly.y2 = std::lerp(selectedItemPoly.y2, tempItemPoly.y2, f);
        selectedItemPoly.x3 = std::lerp(selectedItemPoly.x3, tempItemPoly.x3, f);
        selectedItemPoly.y3 = std::lerp(selectedItemPoly.y3, tempItemPoly.y3, f);
        selectedItemPoly.x4 = std::lerp(selectedItemPoly.x4, tempItemPoly.x4, f);
        selectedItemPoly.y4 = std::lerp(selectedItemPoly.y4, tempItemPoly.y4, f);

        currBackgroundPoly.x1 = std::lerp(currBackgroundPoly.x1, tempBackgroundPoly.x1, f);
        currBackgroundPoly.y1 = std::lerp(currBackgroundPoly.y1, tempBackgroundPoly.y1, f);
        currBackgroundPoly.x2 = std::lerp(currBackgroundPoly.x2, tempBackgroundPoly.x2, f);
        currBackgroundPoly.y2 = std::lerp(currBackgroundPoly.y2, tempBackgroundPoly.y2, f);
        currBackgroundPoly.x3 = std::lerp(currBackgroundPoly.x3, tempBackgroundPoly.x3, f);
        currBackgroundPoly.y3 = std::lerp(currBackgroundPoly.y3, tempBackgroundPoly.y3, f);
        currBackgroundPoly.x4 = std::lerp(currBackgroundPoly.x4, tempBackgroundPoly.x4, f);
        currBackgroundPoly.y4 = std::lerp(currBackgroundPoly.y4, tempBackgroundPoly.y4, f);
#elif GTASA
        // Left
        SetHelpText(0, "FE_HLPH");

        if (currentInput == INPUT_TAB && _this->m_bGameNotLoaded) {
        }
        else {
            // BACK is one logical native GTA action.
            //
            // PC mode:
            //   SkyUI renders Escape + BACK.
            //
            // Controller mode:
            //   GTA/GInput owns the physical controller glyph.
            //   ControlsSet decides Layout 1 vs Layout 2.
            //
            // Never encode controller layout into the helper key.
            SetHelpText(1, "FE_HLPE");
        }

        // Right
        SetHelpText(4, "FE_HLPG");

        // Game page: show the F1 ModLoader shortcut in the help legend.
        if (modLoader && _this->m_nCurrentMenuPage == MENUPAGE_NEW_GAME)
            SetHelpText(2, "SK_MODL");
        switch (_this->m_nCurrentMenuPage) {
        case MENUPAGE_MAP:
            if (currentInput == INPUT_STANDARD) {
                if (_this->n_nMenuSystemPanelId == -99) {
                    SetHelpText(0, "FE_HLPA");
                    SetHelpText(2, "FE_HLPB");
                    SetHelpText(3, "FE_HLPC"); // TARGET ON/OFF for both controller layouts

                    SetHelpText(4, "FE_HLPO");
                    SetHelpText(5, "FE_HLPT");
                }
                else {
                    SetHelpText(4, "FE_HLPI");
                    SetHelpText(5, "FE_HLPT");
                }
            }
            break;
        case MENUPAGE_GALLERY:
            if (currentInput == INPUT_STANDARD) {
                if (cameraPreviewActive && !galleryDeleteConfirmActive) {
                    // V1.9: no Delete, Skip, Scroll or Gallery helpers.
                    ClearHelpText();
                    ProcessGallery(_this);
                    break;
                }


                // SKYUI_GALLERY_FULLVIEW2_V206_HELPERS
                // Reuse the existing helper renderer and sprites, never custom icons.
                if (galleryFullView2 && !galleryDeleteConfirmActive && !cameraPreviewActive) {
                    SetHelpText(0, "SK_GDEL");   // DELETE: x360_back / PC Delete
                    SetHelpText(1, "FE_HLPE");  // BACK: Y or B / Esc
                    SetHelpText(2, numGalleryPhotos > 1 ? "SK_GSKB" : std::string());
                    SetHelpText(3, numGalleryPhotos > 1 ? "SK_GSKF" : std::string());
                    SetHelpText(4, numGalleryPhotos > 1 ? "SK_GSCR" : std::string());
                    SetHelpText(5, std::string());
                    ProcessGallery(_this);
                    break;
                }

                // SKYUI_GALLERY_DELETE_CONFIRM_V1
                SetHelpText(0, "FE_HLPH");  // SELECT: Enter / A / Cross
                SetHelpText(1, "FE_HLPE");  // BACK: Esc / controller-layout-aware
                if (galleryDeleteConfirmActive) {
                    SetHelpText(2, std::string());
                    SetHelpText(4, "SK_GUD"); // Up / Down chooses NO or YES
                    SetHelpText(5, std::string());
                }
                else {
                    SetHelpText(2, !galleryFullView ? "SK_GDEL" : std::string()); // V211: no DELETE on Full View 1
                    SetHelpText(4, numGalleryPhotos > 1
                        ? "FE_HLPF" : std::string());
                    SetHelpText(5,
                        skyMenuOptions.galleryHelperEnabled &&
                        (!skyMenuOptions.tileGallery || galleryFullView)
                            ? "FE_HLPW" : std::string());
                }
                ProcessGallery(_this);
            }
            else if (numGalleryPhotos <= 0) {
                SetHelpText(0, std::string());
            }
            break;
        }
#endif

        if (timeToWaitBeforeStateChange != -1 && timeToWaitBeforeStateChange < CTimer::m_snTimeInMillisecondsPauseMode) {
            switch (menuState) {
            case STATE_NONE:
                break;
            case STATE_OPENING: {
#if defined(GTA3) && !defined(LC01)
                if (menuOffsetX > 0.0f)
                    menuOffsetX = skyMenuOptions.reduceMotion ? 0.0f : std::max(0.0f, menuOffsetX - (CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds) * skyMenuOptions.animationSpeed);

                float alpha = (1.0f - (menuOffsetX / (DEFAULT_SCREEN_WIDTH)));
                alpha = std::max(alpha, 0.0f);
                menuAlpha = 255 * alpha;

                if (menuAlpha >= 255) {
                    menuAlpha = 255;
                    menuOffsetX = 0.0f;
                    ChangeState(STATE_IDLE);
                }
#else
                ChangeState(STATE_IDLE);
#endif
            } break;
            case STATE_CLOSING: {
#if defined(GTA3) && !defined(LC01)
                if (menuOffsetX < DEFAULT_SCREEN_WIDTH)
                    menuOffsetX = skyMenuOptions.reduceMotion ? DEFAULT_SCREEN_WIDTH : std::min(DEFAULT_SCREEN_WIDTH, menuOffsetX + (CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds) * skyMenuOptions.animationSpeed);

                float alpha = (1.0f - (menuOffsetX / (DEFAULT_SCREEN_WIDTH)));
                alpha = std::max(alpha, 0.0f);
                menuAlpha = 255 * alpha;

                if (menuAlpha <= 0) {
                    menuAlpha = 0;
                    menuOffsetX = DEFAULT_SCREEN_WIDTH;
                    ChangeState(STATE_NONE);
                    EscMenuCompletely(_this);
                }
#else
                ChangeState(STATE_NONE);
                EscMenuCompletely(_this);
#endif
            } break;
            case STATE_IDLE: {
                switch (currentInput) {
                case INPUT_TAB:
                    UpdateMouse(_this);
                    UpdateTab(_this);
                    break;
                case INPUT_STANDARD:
                    if (!GetCheckHoverForStandardInput(_this))
                        UpdateMouse(_this);
                    UpdateStandard(_this);
                    break;
                }
            } break;
            }
            timeToWaitBeforeStateChange = CTimer::m_snTimeInMillisecondsPauseMode;
        }

        if (currentInput == INPUT_STANDARD && GetCheckHoverForStandardInput(_this)) {
            bool enter = GetEnter() || (GetLMB() && _this->m_nHoverOption != 44);
            int32_t arrows = GetLeft() || GetWheelDown() ? -1 : GetRight() || GetWheelUp() ? 1 : 0;
            bool back = false;
            if (enter || arrows != 0) {
                uint8_t res = ProcessMenuOptions(_this, arrows, &back, enter);
                if (res && !enter) {
#if defined(GTA3) || defined(GTAVC)
                    DMAudio.PlayFrontEndSound(FE_SOUND_ENTER, 0);
#elif GTASA
                    AudioEngine.ReportFrontendAudioEvent(FE_SOUND_ENTER, 0.0f, 1.0f);
#endif
                }
            }

#ifdef GTA3
            if (_this->m_nCurrentMenuPage == MENUPAGE_STATS && GetCheckHoverForStandardInput(_this)) {
                if (GetLMBPressed())
                    statsScrollY -= _this->m_nMouseOldPosY - _this->m_nMousePosY;
                else {
                    if (GetUpPressed())
                        statsScrollY -= (CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds) * 0.1f;
                    else if (GetDownPressed())
                        statsScrollY += (CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds) * 0.1f;
                }

                for (int32_t i = 0; i < 2; i++) {
                    int32_t numRows = _this->CostructStatLine(99999);
                    float size = (20 * numRows);

                    if (statsScrollY > 280.0f)
                        statsScrollY = -size;

                    if (statsScrollY < -size)
                        statsScrollY = 280.0f;
                }
            }
#endif
        }
        else {
            if (_this->m_nCurrentMenuPage == MENUPAGE_STATS)
                statsScrollY -= (CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds) * 0.01f;
        }
        if (timeToVibrate != 0 && timeToVibrate < CTimer::m_snTimeInMillisecondsPauseMode) {
            timeToVibrate = 0;
            CPad::GetPad(0)->StopShaking(0);
        }

        previousTimeInMilliseconds = CTimer::m_snTimeInMillisecondsPauseMode;
    }

    static inline const plugin::char_t* ProcessMenuOptionsStrings(CMenuManager* _this, int32_t i) {
        const plugin::char_t* str = nullptr;
        int32_t action = aScreens[_this->m_nCurrentMenuPage].m_aEntries[i].m_nAction;

        currentEntryOnLoopHackyHacky = i;


        switch (action) {
            case MENUACTION_CONTROLLER_CONFIG:
                if (!SkyControllerSystemAvailable()) { str = textLoader.Get("SK_NOGI"); break; }
#ifdef GTASA
                str = plugin::FormatStatic("%s %d", textLoader.Get("FEC_SET"), prefsConfigSetup + 1);
#else
                str = plugin::FormatStatic(L"%ls %d", textLoader.Get("FEC_SET"), prefsConfigSetup + 1);
#endif
                break;
            case MENUACTION_CONTROLLER_DISPLAY:
                str = prefsDisplayOnFootInCar ? textLoader.Get("FEC_INC") : textLoader.Get("FEC_ONF");
                break;
            case MENUACTION_CONTROLLER_VIBRATION:
                if (!SkyControllerSystemAvailable()) { str = textLoader.Get("SK_NOGI"); break; }
                str = prefsVibration ? textLoader.Get("FEM_ON") : textLoader.Get("FEM_OFF");
                break;
#ifdef GTASA
            case MENUACTION_SKYUI_ASPECT:
                {
                    static std::string aspectLabel;
                    aspectLabel = menuSettings.ValueLabel(4);
                    str = aspectLabel.c_str();
                }
                break;
#endif
            case MENUACTION_CHANGELANG:
                switch (_this->m_nPrefsLanguage) {
                    case 1:
                        str = textLoader.Get("FEL_FRE");
                        break;
                    case 2:
                        str = textLoader.Get("FEL_GER");
                        break;
                    case 3:
                        str = textLoader.Get("FEL_ITA");
                        break;
                    case 4:
                        str = textLoader.Get("FEL_SPA");
                        break;
                    default:
                        str = textLoader.Get("FEL_ENG");
                        break;
                }
                break;
            default:
                if (auto out = menuOptionStringCallbacks.Invoke(action)) str = out;
                break;
        }

        return str;
    }

#ifdef GTAVC
    enum eCustomMenuScreen {
        MENUPAGE_DISPLAY_ADVANCED,
    };

    static inline CMenuScreen aNewScreens[] = {
        // MENUPAGE_DISPLAY_ADVANCED
        { "FEH_DIS", MENUPAGE_DISPLAY_SETTINGS, 9,
            MENUACTION_SCREENRES, "FED_RES", 0, MENUPAGE_DISPLAY_SETTINGS, 84, 103, 1,

            MENUACTION_SWITCH_DISPLAY_ADVANCED, "FEH_FIR", 0, MENUPAGE_DISPLAY_SETTINGS, 320, 160, 0,
        },
    };

    static inline std::unordered_map<uint32_t, CMenuScreen> previousScreens = {};
    static inline void SwitchCurrentScreenHack(CMenuManager* _this, uint32_t curr, uint32_t dest) {
        auto& currScreen = aScreens[curr];
        auto& destScreen = aNewScreens[dest];

        auto& prevScreen = previousScreens[curr];
        prevScreen = currScreen;
        currScreen = destScreen;

        SwitchMenuPage(_this, curr, true);
    }

    //static inline void RestoreScreenHack(CMenuManager* _this, uint32_t screen) {
        //auto& prevScreen = previousScreens[screen];
        //auto& currScreen = aScreens[prevScreen.page];
        //
        //currScreen = prevScreen.screen;
        //previousScreens.erase(screen);
        //
        //SwitchMenuPage(_this, screen, true);
    //}

    static inline void RestoreAllScreenHacks(CMenuManager* _this, bool switchPage) {
        int32_t entry = 0;
        for (auto& it : previousScreens) {
            auto& prevScreen = it.second;
            auto& currScreen = aScreens[it.first];

            if (_this->m_nCurrentMenuPage == it.first)
                entry = it.second.m_nParentEntry;

            currScreen = prevScreen;
        }
        previousScreens = {};

        if (switchPage) {
            SwitchMenuPage(_this, _this->m_nCurrentMenuPage, true);
            _this->m_nCurrentMenuEntry = entry;
        }
    }

    static inline bool IsCurrentScreenCustom(CMenuManager* _this) {
        auto prev = previousScreens.find(_this->m_nCurrentMenuPage);
        if (prev != previousScreens.end())
            return true;

        return false;
    }

#endif



    static inline uint8_t ProcessMenuOptions(CMenuManager* _this, int8_t arrows, bool* back, bool enter) {
        int32_t action = aScreens[_this->m_nCurrentMenuPage].m_aEntries[_this->m_nCurrentMenuEntry].m_nAction;
        switch (action) {
#ifdef GTASA
            case MENUACTION_SKYUI_ASPECT:
                if (arrows != 0) {
                    const int oldSelection = menuSettings.selection;

                    menuSettings.selection = 4;
                    menuSettings.Change(arrows);
                    menuSettings.selection = oldSelection;
                }
                return 1;

#endif
            case MENUACTION_CONTROLLER_CONFIG:
                if (!SkyControllerSystemAvailable()) return 1;
                {
                    int next =
                        (static_cast<int>(prefsConfigSetup) + 1) +
                        (arrows < 0 ? -1 : 1);

                    if (next < 1) next = 2;
                    if (next > 2) next = 1;
                    {
                        prefsConfigSetup = next - 1;

                        configLayout = 0;
                        SetFocus();

                        // Persist the selected controller layout.
                        SaveSettings();
                    }
                }
                return 1;
            case MENUACTION_CONTROLLER_DISPLAY:
                prefsDisplayOnFootInCar ^= true;
                return 1;
            case MENUACTION_CONTROLLER_VIBRATION:
                {
                    prefsVibration = !prefsVibration;


                    SetFocus();
                }
                return 1;
#ifdef GTAVC
            case MENUACTION_SWITCH_DISPLAY_ADVANCED:
                if (IsCurrentScreenCustom(_this))
                    RestoreAllScreenHacks(_this, true);
                else
                    SwitchCurrentScreenHack(_this, MENUPAGE_DISPLAY_SETTINGS, MENUPAGE_DISPLAY_ADVANCED);
                return 1;
#endif
            case MENUACTION_CHANGELANG:
                if (arrows < 0)
                    _this->m_nPrefsLanguage--;
                else
                    _this->m_nPrefsLanguage++;

                if (_this->m_nPrefsLanguage < 0)
                    _this->m_nPrefsLanguage = 4;

                if (_this->m_nPrefsLanguage > 4)
                    _this->m_nPrefsLanguage = 0;

#ifdef GTA3
                _this->m_bFrontEnd_ReloadObrTxtGxt = true;
                _this->InitialiseChangedLanguageSettings();
#elif GTASA
                // SKYUI_REFERENCE_LANGUAGE_STATE
                _this->m_nPrefsPrevLanguage = 0x9D;
                _this->m_bReinitLanguageSettings = true;
                pendingLanguageReinit = true;

                // Preserve existing private translations.
                UpdateText(_this);
                previousLanguage = _this->m_nPrefsLanguage;
#else
                _this->m_bFrontEnd_ReloadObrTxtGxt = true;
#endif
                SaveSettings();
                return 1;
            default:
                if (auto result = menuOptionCallbacks.Invoke(action, arrows, back, enter)) return result;
                break;
        }

        return 0;
    }

    static inline CRect Translate(CRect& rect) {
        rect.left += ScaleX(GetMenuOffsetX());
        rect.right += ScaleX(GetMenuOffsetX());

        float off = 0.0005f;
        rect.left += off;
        rect.top += off;
        rect.right -= off;
        rect.bottom -= off;

        return rect;
    }

#ifdef GTAVC
    static inline void Translate(CMenuPoly& pos) {
        pos.x1 += ScaleX(GetMenuOffsetX());
        pos.x2 += ScaleX(GetMenuOffsetX());
        pos.x3 += ScaleX(GetMenuOffsetX());
        pos.x4 += ScaleX(GetMenuOffsetX());
    }

    static inline void Scale(CMenuPoly& pos, float value) {
        pos.x1 -= ScaleX(value);
        pos.x2 += ScaleX(value);
        pos.x3 -= ScaleX(value);
        pos.x4 += ScaleX(value);

        pos.y1 -= ScaleY(value);
        pos.y2 -= ScaleY(value);
        pos.y3 += ScaleY(value);
        pos.y4 += ScaleY(value);
    }
#endif

    static inline void DrawRadioIcon(CMenuManager* _this, int8_t id, float x, float y, float scale) {
#ifdef GTA3
        if (id == 9)
            _this->m_aMenuSprites[MENUSPRITE_MP3LOGO].Draw(x, y, scale, scale, id == _this->m_nPrefsRadioStation ? CRGBA(255, 255, 255, GetAlpha()) : CRGBA(255, 255, 255, GetAlpha(55)));
        else {
            uint8_t sprite = FE_RADIO1;
            switch (id) {
            case 0:
                sprite = FE_RADIO1;
                break;
            case 1:
                sprite = FE_RADIO2;
                break;
            case 2:
                sprite = FE_RADIO5;
                break;
            case 3:
                sprite = FE_RADIO7;
                break;
            case 4:
                sprite = FE_RADIO8;
                break;
            case 5:
                sprite = FE_RADIO3;
                break;
            case 6:
                sprite = FE_RADIO4;
                break;
            case 7:
                sprite = FE_RADIO6;
                break;
            case 8:
                sprite = FE_RADIO9;
                break;
            }

            _this->m_aFrontEndSprites[sprite].Draw(x, y, scale, scale, id == _this->m_nPrefsRadioStation ? CRGBA(255, 255, 255, GetAlpha()) : CRGBA(100, 100, 100, GetAlpha(100)));
        }
#elif GTAVC
        _this->m_aMenuSprites[MENUSPRITE_WILDSTYLE + id].Draw(x, y, scale, scale, id == _this->m_nPrefsRadioStation ? CRGBA(255, 255, 255, GetAlpha()) : CRGBA(255, 255, 255, GetAlpha(55)));
#endif

        if (currentInput == INPUT_STANDARD && CheckHover(_this, x, x + scale, y, y + scale) == 2) {
            _this->m_nPrefsRadioStation = id;

#if defined(GTA3) || defined(GTAVC)
            DMAudio.PlayFrontEndTrack(_this->m_nPrefsRadioStation, 1);
#endif
        }
    }

    static inline void DrawSlider(CMenuManager*_this, float x, float y, float progress, int type = 0) {
#if defined(GTA3) && defined(LC01)
        float _x = (x - ScaleX(-24.0f));
        float _y = (y);
        float _w = ScaleX(8.0f);
        float _h = ScaleY(11.0f);
        float spacing = ScaleX(4.0f);
#else
        float _x = (x);
        float _y = (y);
        float _w = ScaleX(3.5f);
        float _h = ScaleY(1.0f);
        float spacing = _w;
#endif
        float off = ScaleY(2.0f);

        for (uint32_t i = 0; i < 16; i++) {
            float current = i / 16.0f + 1 / 32.0f;
            CSprite2d::DrawRect(CRect(_x + off, _y - _h + off, _x + _w + off, _y + off), CRGBA(0, 0, 0, GetAlpha()));

            CSprite2d::DrawRect(CRect(_x, _y - _h, _x + _w, _y), CRGBA(
#if defined(GTA3) && defined(LC01)
                HUD_COLOUR_LCS_GREY,
#else
                HUD_COLOUR_BLUEDARK,
#endif
                    GetAlpha()));

            const bool selected = (aScreens[_this->m_nCurrentMenuPage].m_aEntries[_this->m_nCurrentMenuEntry].m_nAction == type) && currentInput == INPUT_STANDARD;
            if (current < progress)
                CSprite2d::DrawRect(CRect(_x, _y - _h, _x + _w, _y),
#if defined(GTA3) && defined(LC01)
                   selected ? CRGBA(HUD_COLOUR_WHITE, GetAlpha()) : CRGBA(HUD_COLOUR_LCS_MENU, GetAlpha())
#else
                    CRGBA(HUD_COLOUR_BLUELIGHT, GetAlpha())
#endif
                   );

            if (selected && CheckHover(_this, CRect(_x - ScaleX(2.0f), _y - ScaleY(16.0f + 4), _x + _w + ScaleX(2.0f), _y + ScaleY(4.0f))) == 3) {
                const int max_steps = 16 + 1;
                int32_t steps = 0;
                bool lower = current < progress;
                if (lower) {
                    float difference = progress - current;
                    steps = static_cast<int32_t>(difference * max_steps);
                }
                else {
                    float difference = current - progress;
                    steps = static_cast<int32_t>(difference * max_steps);
                }

                int8_t delta = (lower) ? -1 : 1;
                for (int32_t step = 0; step < steps; ++step) {
                    _this->CheckSliderMovement(delta);
                }
            }

            _x += _w + spacing;

#if defined(GTA3) && defined(LC01)
#else
            _h += ScaleY(1.0f);
#endif
        }
    }

    static inline void SetHelpText(uint8_t id, std::string const& str) {
        if (id < helpTexts.size()) helpTexts[id] = str;
    }

    static inline void ClearHelpText() {
        helpTexts = {};
    }

#ifdef GTAVC
    static inline void DrawTrapezoidForHelpText() {
        CMenuPoly pos = {};
        CMenuPoly pos2 = {};

        pos.x1 = ScaleXKeepCentered(434.0f + GetMenuOffsetX());    pos.x2 = ScaleXKeepCentered(614.0f + GetMenuOffsetX());
        pos.y1 = ScaleY(332.0f);                pos.y2 = ScaleY(322.0f);

        pos.x3 = ScaleXKeepCentered(440.0f + GetMenuOffsetX());    pos.x4 = ScaleXKeepCentered(628.0f + GetMenuOffsetX());
        pos.y3 = ScaleY(394.0f);                pos.y4 = ScaleY(404.0f);

        Translate(pos);

        pos2 = pos;
        Scale(pos2, 4.0f);
        Draw2DPolygon(pos2.x1, pos2.y1, pos2.x2, pos2.y2, pos2.x3, pos2.y3, pos2.x4, pos2.y4, CRGBA(0, 0, 0, GetAlpha()));

        Draw2DPolygon(pos.x1, pos.y1, pos.x2, pos.y2, pos.x3, pos.y3, pos.x4, pos.y4, CRGBA(HUD_COLOUR_GREENLIGHT, GetAlpha()));
    }
#endif

    static inline void DrawHeader(CMenuManager* _this) {
        if (SettingsActive())
            return;
#ifdef GTA3
#ifdef LC01
        CFont::SetPropOn();
        CFont::SetBackgroundOff();
        CFont::SetCentreOff();
        CFont::SetRightJustifyOff();
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetDropShadowPosition(2);
        CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha()));
        CFont::SetColor(CRGBA(HUD_COLOUR_RED_LC01, GetAlpha()));
        CFont::SetFontStyle(2);
        CFont::SetScale(ScaleX(1.0f), ScaleY(1.8f));
        CFont::PrintString(ScaleX(26.0f + GetMenuOffsetX()), ScaleY(18.0f), UpperCase(textLoader.Get(tabs.at(currentTab).str)));
#else
        CFont::SetPropOn();
        CFont::SetBackgroundOff();
        CFont::SetCentreOff();
        CFont::SetRightJustifyOn();
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetDropShadowPosition(0);
        CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha()));
        CFont::SetColor(CRGBA(0, 0, 0, GetAlpha()));
        CFont::SetFontStyle(2);

        if (_this->m_nCurrentMenuPage == MENUPAGE_KEYBOARD_CONTROLS) {
            CFont::SetScale(ScaleX(0.8f), ScaleY(1.2f));
            CFont::PrintString(SCREEN_WIDTH - ScaleX(44.0f + GetMenuOffsetX()), ScaleY(DEFAULT_SCREEN_HEIGHT - 74.0f), UpperCase(textLoader.Get(tabs.at(currentTab).str)));
        }
        else {
            CFont::SetScale(ScaleX(0.8f), ScaleY(1.2f));
            CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 44.0f + GetMenuOffsetX()), ScaleY(DEFAULT_SCREEN_HEIGHT - 74.0f), UpperCase(textLoader.Get(tabs.at(currentTab).str)));
        }
#endif
#elif GTASA
        if (!(_this->m_nCurrentMenuPage == MENUPAGE_MAP &&
              currentInput == INPUT_STANDARD) &&
            (IsNativeDeletePage(_this) || IsNativeCameraSuccessPage(_this) || IsNativePhotoRemovedPage(_this) ||
             (KnownMenu(_this) && aScreens[_this->m_nCurrentMenuPage].m_ScreenName[0] != '\0'))) {
            CFont::SetProportional(true);
            #ifdef GTASA
        CFont::SetBackground(false, false);
#else
        CFont::SetBackground(false);
#endif
            CFont::SetOrientation(ALIGN_LEFT);
            CFont::SetWrapx(SCREEN_WIDTH);
            CFont::SetEdge(0); // SKYUI_V23_HEADER_EDGE_DISABLED
            CFont::SetDropShadowPosition(0);
            CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha()));
            // SKYUI_GALLERY_HEADER_MOVE_GAP_V55: keep the normal Gallery page title color.
            CFont::SetColor(CRGBA(172, 203, 241, GetAlpha()));
            CFont::SetFontStyle(FONT_GOTHIC);
            // Keep Gothic header proportions stable on ultrawide displays.
            CFont::SetScale(ScaleY(skyMenuOptions.headerLayout.scaleX),
                            ScaleY(skyMenuOptions.headerLayout.scaleY));
            const float headerX = ScaleX(skyMenuOptions.headerLayout.positionX);
            const float headerY = ScaleY(skyMenuOptions.headerLayout.positionY);
            // SKYUI_GALLERY_V57_HEADER: only the redefine page gets its own heading.
            // Gallery stays Gallery; Delete Photo remains inside its confirmation.
            const plugin::char_t* headerText =
                (IsNativeDeletePage(_this) || IsNativeCameraSuccessPage(_this) || IsNativePhotoRemovedPage(_this))
                    ? NativeDeletePageText("FEP_QUI")
                    : (_this->m_nCurrentMenuPage == MENUPAGE_REDEFINE_CONTROLS
                        ? "Redefine Controls"
                        : textLoader.Get(aScreens[_this->m_nCurrentMenuPage].m_ScreenName));

            // SKYUI_V25_HEADER_RENDER
            const auto& cfg = skyMenuOptions.headerLayout;
            const float thickness = cfg.outlineThickness;
            const float spacing = ScaleX(cfg.letterSpacing);

            auto printHeader = [&](float x, float y) {
                if (spacing == 0.0f && cfg.wordSpacing == 1.0f) {
                    CFont::PrintString(x, y, headerText);
                    return;
                }

                // Match SkyUI's existing per-character tracking technique.
                for (const unsigned char* p =
                         reinterpret_cast<const unsigned char*>(headerText);
                     *p; ++p) {
                    // SKYUI_GOTHIC_WORD_SPACING_V1
                // Advance explicitly for spaces in Gothic header tracking.
                if (*p == 0x20) {
                    x += ScaleY(12.0f * cfg.wordSpacing);
                    if (p[1] != 0)
                        x += ScaleX(cfg.letterSpacing);
                    continue;
                }

                plugin::char_t glyph[2] = {
                        static_cast<plugin::char_t>(*p), 0
                    };

                    CFont::PrintString(x, y, glyph);
                    x += CFont::GetStringWidth(glyph, false);

                    if (p[1] != 0)
                        x += spacing;
                }
            };

            if (!_this->m_bGameNotLoaded &&
                cfg.outlineEnabled && thickness > 0.0f) {
                CFont::SetColor(CRGBA(0, 0, 0, GetAlpha()));

                printHeader(headerX - thickness, headerY);
                printHeader(headerX + thickness, headerY);
                printHeader(headerX, headerY - thickness);
                printHeader(headerX, headerY + thickness);
            }

            CFont::SetColor(CRGBA(172, 203, 241, GetAlpha()));
            printHeader(headerX, headerY);
        }
#endif
    }

#ifdef GTASA
        // Global size for every custom SkyUI helper-button sprite.
    static constexpr float SKY_HELPER_SPRITE_SIZE = 16.4f;
static constexpr float SKY_HELPER_SPRITE_GAP = 2.0f;
static constexpr float SKY_HELPER_TEXT_GAP = 2.0f; // SKYUI_COMPACT_HELPER_ALIGNMENT_V1;
    static inline void DrawSkyHelperSprite(
        CSprite2d& sprite,
        float x,
        float y,
        float width,
        float height,
        const SkyMenuOptions::HelperPromptLayout& layout
    ) {
        // SKYUI_CONFIGURABLE_LAYOUT_V1: preserve +2 real px X baseline.
        sprite.Draw(
            x + 2.0f + ScaleX(layout.spriteOffsetX),
            y + ScaleY(layout.spriteOffsetY),
            width,
            height,
            CRGBA(255, 255, 255, GetAlpha(255)));
    }
#ifdef GTASA
    // SKYUI_DYNAMIC_NAV_HELPER_V1
    // Use vertical-only navigation for entered menu pages.
    static inline bool UseVerticalMoveHelper() {
        if (currentInput != INPUT_STANDARD)
            return false;
#ifdef GTASA
        if (IsNativeDeletePage(&FrontEndMenuManager)) return true;
#endif

        switch (FrontEndMenuManager.m_nCurrentMenuPage) {
            case MENUPAGE_NEW_GAME:
            case MENUPAGE_EXIT: // Quit Game confirmation
            case MENUPAGE_BRIEFS:
            case MENUPAGE_CHOOSE_LOAD_SLOT:
            case MENUPAGE_CHOOSE_DELETE_SLOT:
            case MENUPAGE_CHOOSE_SAVE_SLOT:
            case MENUPAGE_CONTROLLER_PC:

            case MENUPAGE_REDEFINE_CONTROLS:
            case MENUPAGE_KEYBOARD_CONTROLS:
                return true;

            default:
                return false;
        }
    }
#endif
    static inline bool DrawPcHelpPrompt(
        const std::string& key,
        float anchorX,
        float y,
        bool orientRight
    ) {
        // SKYUI_GALLERY_TOP_SAVE_PROMPT_V1
        // Move only FE_HLPW; leave all other helper prompts unchanged.
        if (key == "FE_HLPW" &&
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            currentInput == INPUT_STANDARD &&
            (!skyMenuOptions.tileGallery || galleryFullView)) {

            anchorX = std::max(
                ScaleX(20.0f),
                SCREEN_WIDTH * 0.5f - ScaleX(262.0f));

            // V5.8: position the entire save-photo glyph + label together.
            anchorX += ScaleX(galleryTopSaveX);
            y = ScaleY(100.0f + galleryTopSaveY);
            orientRight = false;
        }
        if (!pcbtnsAvailable || ShowControllerPrompts())
            return false;

        const int32_t* sprites = nullptr;
        int32_t spriteCount = 0;
        const char* label = nullptr;

        static const int32_t selectSprites[] = {
            PCBTN_ENTER, PCBTN_MOUSE_LEFT
        };

        static const int32_t backSprites[] = {
            PCBTN_ESCAPE
        };

        static const int32_t modLoaderSprites[] = {
            PCBTN_F1
        };
        static const int32_t gallerySaveSprites[] = { PCBTN_F5 };
        static const int32_t galleryDeleteKey[] = { PCBTN_DELETE };
        static const int32_t cameraSkipBackSprites[] = { PCBTN_PAGEUP };
        static const int32_t cameraSkipForwardSprites[] = { PCBTN_PAGEDOWN };

        static const int32_t deleteSprites[] = {
            PCBTN_ENTER, PCBTN_DELETE
        };

        static const int32_t horizontalSprites[] = {
            PCBTN_LEFT, PCBTN_RIGHT
        };

        static const int32_t moveSprites[] = {
            PCBTN_UP, PCBTN_DOWN, PCBTN_LEFT, PCBTN_RIGHT
        };
        static const int32_t verticalMoveSprites[] = {
            PCBTN_UP, PCBTN_DOWN
        };

        static const int32_t zoomSprites[] = {
            PCBTN_MOUSE_WHEEL
        };

        static const int32_t legendSprites[] = {
            PCBTN_L
        };

        static const int32_t markerSprites[] = {
            PCBTN_MOUSE_RIGHT
        };

        // PC Map Blip Menu uses the Spacebar texture (32).
        static const int32_t blipMenuSprites[] = {
            PCBTN_SPACE
        };

        if (key == "FE_HLPH" || key == "FEDS_SE") {
            sprites = selectSprites;
            spriteCount = 2;
            label = GetGtaHelperText(key);
        }
        else if (
            key == "FE_HLPE" ||
            key == "FEDSBAC" ||
            key == "FEDS_BA" ||
            key == "FE_HLPS" ||
            key == "FEDS_ST"
        ) {
            sprites = backSprites;
            spriteCount = 1;
            label = GetGtaHelperText(key);
        }
        else if (key == "FE_HLPW") {
            sprites = gallerySaveSprites;
            spriteCount = 1;
            label = FrontEndMenuManager.m_bPrefsSavePhotos
                ? "SAVE CAMERA PHOTOS ON"
                : "SAVE CAMERA PHOTOS OFF";
        }
        else if (key == "FE_HLPF" &&
                 currentInput == INPUT_STANDARD &&
                 FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY &&
                 numGalleryPhotos > 1) {
            // SKYUI_GALLERY_NAV_V31
            sprites = (!skyMenuOptions.tileGallery || galleryFullView) ? horizontalSprites : moveSprites;
            spriteCount = (!skyMenuOptions.tileGallery || galleryFullView) ? 2 : 4;
            label = "MOVE";
        }
        else if (key == "SK_GSKB") {
            sprites = cameraSkipBackSprites;
            spriteCount = 1;
            label = "SKIP BACK";
        }
        else if (key == "SK_GSKF") {
            sprites = cameraSkipForwardSprites;
            spriteCount = 1;
            label = "SKIP FORWARD";
        }
        else if (key == "SK_GSCR") {
            sprites = horizontalSprites;
            spriteCount = 2;
            label = "SCROLL";
        }
        else if (key == "SK_GDEL") {
            sprites = galleryDeleteKey;
            spriteCount = 1;
            label = "DELETE";
        }
        else if (key == "SK_GUD") {
            sprites = verticalMoveSprites;
            spriteCount = 2;
            label = "MOVE";
        }
        else if (key == "SK_MODL") {
            sprites = modLoaderSprites;
            spriteCount = 1;
            label = "MOD CONFIG";
        }

                else if (
            key == "FE_HLPG" ||
            key == "FE_HLPI" ||
            key == "FE_HLPO" ||
            key == "FEDS_AM"
        ) {
            // PC mode owns this helper.
            // Never fall through to GTA/GInput here.
            const bool verticalOnly = UseVerticalMoveHelper();
            sprites = verticalOnly ? verticalMoveSprites : moveSprites;
            spriteCount = verticalOnly ? 2 : 4;
            label = GetGtaHelperText(key);
        }
        else if (key == "FE_HLPA") {
            // Big Map: LEGEND ON/OFF.
            sprites = legendSprites;
            spriteCount = 1;
            label = GetGtaHelperText(key);
        }
        else if (key == "FE_HLPB") {
            sprites = zoomSprites;
            spriteCount = 1;
            label = GetGtaHelperText(key);
        }
        else if (key == "FE_HLPT") {
            sprites =
                FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP
                    ? blipMenuSprites
                    : markerSprites;
            spriteCount = 1;
            label = GetGtaHelperText(key);
        }
        else if (key == "FE_HLPC") {
            sprites = markerSprites;
            spriteCount = 1;
            label = GetGtaHelperText(key);
        }
        else if (key == "FE_HLPF") {
            sprites = horizontalSprites;
            spriteCount = 2;
            label = GetGtaHelperText(key);
        }
        else if (key == "FE_HLPM") {
            sprites = deleteSprites;
            spriteCount = 2;
            label = GetGtaHelperText(key);
        }
        else {
            return false;
        }

        const auto& layout =
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP
                ? skyMenuOptions.bigMapHelperLayout
                : skyMenuOptions.PromptLayout(key == "SK_MODL");
        const float iconWidth = ScaleY(SKY_HELPER_SPRITE_SIZE) * layout.spriteScaleX;
        const float iconHeight = ScaleY(SKY_HELPER_SPRITE_SIZE) * layout.spriteScaleY;
        // SKYUI_MAP_SCROLL_GAPS_V591: only the Map SCROLL helper gets extra spacing.
        // The helper's totalWidth already accounts for both updated gaps.
        const bool mapScrollHelp =
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP &&
            (key == "FE_HLPO" || key == "FE_HLPF");
                // SKYUI_PC_FOUR_DIRECTION_GAP_V1
        // Give existing four-sprite PC navigation helpers the Big Map gap.
        // Controller and two-sprite helpers retain their previous spacing.
        // SKYUI_PC_NAVIGATION_GAP_V2
        // Match Big Map spacing for both two- and four-direction PC helpers.
        // Restrict this to directional sprite arrays, not SELECT or other buttons.
        const bool pcFourDirectionHelp =
            !ShowControllerPrompts() &&
            sprites != nullptr &&
            (
                sprites == horizontalSprites ||
                sprites == verticalMoveSprites ||
                sprites == moveSprites
            );

        const float iconGap = ScaleX(layout.spriteGap +
            ((mapScrollHelp || pcFourDirectionHelp) ? 2.0f : 0.0f));
        // SKYUI_GALLERY_MOVE_TEXT_GAP_V55: visual gap between navigation icons and MOVE.
        const bool galleryMoveHelp =
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            (key == "FE_HLPF" || key == "SK_GUD" ||
             key == "SK_GDEL" ||
             key == "FE_HLPG" || key == "FE_HLPI");
        const float textGap = (mapScrollHelp ? ScaleX(5.0f) : 0.0f) + ScaleX(layout.spriteTextGap +
            ((galleryMoveHelp || (key == "FE_HLPW" && FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY)) ? 5.0f : 0.0f));

        CFont::SetScaleForCurrentlanguage(
            ScaleX(layout.textScaleX * skyMenuOptions.helpScale),
            ScaleY(layout.textScaleY * skyMenuOptions.helpScale));
        const bool galleryTopSaveLabel =
            key == "FE_HLPW" &&
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY;
        if (galleryTopSaveLabel) {
            CFont::SetFontStyle(FONT_MENU);
            CFont::SetScaleForCurrentlanguage(
                ScaleX(galleryTopTextScaleX), ScaleY(galleryTopTextScaleY));
        }


        CFont::SetColor(galleryTopSaveLabel
            ? CRGBA(galleryTopTextR, galleryTopTextG, galleryTopTextB, GetAlpha(255))
            : CRGBA(150, 150, 150, GetAlpha(255)));
const float labelWidth = CFont::GetStringWidth(label, true);

        const float iconsWidth =
            (iconWidth * spriteCount) +
            (iconGap * (spriteCount > 0 ? spriteCount - 1 : 0));

        const float totalWidth =
            iconsWidth + textGap + labelWidth;

        float drawX = orientRight
            ? anchorX - totalWidth
            : anchorX;

        const float iconY = y + ScaleY(1.5f);

        for (int32_t n = 0; n < spriteCount; ++n) {
            DrawSkyHelperSprite(pcbtnsSprites[sprites[n]], drawX, iconY, iconWidth, iconHeight, layout);

            drawX += iconWidth;

            if (n + 1 < spriteCount)
                drawX += iconGap;
        }

        drawX += textGap;
        // SKYUI_GALLERY_V581_SAVE_LABEL: no outline/shadow on save-photo text.
        if (galleryTopSaveLabel) {
            CFont::SetEdge(0);
            CFont::SetDropShadowPosition(0);
        }
        CFont::PrintString(drawX, y, label);
        if (galleryTopSaveLabel) {
            CFont::SetDropShadowPosition(1); // restore help-text shadow for other rows
        }

        return true;
    }
#endif

    static inline int32_t GetLiveControllerLayout() {
        return prefsConfigSetup == PAD_IV_CONTROLS_MODE ? 2 : 1;
    }

    // TEMP DIAGNOSTIC: helper-sprite routing only.


    static inline bool IsLayout1BackHelper(
        const std::string& key
    ) {
        return
            key == "FE_HLPE" ||
            key == "FEDS_BA" ||
            key == "FEDSBAC";
    }

    static inline bool ShouldDrawControllerHelpPrompt(
    const std::string& key,
    bool controllerMode
) {
    if (!controllerMode)
        return false;

    // SkyUI now owns the complete controller helper legend.
    //
    // Every helper listed here is resolved by
    // DrawControllerHelpPrompt() and rendered through
    // DrawSkyHelperSprite(), so all controller glyphs use the
    // same global helper sprite sizing/scaling system.
    //
    // GInput is optional and is no longer required to inject
    // native ~...~ glyphs for these menu helpers.

    return
        key == "FE_HLPH" ||   // Select
        key == "FE_HLPE" ||   // Back
        key == "FEDS_SE" ||   // Select alias
        key == "FEDS_BA" ||   // Back alias
        key == "FEDSBAC" ||   // Back alias

        key == "FE_HLPG" ||   // Move
        key == "FE_HLPI" ||   // Move
        key == "FEDS_AM" ||   // Move alias

        key == "FE_HLPA" ||   // Legend on/off
        key == "FE_HLPB" ||   // Zoom in/out
        key == "FE_HLPC" ||   // Target on/off
        key == "FE_HLPO" ||   // Scroll
        key == "FE_HLPT" ||   // Blip menu
        key == "FE_HLPF" ||   // Gallery scroll
        key == "FE_HLPM" ||   // Delete
        key == "SK_GDEL" ||   // Gallery dedicated delete
        key == "SK_GSKB" ||  // Camera SKIP BACK
        key == "SK_GSKF" ||  // Camera SKIP FORWARD
        key == "SK_GSCR" ||  // Full View 2 SCROLL
        key == "SK_GUD" ||    // Gallery confirmation Up/Down

        key == "FE_HLPW" ||   // Save photo
        key == "SK_MODL";     // ModLoader helper
}

    static inline bool DrawControllerHelpPrompt(
        const std::string& key,
        float anchorX,
        float y,
        bool orientRight
    ) {
        // SKYUI_GALLERY_TOP_SAVE_PROMPT_V1
        // Move only FE_HLPW; leave all other helper prompts unchanged.
        if (key == "FE_HLPW" &&
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            currentInput == INPUT_STANDARD &&
            (!skyMenuOptions.tileGallery || galleryFullView)) {

            anchorX = std::max(
                ScaleX(20.0f),
                SCREEN_WIDTH * 0.5f - ScaleX(262.0f));

            // V5.8: position the entire save-photo glyph + label together.
            anchorX += ScaleX(galleryTopSaveX);
            y = ScaleY(100.0f + galleryTopSaveY);
            orientRight = false;
        }
        /*
         * SKYUI CONTROLLER HELPER RENDERER
         *
         * Controller family:
         *     controllerPlayStationButtons
         *
         * Controller layout:
         *     GetLiveControllerLayout()
         *
         * All glyph geometry passes through:
         *     SKY_HELPER_SPRITE_SIZE
         *     SKY_HELPER_SPRITE_GAP
         *     SKY_HELPER_TEXT_GAP
         */

        const bool forcedControllerNavigation =
            skyMenuOptions.promptMode == 2 &&
            (
                key == "FE_HLPG" ||
                key == "FE_HLPI" ||
                key == "FE_HLPO" ||
                key == "FEDS_AM"
            );

        if (!forcedControllerNavigation && !ShowControllerPrompts())
            return false;

        auto& sprites =
            controllerPlayStationButtons
                ? ps3btnsSprites
                : x360btnsSprites;

        const bool available =
            controllerPlayStationButtons
                ? ps3btnsAvailable
                : x360btnsAvailable;

        if (!available && key != "SK_GDEL")
            return false;

        const int32_t layout = GetLiveControllerLayout();

        const int32_t* helperSprites = nullptr;
        int32_t spriteCount = 0;
        const char* label = nullptr;
        CSprite2d* standaloneHelperSprite = nullptr;

        static const int32_t moveSprites[] = {
            CTRBTN_UP, CTRBTN_DOWN, CTRBTN_LEFT, CTRBTN_RIGHT
        };
        static const int32_t verticalMoveSprites[] = {
            CTRBTN_UP, CTRBTN_DOWN
        };

        static const int32_t horizontalSprites[] = {
            CTRBTN_LEFT,
            CTRBTN_RIGHT
        };

                // SKYUI_MAP_SCROLL_FOUR_ARROWS_V59: separate left/up/down/right map scroll glyphs.
        static const int32_t scrollSprites[] = {
            CTRBTN_UP, CTRBTN_DOWN, CTRBTN_LEFT, CTRBTN_RIGHT
        };

        static const int32_t zoomSprites[] = {
            CTRBTN_L2,
            CTRBTN_R2
        };

        static const int32_t legendSprites[] = {
            CTRBTN_A
        };

        static const int32_t modConfigSprites[] = {
            CTRBTN_L1
        };

        static const int32_t selectSprites[] = {
            CTRBTN_A
        };

        /*
         * MAP TARGET ON/OFF
         *
         * Controls Set 1 -> X / Square
         * Controls Set 2 -> B / Circle
         */
        static const int32_t mapTargetLayout1Sprites[] = {
            CTRBTN_X
        };

        static const int32_t mapTargetLayout2Sprites[] = {
            CTRBTN_B
        };

        /*
         * MAP BLIP MENU
         *
         * Both control sets -> RB / R1
         */
        static const int32_t mapBlipMenuSprites[] = {
            CTRBTN_R1
        };

        static const int32_t backLayout1Sprites[] = {
            CTRBTN_Y
        };

        static const int32_t backLayout2Sprites[] = {
            CTRBTN_B
        };
        static const int32_t savePhotoSprites[] = {
            CTRBTN_X
        };

        static const int32_t controllerDeleteSprites[] = {
            CTRBTN_A
        };
        static const int32_t cameraSkipBackSprites[] = { CTRBTN_L1 };
        static const int32_t cameraSkipForwardSprites[] = { CTRBTN_R1 };

        /*
         * MOVE / NAVIGATION
         */
        if (
            key == "FE_HLPG" ||
            key == "FE_HLPI" ||
            key == "FEDS_AM"
        ) {
            const bool verticalOnly = UseVerticalMoveHelper();
            helperSprites = verticalOnly ? verticalMoveSprites : moveSprites;
            spriteCount = verticalOnly ? 2 : 4;
            label = GetGtaHelperText(key);
        }

        /*
         * SCROLL
         */
        else if (key == "SK_GDEL") {
            if (!skyFrontendTxdAvailable)
                return false;
            standaloneHelperSprite = &skyPs3SelectSprite; // x360_back
            spriteCount = 1;
            label = "DELETE";
        }
        else if (key == "SK_GUD") {
            helperSprites = verticalMoveSprites;
            spriteCount = 2;
            label = "MOVE";
        }
        else if (key == "SK_GSKB") {
            helperSprites = cameraSkipBackSprites;
            spriteCount = 1;
            label = "SKIP BACK";
        }
        else if (key == "SK_GSKF") {
            helperSprites = cameraSkipForwardSprites;
            spriteCount = 1;
            label = "SKIP FORWARD";
        }
        else if (key == "SK_GSCR") {
            static const int32_t galleryScrollSprite[] = { CTRBTN_DLR };
            helperSprites = galleryScrollSprite;
            spriteCount = 1;
            label = "SCROLL";
        }
        else if (key == "FE_HLPO") {
            helperSprites = scrollSprites;
            spriteCount = 4;
            label = GetGtaHelperText(key);
        }
        else if (key == "FE_HLPF") {
            // SKYUI_GALLERY_NAV_V31
            const bool galleryBrowse =
                currentInput == INPUT_STANDARD &&
                FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY &&
                numGalleryPhotos > 1;

            helperSprites = galleryBrowse
                ? ((!skyMenuOptions.tileGallery || galleryFullView) ? horizontalSprites : moveSprites)
                : scrollSprites;

            spriteCount = galleryBrowse
                ? ((!skyMenuOptions.tileGallery || galleryFullView) ? 2 : 4)
                : 4;

            label = galleryBrowse ? "MOVE" : GetGtaHelperText(key);
        }

        /*
         * SELECT
         */
        else if (
            key == "FE_HLPH" ||
            key == "FEDS_SE"
        ) {
            helperSprites = selectSprites;
            spriteCount = 1;
            label = GetGtaHelperText("FE_HLPH");
        }

        /*
         * BACK
         *
         * Layout 1 -> Y / Triangle
         * Layout 2 -> B / Circle
         */
        else if (
            key == "FE_HLPE" ||
            key == "FEDS_BA" ||
            key == "FEDSBAC" ||
            key == "FE_HLPS" ||
            key == "FEDS_ST"
        ) {
            if (layout == 2) {
                helperSprites = backLayout2Sprites;
            }
            else {
                helperSprites = backLayout1Sprites;
            }

            spriteCount = 1;
            label = GetGtaHelperText("FE_HLPE");
        }

                /*
         * SAVE CAMERA PHOTOS
         *
         * Xbox        -> X
         * PlayStation -> Square
         */
        else if (key == "FE_HLPW") {
            helperSprites = savePhotoSprites;
            spriteCount = 1;
            label = FrontEndMenuManager.m_bPrefsSavePhotos ? "SAVE CAMERA PHOTOS ON" : "SAVE CAMERA PHOTOS OFF";
        }

        /*
         * GALLERY DELETE
         *
         * ProcessGallery() uses GetEnter().
         * Controller GetEnter() is ButtonCross.
         *
         * Xbox        -> A
         * PlayStation -> Cross
         */
        else if (key == "FE_HLPM") {
            helperSprites = controllerDeleteSprites;
            spriteCount = 1;
            label = GetGtaHelperText(key);
        }
/*
         * LEGEND ON/OFF
         */
        else if (key == "FE_HLPA") {
            if (!skyFrontendTxdAvailable)
                return false;

            standaloneHelperSprite = &skyPs3SelectSprite;
            spriteCount = 1;
            label = GetGtaHelperText(key);
        }

        /*
         * ZOOM IN/OUT
         */
        else if (key == "FE_HLPB") {
            helperSprites = zoomSprites;
            spriteCount = 2;
            label = GetGtaHelperText(key);
        }

        /*
         * MAP TARGET ON/OFF
         */
        else if (key == "FE_HLPC") {
            helperSprites =
                (layout == 2)
                    ? mapTargetLayout1Sprites
                    : mapTargetLayout2Sprites;
            spriteCount = 1;
            label = GetGtaHelperText(key);
        }

        /*
         * MAP BLIP MENU
         */
        else if (key == "FE_HLPT") {
            helperSprites = mapBlipMenuSprites;
            spriteCount = 1;
            label = GetGtaHelperText(key);
        }

        /*
         * MOD CONFIG
         */
        else if (key == "SK_MODL") {
            helperSprites = modConfigSprites;
            spriteCount = 1;
            label = "MOD CONFIG";
        }

        /*
         * Unknown/unverified controller action.
         *
         * Leave it on the native path until its physical mapping
         * is verified instead of inventing a button assignment.
         */
        else {
            return false;
        }

        if ((!helperSprites && !standaloneHelperSprite) || spriteCount <= 0 || !label)
            return false;

        // SkyUI owns the controller sprite; remove native glyph tokens.
        std::string skyCleanHelperLabel(label);

        for (size_t pos = 0; pos < skyCleanHelperLabel.size();) {
            if (skyCleanHelperLabel[pos] == '~') {
                const size_t close = skyCleanHelperLabel.find('~', pos + 1);
                if (close != std::string::npos) {
                    skyCleanHelperLabel.erase(pos, close - pos + 1);
                    continue;
                }
            }
            ++pos;
        }

        label = skyCleanHelperLabel.c_str();

        const auto& promptLayout =
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP
                ? skyMenuOptions.bigMapHelperLayout
                : skyMenuOptions.PromptLayout(key == "SK_MODL");
        const float iconWidth = ScaleY(SKY_HELPER_SPRITE_SIZE) * promptLayout.spriteScaleX;
        const float iconHeight = ScaleY(SKY_HELPER_SPRITE_SIZE) * promptLayout.spriteScaleY;
        // SKYUI_MAP_SCROLL_GAPS_V591: only the Map SCROLL helper gets extra spacing.
        // The helper's totalWidth already accounts for both updated gaps.
        const bool mapScrollHelp =
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP &&
            (key == "FE_HLPO" || key == "FE_HLPF");
        const float iconGap = ScaleX(promptLayout.spriteGap +
            (mapScrollHelp ? 2.0f : 0.0f));
        // Match the PC MOVE helper gap for both Xbox and PlayStation layouts.
        const bool galleryMoveHelp =
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            (key == "FE_HLPF" || key == "SK_GUD" ||
             key == "SK_GDEL" ||
             key == "FE_HLPG" || key == "FE_HLPI");
        const float textGap = (mapScrollHelp ? ScaleX(5.0f) : 0.0f) + ScaleX(promptLayout.spriteTextGap +
            ((galleryMoveHelp || (key == "FE_HLPW" && FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY)) ? 5.0f : 0.0f));

        CFont::SetScaleForCurrentlanguage(
            ScaleX(promptLayout.textScaleX * skyMenuOptions.helpScale),
            ScaleY(promptLayout.textScaleY * skyMenuOptions.helpScale));
        const bool galleryTopSaveLabel =
            key == "FE_HLPW" &&
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY;
        if (galleryTopSaveLabel) {
            CFont::SetFontStyle(FONT_MENU);
            CFont::SetScaleForCurrentlanguage(
                ScaleX(galleryTopTextScaleX), ScaleY(galleryTopTextScaleY));
        }

        const float labelWidth =
            CFont::GetStringWidth(label, true);

        const float iconsWidth =
            iconWidth * static_cast<float>(spriteCount) +
            iconGap * static_cast<float>(spriteCount - 1);

        const float totalWidth =
            iconsWidth +
            textGap +
            labelWidth;

        float drawX =
            orientRight
                ? anchorX - totalWidth
                : anchorX;

        const float iconY = y + ScaleY(1.5f);

        for (int32_t i = 0; i < spriteCount; ++i) {
            if (standaloneHelperSprite) {
                DrawSkyHelperSprite(
                    *standaloneHelperSprite,
                    drawX,
                    iconY,
                    iconWidth,
                    iconHeight,
                    promptLayout);
            }
            else {
                const int32_t sprite = helperSprites[i];

                if (
                    sprite < 0 ||
                    sprite >= NUM_CONTROLLER_BTNS
                ) {
                    return false;
                }

                DrawSkyHelperSprite(
                    sprites[sprite],
                    drawX,
                    iconY,
                    iconWidth,
                    iconHeight,
                    promptLayout);
            }

            drawX += iconWidth;

            if (i + 1 < spriteCount)
                drawX += iconGap;
        }

        drawX += textGap;

        CFont::SetColor(galleryTopSaveLabel
            ? CRGBA(galleryTopTextR, galleryTopTextG, galleryTopTextB, GetAlpha(255))
            : CRGBA(150, 150, 150, GetAlpha(255)));

        // SKYUI_GALLERY_V581_SAVE_LABEL: no outline/shadow on save-photo text.
        if (galleryTopSaveLabel) {
            CFont::SetEdge(0);
            CFont::SetDropShadowPosition(0);
        }
        CFont::PrintString(
            drawX,
            y,
            label);
        if (galleryTopSaveLabel) {
            CFont::SetDropShadowPosition(1); // restore help-text shadow for other rows
        }

        return true;
    }

static inline void DrawHelpText(CMenuManager* _this) {
        CFont::SetAlphaFade(255.0f);
#ifdef GTASA
        CFont::SetEdge(0);
#endif
        float spacing = 16.0f;

#ifdef GTAVC
        DrawTrapezoidForHelpText();
#endif
#if defined (GTA3) || defined(GTAVC)
        CFont::SetPropOn();
        CFont::SetBackgroundOff();
        CFont::SetCentreOff();
        CFont::SetRightJustifyOff();
        CFont::SetJustifyOff();
        CFont::SetSlant(0.0f);
#elif GTASA
        CFont::SetProportional(true);
        #ifdef GTASA
        CFont::SetBackground(false, false);
#else
        CFont::SetBackground(false);
#endif
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetJustify(false);
        CFont::SetSlant(0.0f);
#endif
        CFont::SetWrapx(SCREEN_WIDTH * 2);
        CFont::SetRightJustifyWrap(0.0f);
        CFont::SetDropShadowPosition(0);

#if defined(GTA3) && !defined(LC01)
        CFont::SetScale(ScaleX(0.38f * skyMenuOptions.helpScale), ScaleY(0.64f * skyMenuOptions.helpScale));
        CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha()));

        CFont::SetColor(CRGBA(0, 0, 0, GetAlpha()));
        CFont::SetFontStyle(0);

        float startx = ScaleXKeepCentered(50.0f + GetMenuOffsetX());
        float starty = ScaleY(DEFAULT_SCREEN_HEIGHT - 94.0f);
#elif defined(GTA3) && defined(LC01)
        CFont::SetDropShadowPosition(0);
        CFont::SetScale(ScaleX(0.4f * skyMenuOptions.helpScale), ScaleY(0.9f * skyMenuOptions.helpScale));

        CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha(255)));
        CFont::SetColor(CRGBA(HUD_COLOUR_WHITE, GetAlpha(255)));
        CFont::SetFontStyle(0);

        float startx = ScaleX(26.0f + GetMenuOffsetX());
        float starty = ScaleY(DEFAULT_SCREEN_HEIGHT - 74.0f);
        spacing += 8.0f;
#elif GTAVC
        CFont::SetScale(ScaleX(0.40f * skyMenuOptions.helpScale), ScaleY(0.78f * skyMenuOptions.helpScale));
        CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha(255)));
        CFont::SetColor(CRGBA(0, 0, 0, GetAlpha(255)));
        CFont::SetFontStyle(1);

        float startx = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 96.0f + GetMenuOffsetX());
        float starty = ScaleY(DEFAULT_SCREEN_HEIGHT - 148.0f);

        CFont::SetRightJustifyOn();
#elif GTASA
        CFont::SetDropShadowPosition(1);
        CFont::SetScale(ScaleX(0.35f * skyMenuOptions.helpScale), ScaleY(0.95f * skyMenuOptions.helpScale));
        CFont::SetScaleForCurrentlanguage(ScaleX(0.35f * skyMenuOptions.helpScale), ScaleY(0.95f * skyMenuOptions.helpScale));

        CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha(255)));
        CFont::SetColor(CRGBA(150, 150, 150, GetAlpha(255)));
        CFont::SetFontStyle(FONT_MENU);

        // PS2 reference: help flanks the centered tabs, rather than sitting below them.
        float startx = ScaleX(32.0f);
        float starty = ScaleY(410.0f);
        spacing = skyMenuOptions.helperRowSpacing;
#endif
        float x = startx;
        float y = starty;

#if GTAVC
        if (!helpTexts[4].empty())
            spacing = 12.0f;
#endif

        CFont::SetOrientation(ALIGN_LEFT);

        uint32_t i = 0;
        #ifdef GTAVC
        bool orientRight = true; // Input column ends before the action column starts.
#else
        bool orientRight = false;
#endif
        for (auto& it : helpTexts) {
#ifdef GTASA
            if (i >= 6) break;

            // SKYUI_MODCONFIG_TRANSITION_FIX_V2
            // MOD CONFIG belongs exclusively to the GAME tab.
            // Prevent stale help text from rendering during tab exits.
            if (it == "SK_MODL" &&
                (currentTab != TAB_SAV ||
                 _this->m_nCurrentMenuPage != MENUPAGE_NEW_GAME)) {
                ++i;
                continue;
            }
            // SKYUI_MAP_HELPER_3_COLUMN_LAYOUT
            if (_this->m_nCurrentMenuPage == MENUPAGE_MAP &&
                currentInput == INPUT_STANDARD) {
                // Original SkyUI 1.3 grouping:
                // Left:   Legend / Back
                // Center: Zoom / Target
                // Right:  Scroll / Blip Menu

                static constexpr int mapColumns[] = {0, 0, 1, 1, 2, 2};
                static constexpr int mapRows[] = {0, 1, 0, 1, 0, 1};

                const int column = mapColumns[i];

                // SKYUI_BIG_MAP_HELPER_CONFIG_V1
                const float leftX = ScaleX(skyMenuOptions.bigMapLeftX);
                const float centerX = ScaleX(skyMenuOptions.bigMapMiddleX);
                const float rightX =
                    SCREEN_WIDTH - ScaleX(skyMenuOptions.bigMapRightMargin);

                orientRight = column == 2;

                x = column == 0 ? leftX :
                    column == 1 ? centerX : rightX;

                const float columnOffsetX =
                    column == 0 ? skyMenuOptions.bigMapLeftOffsetX :
                    column == 1 ? skyMenuOptions.bigMapMiddleOffsetX :
                                  skyMenuOptions.bigMapRightOffsetX;

                const float columnOffsetY =
                    column == 0 ? skyMenuOptions.bigMapLeftOffsetY :
                    column == 1 ? skyMenuOptions.bigMapMiddleOffsetY :
                                  skyMenuOptions.bigMapRightOffsetY;

                x += ScaleX(columnOffsetX);

                y = ScaleY(
                    skyMenuOptions.bigMapStartY +
                    skyMenuOptions.bigMapRowSpacing * mapRows[i] +
                    columnOffsetY
                );
            }
            else if (_this->m_nCurrentMenuPage == MENUPAGE_GALLERY &&
                     galleryFullView2 && currentInput == INPUT_STANDARD) {
                // SKYUI_GALLERY_FULLVIEW2_V206_COLUMNS: left 0/1, center 2/3, right 4.
                const bool middle = i == 2 || i == 3;
                orientRight = i == 4;
                x = middle ? SCREEN_WIDTH * 0.5f - ScaleX(78.0f) :
                    orientRight ? SCREEN_WIDTH - ScaleX(skyMenuOptions.helperRightMargin) :
                    ScaleX(skyMenuOptions.helperLeftX);
                y = ScaleY(skyMenuOptions.helperStartY +
                    (spacing + fullView2RowSpacing) * ((i == 1 || i == 3) ? 1.0f : 0.0f));
                // V210: adjust complete helper groups without altering sprites/fonts.
                if (middle) {
                    x += ScaleX(fullView2CenterX);
                    y += ScaleY(fullView2CenterY);
                } else if (orientRight) {
                    x += ScaleX(fullView2RightX);
                    y += ScaleY(fullView2RightY);
                } else {
                    x += ScaleX(fullView2LeftX);
                    y += ScaleY(fullView2LeftY);
                }
            }
            else {
                // Preserve original layout on every other page.
                static constexpr int helpRows[] = {0, 1, 2, 2, 0, 1};

                // SKYUI_CONFIGURABLE_LAYOUT_V1: preserve the calibrated
                // normal-menu anchors (41.5, right margin 32, row 404).
                orientRight = i >= 3;
                x = orientRight
                    ? SCREEN_WIDTH - ScaleX(skyMenuOptions.helperRightMargin)
                    : ScaleX(skyMenuOptions.helperLeftX);
                y = ScaleY(skyMenuOptions.helperStartY + spacing * helpRows[i]);
                // SKYUI_MODLOADER_PROMPT_RIGHT_V1
                // Move icon and label together.
                // Restrict this adjustment to GAME > MOD CONFIG.
                if (skyMenuOptions.modloaderPromptRight &&
                    _this->m_nCurrentMenuPage == MENUPAGE_NEW_GAME &&
                    it == "SK_MODL") {

                    orientRight = true;
                    x = SCREEN_WIDTH - ScaleX(skyMenuOptions.helperRightMargin);
                }
            }
            // Offset the complete sprite + string group together.
            const auto& promptLayout =
                _this->m_nCurrentMenuPage == MENUPAGE_MAP
                    ? skyMenuOptions.bigMapHelperLayout
                    : skyMenuOptions.PromptLayout(it == "SK_MODL");
            // SKYUI_CONTROLS_HELPER_STAGE1_V1: group offsets, not other menus.
            if (_this->m_nCurrentMenuPage == MENUPAGE_KEYBOARD_CONTROLS &&
                currentInput == INPUT_STANDARD) {
                const bool rightColumn = i >= 3;
                x += ScaleX(rightColumn ? skyMenuOptions.controlsHelperRightOffsetX
                                        : skyMenuOptions.controlsHelperLeftOffsetX);
                y += ScaleY(rightColumn ? skyMenuOptions.controlsHelperRightOffsetY
                                        : skyMenuOptions.controlsHelperLeftOffsetY);
                if (i == 1)
                    y += ScaleY(skyMenuOptions.controlsHelperRowSpacing - skyMenuOptions.helperRowSpacing);
            }
            x += ScaleX(promptLayout.offsetX);
            y += ScaleY(promptLayout.offsetY);
            // SKYUI_GALLERY_HELPER_CONFIG_V35: shift sprite and label together.
            if (_this->m_nCurrentMenuPage == MENUPAGE_GALLERY &&
                it == "FE_HLPW") {
                x += ScaleX(skyMenuOptions.galleryHelperOffsetX);
                y += ScaleY(skyMenuOptions.galleryHelperOffsetY);
            }
#endif
            if (!it.empty()) {
                #ifdef GTASA
                const bool navigationHelper =
                    it == "FE_HLPG" ||
                    it == "FE_HLPI" ||
                    it == "FE_HLPO" ||
                    it == "FEDS_AM";

                // Map helpers follow the selected prompt mode.
                // PC: keyboard/mouse sprites only.
                // Controller: correct sprites for layout 1 or 2.
                const bool controllerMode =
                    (_this->m_nCurrentMenuPage == MENUPAGE_MAP)
                        ? ShowControllerNavigationPrompts()
                        : (navigationHelper
                            ? ShowControllerNavigationPrompts()
                            : ShowControllerPrompts());

                const bool promptDrawn =
                    controllerMode
                        ? (
                            ShouldDrawControllerHelpPrompt(it, true)
                                ? DrawControllerHelpPrompt(
                                    it,
                                    x,
                                    y,
                                    orientRight)
                                : false
                        )
                        : DrawPcHelpPrompt(
                            it,
                            x,
                            y,
                            orientRight);

#ifdef GTASA
                auto str = GetGtaHelperText(it);
#else
                auto str = GetHelpPrompt(it);
#endif
                #else
                auto str = GetHelpPrompt(it);
                #endif
                #ifdef GTAVC
                CFont::SetScale(ScaleX(0.40f * skyMenuOptions.helpScale), ScaleY(0.78f * skyMenuOptions.helpScale));
                const float columnWidth = ScaleX(orientRight ? 96.0f : 62.0f);
                const float naturalWidth = CFont::GetStringWidth(str, true);
                if (naturalWidth > columnWidth)
                    CFont::SetScale(ScaleX(0.40f * skyMenuOptions.helpScale) * columnWidth / naturalWidth, ScaleY(0.78f * skyMenuOptions.helpScale));
#elif defined(GTASA)
                CFont::SetScaleForCurrentlanguage(
                    ScaleX(promptLayout.textScaleX * skyMenuOptions.helpScale),
                    ScaleY(promptLayout.textScaleY * skyMenuOptions.helpScale));
                const float columnWidth = ScaleX(110.0f);
                const float naturalWidth = CFont::GetStringWidth(str, true);
                if (naturalWidth > columnWidth)
                    CFont::SetScaleForCurrentlanguage(
                        ScaleX(promptLayout.textScaleX * skyMenuOptions.helpScale) * columnWidth / naturalWidth,
                        ScaleY(promptLayout.textScaleY * skyMenuOptions.helpScale));
#endif
                float offset = 0.0f;
                if (orientRight) {
                    offset = CFont::GetStringWidth(str, true);
                }

#ifdef GTASA
                // SKYUI_MODCONFIG_INI_AND_FLICKER_FIX_V1
                // Never let the native text path duplicate MOD CONFIG.
                if (!promptDrawn && it != "SK_MODL")
                    CFont::PrintString(x - offset, y, str);
#else
                CFont::PrintString(x - offset, y, str);
#endif
            }

#ifdef GTASA
            // Display-page SkyUI shortcut: third row of the right help column.
            if (i == 5 && _this->m_nCurrentMenuPage == MENUPAGE_DISPLAY_SETTINGS) {
                const char* skyUiHelp = ShowControllerPrompts() ?
                    "Back/Select: SkyUI options" :
                    "F7 / click here: SkyUI options";

                // Inherit FONT_MENU, grey colour, shadow and other state from
                // the GTA SA help renderer above.
                CFont::SetScaleForCurrentlanguage(
                    ScaleX(skyMenuOptions.helperLayout.textScaleX * skyMenuOptions.helpScale),
                    ScaleY(skyMenuOptions.helperLayout.textScaleY * skyMenuOptions.helpScale));

                const float columnWidth = ScaleX(110.0f);
                const float naturalWidth = CFont::GetStringWidth(skyUiHelp, true);

                if (naturalWidth > columnWidth) {
                    CFont::SetScaleForCurrentlanguage(
                        ScaleX(skyMenuOptions.helperLayout.textScaleX * skyMenuOptions.helpScale) * columnWidth / naturalWidth,
                        ScaleY(skyMenuOptions.helperLayout.textScaleY * skyMenuOptions.helpScale));
                }

                const float helpX = SCREEN_WIDTH - ScaleX(skyMenuOptions.helperRightMargin) +
                                    ScaleX(skyMenuOptions.helperLayout.offsetX);
                const float helpY = starty + ScaleY(spacing * 2.0f + skyMenuOptions.helperLayout.offsetY);
                const float helpWidth = CFont::GetStringWidth(skyUiHelp, true);

                CFont::PrintString(helpX - helpWidth, helpY, skyUiHelp);
            }
#endif

            y += ScaleY(spacing);

#if defined(GTA3) && !defined(LC01)
            if (i == 2) {
                x += ScaleX(198.0f);
                y = starty;
            }
#elif defined(GTA3) && defined(LC01)
            if (i == 1) {
                orientRight = false;
                x = (SCREEN_WIDTH / 2) - ScaleX(40.0f);
                y = starty;
            }

            if (i == 3) {
                orientRight = true;
                x = SCREEN_WIDTH - ScaleX(40.0f);
                y = starty;
            }
#elif GTAVC
            if (i == 4) {
                x += ScaleX(8.0f);
                y = starty;
                orientRight = false;
            }
#endif

            i++;
        }
    }

#ifdef GTAVC
    static inline void DrawTrapezoid() {
        CMenuPoly t = selectedItemPoly;

        Translate(t);
        Draw2DPolygon((t.x1), (t.y1),
            (t.x2), (t.y2),
            (t.x3), (t.y3),
            (t.x4), (t.y4), CRGBA(HUD_COLOUR_GREENLIGHT, GetAlpha()));
    }
#endif

    static inline float statsScrollY = 0.0f;
    static inline float CalculateAlpha(float y, float startY, float endY) {
        float alpha = 0.0f;
        float smoothRange = startY * 0.05f;

        if (y < startY - smoothRange) {
            alpha = 0.0f;
        }
        else if (y > endY + smoothRange) {
            alpha = 0.0f;
        }
        else if (y < startY) {
            alpha = (y - (startY - smoothRange)) / smoothRange;
        }
        else if (y > endY) {
            alpha = ((endY + smoothRange) - y) / smoothRange;
        }
        else {
            alpha = 1.0f;
        }

        if (alpha < 0.0f)
            alpha = 0.0f;

        if (alpha > 1.0f)
            alpha = 1.0f;

        return alpha;
    }

#ifdef GTA3
    static inline void DrawStats(CMenuManager* _this) {
        int32_t numLines = _this->CostructStatLine(99999);

        #ifdef GTASA
        CFont::SetBackground(false, false);
#else
        CFont::SetBackground(false);
#endif
        CFont::SetProportional(true);
        CFont::SetDropShadowPosition(1);
        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScale(ScaleX(CONSOLE_MENU_SCALE_X * 0.9f), ScaleY(CONSOLE_MENU_SCALE_Y * 0.9f));

        const float spacing = 20.0f;
        const float crimRaY = 64.0f;
        const float startY = crimRaY + 24.0f;
        const float endY = DEFAULT_SCREEN_HEIGHT - (startY + (spacing * 2));

        for (int32_t i = 1; i < numLines; i++) {
            _this->CostructStatLine(i);

            float y = (startY + statsScrollY) + spacing * i;
            float alpha = CalculateAlpha(y, startY, endY);

            CFont::SetColor(CRGBA(225, 225, 225, GetAlpha(255 * alpha)));
            CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha(255 * alpha)));

            CFont::SetOrientation(ALIGN_LEFT);
            CFont::PrintString(ScaleX(40.0f + GetMenuOffsetX()), ScaleY(y), gUString);

            CFont::SetOrientation(ALIGN_RIGHT);
            CFont::PrintString(SCREEN_WIDTH - ScaleX(40.0f + GetMenuOffsetX()), ScaleY(y), gUString2);
        }

        CFont::SetColor(CRGBA(225, 225, 225, GetAlpha(255)));
        CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha(255)));

#if defined(GTA3) && defined(LC01)
        SetLCSFontStyle(false);
#endif

        CFont::SetOrientation(ALIGN_LEFT);
        CFont::PrintString(ScaleX(40.0f + GetMenuOffsetX()), ScaleY(crimRaY), TheText.Get("CRIMRA"));

        CFont::SetOrientation(ALIGN_RIGHT);
        CFont::PrintString(SCREEN_WIDTH - ScaleX(40.0f + GetMenuOffsetX()), ScaleY(crimRaY), plugin::FormatStatic(L"%ls (%d)", CStats::FindCriminalRatingString(), CStats::FindCriminalRatingNumber()));
    }

#endif
    static inline bool prefsDisplayOnFootInCar = false;
    static inline int8_t prefsConfigSetup = 0;
    static inline bool prefsVibration = false;
    static inline int32_t timeToVibrate = 0;
    static inline uint8_t configLayout = 0;

    static inline void DrawControllerScreen(CMenuManager* _this) {
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScale(ScaleX(0.30f), ScaleY(0.62f));
        CFont::SetColor(CRGBA(225, 225, 225, GetAlpha()));
        if (skyMenuOptions.showGInputHint) PrintPlain(ScaleXKeepCentered(40.0f), ScaleY(364.0f), ShowControllerPrompts() ?
            "Back/Select: Controller settings" : "F6 / click here: Controller settings");

        CRGBA col = { 255, 255, 255, (uint8_t)GetAlpha(255) };

#ifdef GTASA
        float x = ScaleXKeepCentered(320.0f);
        float y = ScaleY(254.0f);
        float halfw = ScaleX(104.0f);
        float halfh = ScaleY(112.0f);
#else
        float x = ScaleXKeepCentered(288.0f + GetMenuOffsetX());
        float y = ScaleY(188.0f);
        float halfw = ScaleX(236.0f / 2.0f);
        float halfh = ScaleY(188.0f / 2.0f);
#endif
#ifdef GTAVC
        y += ScaleY(90.0f);
#endif

        static std::string sprite = "fe_arrows1";
#ifndef GTASA
        frontendSprites.Draw("fe_controller", CRect(x - halfw, y - halfh, x + halfw, y + halfh), col);
        frontendSprites.Draw(sprite, CRect(x - halfw, y - halfh, x + halfw, y + halfh), col);
#else
        frontendSprites.Draw("CONTROLLER_PS2", CRect(x - halfw, y - halfh, x + halfw, y + halfh), col);
#endif
        static bool switched = false;
        if (currentInput == INPUT_STANDARD && CTimer::m_snTimeInMillisecondsPauseMode & 1024) {
            if (!switched) {
                configLayout++;
                switched = true;
            }
        }
        else {
            switched = false;
        }

        if (configLayout > 2)
            configLayout = 0;

        CFont::SetProportional(true);
        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScale(ScaleX(0.4f), ScaleY(0.58f));
        CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha(255)));

#ifdef GTAVC
        CFont::SetDropShadowPosition(0);
        CFont::SetColor(CRGBA(0, 0, 0, GetAlpha(255)));

        CFont::SetWrapx(ScaleXKeepCentered(620.0f));
        CFont::SetRightJustifyWrap(ScaleXKeepCentered(20.0f));
#elif GTASA
        CFont::SetEdge(1);
        CFont::SetDropShadowPosition(0);
        CFont::SetColor(CRGBA(150, 150, 150, GetAlpha(255)));
        CFont::SetScale(ScaleX(0.4f), ScaleY(0.74f));

        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetRightJustifyWrap(0.0f);
#else
        CFont::SetDropShadowPosition(1);
        CFont::SetColor(CRGBA(225, 225, 225, GetAlpha(255)));

        CFont::SetWrapx(ScaleXKeepCentered(620.0f));
        CFont::SetRightJustifyWrap(ScaleXKeepCentered(20.0f));
#endif


#ifdef GTASA
        switch (prefsConfigSetup) {
            case 0:
                if (prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-92.0f), textLoader.Get(configLayout ? "FEC_LL" : "FEC_RL"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-80.0f), textLoader.Get("FEC_CAW"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-54.0f), textLoader.Get("FEC_TSK"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-38.0f), textLoader.Get("FEC_RSC"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_NA"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-4.0f), textLoader.Get("FEC_RSP"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(10.0f), textLoader.Get("FEC_VES"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(22.0f), textLoader.Get(configLayout ? "FEC_HOR" : "FEC_HOV"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(44.0f), textLoader.Get("FEC_CAM"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-92.0f), textLoader.Get(configLayout ? "FEC_LL" : "FEC_RR"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-80.0f), textLoader.Get("FEC_HAB"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-54.0f), textLoader.Get(configLayout ? "FEC_BRA" : "FEC_REV"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-38.0f), textLoader.Get("FEC_EXV"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-22.0f), textLoader.Get(configLayout ? "FEC_FWE" : "FEC_ALW"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-4.0f), textLoader.Get(configLayout == 2 ? "FEC_THR" : configLayout == 1 ? "FEC_HCA" : "FEC_ACC"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(10.0f), textLoader.Get(configLayout ? "FEC_TUC": "FEC_MCA"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(22.0f), textLoader.Get(configLayout ? "FEC_SM3" : "FEC_GER"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-92.0f), textLoader.Get(configLayout ? "FEC_CWL" : "FEC_ZSO"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-80.0f), textLoader.Get("FEC_FWT"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-54.0f), textLoader.Get("FEC_TKP"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-38.0f), textLoader.Get("FEC_GAM"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_TKN"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-4.0f), textLoader.Get("FEC_GPM"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(10.0f), textLoader.Get(configLayout ? "FEC_MOV" : "FEC_STR"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(22.0f), textLoader.Get(configLayout ? "FEC_CR3" : "FEC_DK3"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(44.0f), textLoader.Get("FEC_CAM"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-92.0f), textLoader.Get(configLayout ? "FEC_CWR" : "FEC_ZSI"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-80.0f), textLoader.Get("FEC_TAR"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-54.0f), textLoader.Get("FEC_JMP"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-38.0f), textLoader.Get(configLayout == 2 ? "FEC_ENV" : configLayout == 1 ? "FEC_PKU" : "FEC_USE"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-22.0f), textLoader.Get(configLayout == 2 ? "FEC_DUW" : configLayout == 1 ? "FEC_ATT" : "FEC_FWE"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-4.0f), textLoader.Get(configLayout ? "FEC_SWF" : "FEC_RN2"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(10.0f), textLoader.Get(configLayout ? "FEC_MCA" : "FEC_MSC"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(22.0f), textLoader.Get("FEC_LB4"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));
                }
                break;
            case 1:
                if (prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-92.0f), textLoader.Get(configLayout ? "FEC_BRA" : "FEC_REV"));  // l2
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-80.0f), textLoader.Get("FEC_LL")); // l1
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-54.0f), textLoader.Get("FEC_TSK")); // dpad right
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-38.0f), textLoader.Get("FEC_RSC")); // up
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_NA"));  // left
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-4.0f), textLoader.Get("FEC_RSP"));  // down
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(10.0f), textLoader.Get("FEC_VES"));  // stick
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(22.0f), textLoader.Get("FEC_HOV"));  // l3
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(44.0f), textLoader.Get(configLayout ? "FEC_TRP" : "FEC_CAM"));   // select

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-92.0f), textLoader.Get("FEC_ACC"));   // r2
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-80.0f), textLoader.Get("FEC_LR"));  // r1
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-54.0f), textLoader.Get("FEC_NA"));  // square
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-38.0f), textLoader.Get("FEC_EXV"));  // triangle
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_ALW"));  // circle
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-4.0f), textLoader.Get("FEC_HCA"));   // cr
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(10.0f), textLoader.Get("FEC_MCA"));   // stick
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(22.0f), textLoader.Get("FEC_GER"));   // r3
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));   // start
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-92.0f), textLoader.Get("FEC_TAR"));  // l2
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-80.0f), textLoader.Get("FEC_USE"));  // l1
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-54.0f), textLoader.Get("FEC_CWR"));  // dpad right
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-38.0f), textLoader.Get("FEC_NA"));  // up
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_CWL"));  // left
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-4.0f), textLoader.Get("FEC_NA"));   // down
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(10.0f), textLoader.Get("FEC_MOV"));   // stick
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(22.0f), textLoader.Get("FEC_CR3"));   // l3
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(44.0f), textLoader.Get(configLayout ? "FEC_TRP" : "FEC_CAM"));   // select

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-92.0f), textLoader.Get("FEC_FWE"));   // r2
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-80.0f), textLoader.Get("FEC_NA"));   // r1
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-54.0f), textLoader.Get("FEC_JMP"));   // square
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-38.0f), textLoader.Get("FEC_ENV"));   // triangle
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-22.0f), textLoader.Get(configLayout == 2 ? "FEC_DUW" : configLayout == 1 ? "FEC_ATT" : "FEC_FWE")); // circle
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-4.0f), textLoader.Get(configLayout ? "FEC_SWF" : "FEC_RN2")); // cross
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(10.0f), textLoader.Get("FEC_MCA"));    // stick
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(22.0f), textLoader.Get("FEC_LB4"));    // r3
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));    // start
                }
                break;
        }
#else
        switch (prefsConfigSetup) {
            case 0:
                if (prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_LOL"));

                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-60.0f), textLoader.Get("FEC_RSC"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), textLoader.Get("FEC_VES"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_VES"));

                    CFont::SetOrientation(ALIGN_CENTER);
                    CFont::PrintString(x + ScaleX(0.0f), y + ScaleY(-100.0f), textLoader.Get("FEC_LB"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-32.0f), y + ScaleY(80.0f), textLoader.Get("FEC_HO3"));

                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), textLoader.Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_LOR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_HND"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(40.0f), y + ScaleY(-74.0f), textLoader.Get("FEC_BRA"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), textLoader.Get("FEC_EXV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_CAW"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), textLoader.Get("FEC_ACC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_TUC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), textLoader.Get("FEC_SMT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), textLoader.Get("FEC_R3"));

                    sprite = "fe_arrows2";
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_CWL"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_LOF"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), textLoader.Get("FEC_MOV"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_MOV"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), textLoader.Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_CWR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_TAR"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(26.0f), y + ScaleY(-74.0f), textLoader.Get("FEC_JUM"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), textLoader.Get("FEC_ENV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_ATT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), textLoader.Get("FEC_RUN"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_FPC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), textLoader.Get("FEC_LB3"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), textLoader.Get("FEC_R3"));

                    sprite = "fe_arrows1";
                }
                break;
            case 1:
                if (prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_LOL"));

                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-60.0f), textLoader.Get("FEC_HRN"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), textLoader.Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_VES"));

                    CFont::SetOrientation(ALIGN_CENTER);
                    CFont::PrintString(x + ScaleX(0.0f), y + ScaleY(-100.0f), textLoader.Get("FEC_LB"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-32.0f), y + ScaleY(80.0f), textLoader.Get("FEC_NA"));

                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), textLoader.Get("FEC_RSC"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_LOR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_HND"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(40.0f), y + ScaleY(-74.0f), textLoader.Get("FEC_BRA"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), textLoader.Get("FEC_EXV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_CAW"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), textLoader.Get("FEC_ACC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_TUC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), textLoader.Get("FEC_SMT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), textLoader.Get("FEC_R3"));

                    sprite = "fe_arrows4";
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_CWL"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_LOF"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), textLoader.Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_MOV"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), textLoader.Get("FEC_NA"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_CWR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_TAR"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(26.0f), y + ScaleY(-74.0f), textLoader.Get("FEC_JUM"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), textLoader.Get("FEC_ENV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_ATT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), textLoader.Get("FEC_RUN"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_FPC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), textLoader.Get("FEC_LB3"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), textLoader.Get("FEC_R3"));

                    sprite = "fe_arrows3";
                }
                break;
            case 2:
                if (prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_LOL"));

                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-60.0f), textLoader.Get("FEC_EXV"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), textLoader.Get("FEC_VES"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_VES"));

                    CFont::SetOrientation(ALIGN_CENTER);
                    CFont::PrintString(x + ScaleX(0.0f), y + ScaleY(-100.0f), textLoader.Get("FEC_LB"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-32.0f), y + ScaleY(80.0f), textLoader.Get("FEC_RS3"));

                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), textLoader.Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_LOR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_HRN"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(40.0f), y + ScaleY(-74.0f), textLoader.Get("FEC_BRA"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), textLoader.Get("FEC_HND"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_CAW"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), textLoader.Get("FEC_ACC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_TUC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), textLoader.Get("FEC_SMT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), textLoader.Get("FEC_R3"));

                    sprite = "fe_arrows2";
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_CWL"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_ENV"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), textLoader.Get("FEC_MOV"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_MOV"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), textLoader.Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_CWR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_TAR"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(26.0f), y + ScaleY(-74.0f), textLoader.Get("FEC_JUM"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), textLoader.Get("FEC_LOF"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_RUN"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), textLoader.Get("FEC_ATT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_FPC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), textLoader.Get("FEC_LB3"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), textLoader.Get("FEC_R3"));

                    sprite = "fe_arrows1";
                }
                break;
            case 3:
                if (prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_LOL"));

                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-60.0f), textLoader.Get("FEC_HAB"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), textLoader.Get("FEC_TUC"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_VES"));

                    CFont::SetOrientation(ALIGN_CENTER);
                    CFont::PrintString(x + ScaleX(0.0f), y + ScaleY(-100.0f), textLoader.Get("FEC_LB"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-32.0f), y + ScaleY(80.0f), textLoader.Get("FEC_HO3"));

                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), textLoader.Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_LOR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_CAW"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(40.0f), y + ScaleY(-74.0f), textLoader.Get("FEC_SMT"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), textLoader.Get("FEC_EXV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_RSC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), textLoader.Get("FEC_NA"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_ACC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), textLoader.Get("FEC_BRA"));

                    sprite = "fe_arrows2";
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_CWL"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_TAR"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), textLoader.Get("FEC_NA"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_MOV"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), textLoader.Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_CWR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_ATT"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(26.0f), y + ScaleY(-74.0f), textLoader.Get("FEC_JUM"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), textLoader.Get("FEC_ENV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_LOF"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), textLoader.Get("FEC_RUN"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_FPC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), textLoader.Get("FEC_LB3"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), textLoader.Get("FEC_R3"));

                    sprite = "fe_arrows1";
                }
                break;
            case 4:
                if (prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_BRA"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-60.0f), textLoader.Get("FEC_CAW"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-30.0f), textLoader.Get("FEC_RS"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_VES"));

                    CFont::SetOrientation(ALIGN_CENTER);
                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), textLoader.Get("FEC_CRE"));
                    CFont::PrintString(x + ScaleX(0.0f), y + ScaleY(-100.0f), textLoader.Get("FEC_NA"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-32.0f), y + ScaleY(80.0f), textLoader.Get("FEC_HO3"));

                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_ACC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_LOC"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(26.0f), y + ScaleY(-74.0f), textLoader.Get("FEC_NA"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), textLoader.Get("FEC_EXV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_NA"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), textLoader.Get("FEC_HND"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_TUC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), textLoader.Get("FEC_SMT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), textLoader.Get("FEC_R3"));

                    sprite = "fe_arrows2";
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_TAR"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_NA"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), textLoader.Get("FEC_CWE"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_MOV"));

                    CFont::SetOrientation(ALIGN_CENTER);
                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), textLoader.Get("FEC_CRE"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), textLoader.Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), textLoader.Get("FEC_ATT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), textLoader.Get("FEC_CEN"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(26.0f), y + ScaleY(-74.0f), textLoader.Get("FEC_JUM"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), textLoader.Get("FEC_ENV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), textLoader.Get("FEC_ATT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), textLoader.Get("FEC_RUN"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), textLoader.Get("FEC_FPC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), textLoader.Get("FEC_LB3"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), textLoader.Get("FEC_R3"));

                    sprite = "fe_arrows1";
                }
                break;
        }
#endif
    }

    static inline void DrawBack(CMenuManager* _this) {
        if (!KnownMenu(_this) || SCREEN_WIDTH <= 0 || SCREEN_HEIGHT <= 0) return;
        SkyRenderStateGuard renderState;
        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void*)rwFILTERLINEAR);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, (void*)rwBLENDSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void*)rwBLENDINVSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void*)FALSE);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);
        RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, (void*)rwTEXTUREADDRESSCLAMP);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void*)FALSE);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void*)FALSE);
        RwRenderStateSet(rwRENDERSTATETEXTUREPERSPECTIVE, (void*)FALSE);
        RwRenderStateSet(rwRENDERSTATESHADEMODE, (void*)rwSHADEMODEFLAT);

#if defined(GTA3) && defined(LC01)
#else
        CSprite2d::DrawRect(CRect(-5.0f, -5.0f, SCREEN_WIDTH + 5.0f, SCREEN_HEIGHT + 5.0f), CRGBA(0, 0, 0, 255));
#endif

#ifdef GTA3
#ifdef LC01
        //if (backgroundSprite.m_pTexture)
        //    backgroundSprite.Draw(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, CRGBA(255, 255, 255, 255));
#else
        CSprite2d* splash = plugin::CallAndReturn<CSprite2d*, 0x48D550>("splash1"); // LoadSplash
        splash->Draw(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, CRGBA(50, 50, 50, 255));
#endif
#elif GTAVC
        _this->m_aMenuSprites[MENUSPRITE_BACKGROUND].Draw(CRect(ScaleXKeepCentered(0.0f), ScaleY(0.0f), ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH), ScaleY(DEFAULT_SCREEN_HEIGHT)), CRGBA(255, 255, 255, GetAlpha()));

        if (_this->m_nCurrentMenuPage == MENUPAGE_MAP)
            _this->PrintMap();

#endif

#if defined(GTA3)
        if (_this->m_nCurrentMenuPage == MENUPAGE_KEYBOARD_CONTROLS) {
            _this->DrawControllerSetupScreen();
            return;
        }
#endif

        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);

        CRect rect = {};
        CRGBA col = CRGBA(255, 255, 255, GetAlpha());

#if defined(GTA3) && !defined(LC01)
        rect.left = ScaleXKeepCentered(0.0f);
        rect.top = ScaleY(0.0f);
        rect.right = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH * 0.5f);
        rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT * 0.5f);
        Translate(rect);

        _this->m_aFrontEndSprites[FE2_MAINPANEL_UL].Draw(rect, col);

        rect.left = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH * 0.5f);
        rect.top = ScaleY(0.0f);
        rect.right = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH);
        rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT * 0.5f);
        Translate(rect);

        _this->m_aFrontEndSprites[FE2_MAINPANEL_UR].Draw(rect, col);

        rect.left = ScaleXKeepCentered(0.0f);
        rect.top = ScaleY(DEFAULT_SCREEN_HEIGHT * 0.5f);
        rect.right = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH * 0.5f);
        rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT);
        Translate(rect);

        _this->m_aFrontEndSprites[FE2_MAINPANEL_DL].Draw(rect, col);

        rect.left = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH * 0.5f);
        rect.top = ScaleY(DEFAULT_SCREEN_HEIGHT * 0.5f);
        rect.right = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH);
        rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT);
        Translate(rect);

        _this->m_aFrontEndSprites[FE2_MAINPANEL_DR].Draw(rect, col);

        uint8_t sprite = FE_ICONBRIEF;
        switch (currentTab) {
        case TAB_STA:
        case TAB_SAV:
        case TAB_BRI:
            break;
        case TAB_CON:
            sprite = FE_ICONCONTROLS;
            break;
        case TAB_AUD:
            sprite = FE_ICONAUDIO;
            break;
        case TAB_DIS:
            sprite = FE_ICONDISPLAY;
            break;
        case TAB_LAN:
            sprite = FE_ICONLANGUAGE;
            break;
        };

        const float x1 = 48.0f;
        const float x2 = 48.0f;
        const float y1 = 58.0f;
        const float y2 = 108.0f;
        rect.left = ScaleXKeepCentered(x1);
        rect.top = ScaleY(y1);
        rect.right = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - x2);
        rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT - y2);
        Translate(rect);

        _this->m_aFrontEndSprites[sprite].Draw(rect, CRGBA(0, 0, 0, GetAlpha(_this->m_nMenuFadeAlpha)));

        if (currentInput == INPUT_STANDARD) {
            rect.left = ScaleXKeepCentered(62.0f);
            rect.top = ScaleY(DEFAULT_SCREEN_HEIGHT - 42.5f);
            rect.right = ScaleXKeepCentered(62.0f + 518.0f);
            rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT - 38.0f + 13.5f);
            Translate(rect);

            CSprite2d::DrawRect(rect, CRGBA(41, 102, 103, GetAlpha())); // green

            rect.left = ScaleXKeepCentered(62.0f);
            rect.top = ScaleY(DEFAULT_SCREEN_HEIGHT - 42.5f);
            rect.right = ScaleXKeepCentered(62.0f + 518.0f);
            rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT - 42.5f + 3.5f); // grey
            Translate(rect);

            CSprite2d::DrawRect(rect, CRGBA(38, 48, 56, GetAlpha()));
        }

        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);
#endif

#ifdef GTA3
        // Radio icons
        if (_this->m_nCurrentMenuPage == MENUPAGE_SOUND_SETTINGS) {
            float start = ScaleXKeepCentered(144.0f + GetMenuOffsetX());
            float x = start;
            float y = ScaleY(218.0f);
            float scale = ScaleY(70.0);
            float scaling = scale + ScaleX(2.0f);
            bool mp3 = DMAudio.IsMP3RadioChannelAvailable();

            for (uint32_t i = 0; i < 10; i++) {
                if (i == 9 && !mp3)
                    break;

                DrawRadioIcon(_this, i, x, y, scale);
                x += scaling;

                if (i == 4) {
                    x = start;
                    if (!mp3)
                        x += scaling / 2;
                    y += scaling;
                }
            }
        }
#endif

#if (defined(GTA3) && defined(LC01)) || defined(GTAVC)
        if (_this->m_nCurrentMenuPage == MENUPAGE_SKIN_SELECT)
            DrawPlayerSetupScreen(_this);
#endif

#ifdef GTAVC
        CMenuPoly pos = {};
        if (_this->m_nCurrentMenuPage == MENUPAGE_STATS) {
            pos.x1 = ScaleXKeepCentered(90.0f); pos.y1 = ScaleY(140.0f);  pos.x2 = ScaleXKeepCentered(542); pos.y2 = ScaleY(152.0f);
            pos.x3 = ScaleXKeepCentered(108.0f); pos.y3 = ScaleY(338.0f);  pos.x4 = ScaleXKeepCentered(534.0f); pos.y4 = ScaleY(322.0f);
            Draw2DPolygon(pos.x1, pos.y1, pos.x2, pos.y2, pos.x3, pos.y3, pos.x4, pos.y4, CRGBA(HUD_COLOUR_AZURE, GetAlpha(130)));
        }
        else if (_this->m_nCurrentMenuPage == MENUPAGE_CHOOSE_SAVE_SLOT ||
            _this->m_nCurrentMenuPage == MENUPAGE_CHOOSE_LOAD_SLOT ||
            _this->m_nCurrentMenuPage == MENUPAGE_CHOOSE_DELETE_SLOT) {
            pos.x1 = ScaleXKeepCentered(76.0f); pos.y1 = ScaleY(88.0f);  pos.x2 = ScaleXKeepCentered(576.0f); pos.y2 = ScaleY(78.0f);
            pos.x3 = ScaleXKeepCentered(64.0f); pos.y3 = ScaleY(340.0f);  pos.x4 = ScaleXKeepCentered(556.0f); pos.y4 = ScaleY(354.0f);
            Draw2DPolygon(pos.x1, pos.y1, pos.x2, pos.y2, pos.x3, pos.y3, pos.x4, pos.y4, CRGBA(HUD_COLOUR_AZURE, GetAlpha(130)));
        }

        pos = {};

        CRGBA backCol = CRGBA(0, 0, 0, 255);
        CMenuPoly points = {};
        points = currBackgroundPoly;

        // Left
        pos.x1 = (0.0f); pos.y1 = (0.0f);  pos.x2 = ScaleXKeepCentered(points.x1); pos.y2 = (0.0f);
        pos.x3 = (0.0f); pos.y3 = SCREEN_HEIGHT;  pos.x4 = ScaleXKeepCentered(points.x3); pos.y4 = SCREEN_HEIGHT;
        Draw2DPolygon(pos.x1, pos.y1, pos.x2, pos.y2, pos.x3, pos.y3, pos.x4, pos.y4, backCol);

        // Top
        pos.x1 = (0.0f); pos.y1 = (0.0f);  pos.x2 = SCREEN_WIDTH; pos.y2 = (0.0f);
        pos.x3 = (0.0f); pos.y3 = ScaleY(points.y1);  pos.x4 = SCREEN_WIDTH; pos.y4 = ScaleY(points.y2);
        Draw2DPolygon(pos.x1, pos.y1, pos.x2, pos.y2, pos.x3, pos.y3, pos.x4, pos.y4, backCol);

        // Right
        pos.x1 = ScaleXKeepCentered(points.x2); pos.y1 = (0.0f);  pos.x2 = SCREEN_WIDTH; pos.y2 = (0.0f);
        pos.x3 = ScaleXKeepCentered(points.x4); pos.y3 = SCREEN_HEIGHT;  pos.x4 = SCREEN_WIDTH; pos.y4 = SCREEN_HEIGHT;
        Draw2DPolygon(pos.x1, pos.y1, pos.x2, pos.y2, pos.x3, pos.y3, pos.x4, pos.y4, backCol);

        // Bottom
        pos.x1 = (0.0f); pos.y1 = ScaleY(points.y3);  pos.x2 = SCREEN_WIDTH; pos.y2 = ScaleY(points.y4);
        pos.x3 = (0.0f); pos.y3 = SCREEN_HEIGHT;  pos.x4 = SCREEN_WIDTH; pos.y4 = SCREEN_HEIGHT;
        Draw2DPolygon(pos.x1, pos.y1, pos.x2, pos.y2, pos.x3, pos.y3, pos.x4, pos.y4, backCol);

        _this->m_aMenuSprites[MENUSPRITE_VCLOGO].Draw(ScaleXKeepCentered(48.0f), ScaleY(20.0f), ScaleX(128.0f), ScaleY(132.0f), CRGBA(255, 255, 255, GetAlpha()));

        if (currentInput == INPUT_TAB || aScreens[_this->m_nCurrentMenuPage].m_aEntries[_this->m_nCurrentMenuEntry].m_EntryName[0] != '\0')
            DrawTrapezoid();
#endif

        // Sliders
        for (int i = 0; i < NUM_ENTRIES; i++) {
            auto action = aScreens[_this->m_nCurrentMenuPage].m_aEntries[i].m_nAction;

#ifdef GTA3
            float x = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 172.0f + GetMenuOffsetX());
#ifdef LC01
            x = SCREEN_WIDTH - ScaleX(278.0f + GetMenuOffsetX());
#endif

            switch (action) {
            case MENUACTION_BRIGHTNESS:
                DrawSlider(_this, x, ScaleY(92.0f), _this->m_nPrefsBrightness / 512.0f, action);
                break;
            case MENUACTION_DRAWDIST:
                DrawSlider(_this, x, ScaleY(92.0f + 22.0f), (_this->m_fPrefsLOD - 0.8f) * 1.0f, action);
                break;
            case MENUACTION_MUSICVOLUME:
                DrawSlider(_this, x, ScaleY(92.0f), _this->m_nPrefsMusicVolume / 128.0f, action);
                break;
            case MENUACTION_SFXVOLUME:
                DrawSlider(_this, x, ScaleY(92.0f + 22.0f), _this->m_nPrefsSfxVolume / 128.0f,  action);
                break;
            case MENUACTION_MOUSESENS:
                DrawSlider(_this, x, ScaleY(92.0f), TheCamera.m_fMouseAccelHorzntal * 200.0f, action);
                break;
            }
#elif defined(GTAVC)
            float y = (aScreens[_this->m_nCurrentMenuPage].m_aEntries[i].m_nY * DEFAULT_SCREEN_HEIGHT / 448.0f) + 16.0f;

            switch (action) {
            case MENUACTION_BRIGHTNESS:
                DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + GetMenuOffsetX()), ScaleY(y), _this->m_nPrefsBrightness / 384.0f, action);
                break;
            case MENUACTION_DRAWDIST:
                DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + GetMenuOffsetX()), ScaleY(y), (_this->m_fPrefsLOD - 0.925f) / 0.875f, action);
                break;
            case MENUACTION_MUSICVOLUME:
                DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + GetMenuOffsetX()), ScaleY(y), _this->m_nPrefsMusicVolume / 64.0f, action);
                break;
            case MENUACTION_SFXVOLUME:
                DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + GetMenuOffsetX()), ScaleY(y), _this->m_nPrefsSfxVolume / 64.0f, action);
                break;
            case MENUACTION_MOUSESENS:
                DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + GetMenuOffsetX()), ScaleY(y), TheCamera.m_fMouseAccelHorzntal * 200.0f, action);
                break;

#ifdef GTAVC
            case MENUACTION_MP3VOLUMEBOOST:
                if (_this->m_nPrefsAudio3DProviderIndex != -3 && DMAudio.IsMP3RadioChannelAvailable())
                    DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + GetMenuOffsetX()), ScaleY(y), _this->m_nPrefsMP3BoostVolume / 64.0f, action);
                break;
#endif
            }
#endif
        }
    }

    static inline bool IsTabAvailable(CMenuManager* _this, int32_t tab) {
        if (tab < 0 || static_cast<size_t>(tab) >= tabs.size()) return false;
#if defined(GTA3) && defined(GTA3_MENU_MAP) && !defined(LC01)
        if (menuMap) {
            if (tab == TAB_LAN)
                return false;
        }
        else if (tab == TAB_MAP)
            return false;
#endif
#if (defined(GTA3) && defined(LC01))
        if (tab == TAB_PS && _this->m_bGameNotLoaded)
            return false;

        if (tab == TAB_PS && !_this->m_bGameNotLoaded) {
            auto playa = FindPlayerPed();

            if (playa) {
                CBaseModelInfo* mi = CModelInfo::GetModelInfo(playa->m_nModelIndex);
                if (strcmp(mi->m_szName, "player"))
                    return false;
            }
        }
#elif  defined(GTAVC)
        if (tab == TAB_PS)
            return false;
#endif

        if (_this->m_bGameNotLoaded && (tab == TAB_STA || tab == TAB_BRI
#if defined(GTAVC) || defined(GTASA) || (defined(GTA3) && defined(GTA3_MENU_MAP))
            || (tab == TAB_MAP)
#endif
#ifdef GTASA
            || (tab == TAB_GAL)
#endif
            )) {
            return false;
        }

        return true;
    }

#ifdef GTASA
    // SKY_TAB_INTERNAL_TRACKING
    // Tightens characters inside a tab label without changing glyph scale.
    static constexpr float SKY_TAB_TRACKING = 0.0f;

    static inline const plugin::char_t* GetSkyTabGlyph(unsigned char c) {
        static plugin::char_t glyphs[256][2] = {};
        static bool initialized = false;

        if (!initialized) {
            for (int32_t i = 1; i < 256; ++i)
                glyphs[i][0] = static_cast<plugin::char_t>(i);

            initialized = true;
        }

        return glyphs[c];
    }

    static inline float GetSkyTabTrackedWidth(const plugin::char_t* str) {
        if (!str || !*str)
            return 0.0f;

        float width = 0.0f;
        int32_t glyphCount = 0;

        for (const unsigned char* p =
                 reinterpret_cast<const unsigned char*>(str);
             *p; ++p) {
            width += CFont::GetStringWidth(
                GetSkyTabGlyph(*p),
                false
            );
            ++glyphCount;
        }

        if (glyphCount > 1)
            width -= ScaleX(SKY_TAB_TRACKING * skyMenuOptions.tabScale) *
                     static_cast<float>(glyphCount - 1);

        return width;
    }

    static inline void PrintSkyTabTracked(
        float x,
        float y,
        const plugin::char_t* str
    ) {
        if (!str)
            return;

        const float tracking =
            ScaleX(SKY_TAB_TRACKING * skyMenuOptions.tabScale);

        for (const unsigned char* p =
                 reinterpret_cast<const unsigned char*>(str);
             *p; ++p) {
            const plugin::char_t* glyph = GetSkyTabGlyph(*p);

            CFont::PrintString(x, y, glyph);

            x += CFont::GetStringWidth(glyph, false);

            if (p[1] != 0)
                x -= tracking;
        }
    }
#endif

    static inline float GetTotalTabsWidth(CMenuManager* _this, int32_t start) {
        float spacing = ScaleX(TABS_SPACING);
        float w = -spacing;

        int32_t count = 0;
        for (uint32_t i = start; i < tabs.size(); i++) {
            if (!IsTabAvailable(_this, i))
                continue;

            if (count > 3)
                break;

            auto& tab = tabs[i];
#ifdef GTASA
            const plugin::char_t* tabText =
                textLoader.Get(tab.str);
            w += CFont::GetStringWidth(tabText, false);
#else
            w += CFont::GetStringWidth(textLoader.Get(tab.str), false);
#endif
            w += spacing;
            count++;
        }

        return w;
    }

#ifdef GTASA
    // SKYUI_MENU_TAB_HOVER_SCALE_V1
    // Per-tab animation. Stable hitboxes and navigation geometry.
    static inline float GetSkyTabHoverProgress(int32_t tab, bool hovered) {
        static float progress[64] = {};
        static DWORD lastTick[64] = {};

        if (tab < 0 || tab >= 64)
            return 0.0f;

        if (!skyMenuOptions.menuTabScaleEnabled) {
            progress[tab] = 0.0f;
            lastTick[tab] = 0;
            return 0.0f;
        }

        const DWORD now = GetTickCount();
        const DWORD elapsed = lastTick[tab]
            ? now - lastTick[tab]
            : 16u;

        lastTick[tab] = now;

        const float dt = static_cast<float>(
            std::min<DWORD>(elapsed, 50u));

        // Exponential easing: smooth in and smooth out.
        const float blend = 1.0f - std::exp(-dt / 65.0f);
        const float target = hovered ? 1.0f : 0.0f;

        progress[tab] +=
            (target - progress[tab]) * blend;

        return std::clamp(progress[tab], 0.0f, 1.0f);
    }
#endif

    static inline void DrawOneTab(CMenuManager* _this, int32_t i, float x, float y, const plugin::char_t* str) {
        const float strWidth = CFont::GetStringWidth(str, false);

        x += ScaleX(GetMenuOffsetX());

//#if defined(GTA3) && defined(GTA3_MENU_MAP)
//        if (menuMap) {
//            if (i == TAB_MAP) {
//                wchar_t* strBuff = LowerCase((wchar_t*)str);
//                strBuff[0] = GetUpperCase(str[0]);
//                str = strBuff;
//            }
//        }
//#endif

#ifdef GTAVC
        if (i == currentTab && currentInput == INPUT_TAB)
            UpdateItemPoly(_this, x + strWidth / 2, y + ScaleY(10.0f), ScaleX(4.0f) + strWidth / 2, ScaleY(10.0f));
#endif

        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void*)rwFILTERNEAREST);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);

        CRect rect = {};
        rect.left = x + ScaleX(-4.0f);
        rect.top = y + ScaleY(-3.5f);
        rect.right = rect.left + ScaleX(130.0f);
        rect.bottom = rect.top + ScaleY(36.5f);

        CRGBA c = {};
#ifdef GTA3
#ifdef LC01
        c = CRGBA(HUD_COLOUR_ORANGELIGHT, GetAlpha());
#else
        c = CRGBA(0, 0, 0, GetAlpha());
#endif
#elif GTAVC
        c = CRGBA(225, 225, 225, GetAlpha());
#elif GTASA
        c = CRGBA(215, 146, 24, GetAlpha());
#endif

#if defined(GTA3) && !defined(LC01)
        if (i == currentTab)
            _this->m_aFrontEndSprites[FE2_TABACTIVE].Draw(rect, CRGBA(255, 255, 255, GetAlpha()));
#endif

#if defined(GTA3) && !defined(LC01)
        if (currentInput != INPUT_STANDARD || i == currentTab)
#endif
        {
#if defined(GTA3) && !defined(LC01)
            rect.left = x + ScaleX(-4.0f);
            rect.top = y + ScaleY(-3.0f);
            rect.right = rect.left + ScaleX(64.0f);
            rect.bottom = rect.top + ScaleY(22.0f);
#else
            rect.left = x;
            rect.top = y + ScaleY(-3.0f);
            rect.right = x + strWidth;
            rect.bottom = rect.top + ScaleY(22.0f);
#endif

            //CSprite2d::DrawRect(rect, CRGBA(255, 255, 255, 255));
            // SKYUI_SAVE_TAB_INPUT_V4_HITBOXES
            // Keep the tabs interactive, but the save screen must NOT navigate
            // from the rendering pass. The input hook consumes the click first.
#ifdef GTASA
            const bool skySaveTab = IsSkySavePicker(_this);
            if (skySaveTab && i >= 0 && i < NUM_TABS) {
                saveTabHitboxes[i] = rect;
                saveTabHitboxesValid[i] = true;
                // SKYUI_SAVE_V8_DRAW_PROBE: confirms visible tabs are in this ASI.
                if (i == TAB_SAV) {
                    static DWORD lastDrawTrace = 0;
                    const DWORD now = GetTickCount();
                    if (static_cast<DWORD>(now - lastDrawTrace) >= 1000) {
                        TraceSaveTabInput("tab-render", i, _this);
                        lastDrawTrace = now;
                    }
                }
            }
            uint8_t hover = CheckHover(_this, rect);
#else
            uint8_t hover = CheckHover(_this, rect);
#endif

#if defined(GTA3) && defined(LC01)
            if (currentTab == i)
                c = CRGBA(HUD_COLOUR_RED_LC01, GetAlpha());
#endif

#ifdef GTASA
            if (currentTab == i)
                c = CRGBA(HUD_COLOUR_WHITE, GetAlpha());
#endif

            const bool wasSelectedTab = (currentTab == i);

            if (hover && currentTab != i) {
#ifdef GTA3
                c = CRGBA(HUD_COLOUR_GREYLIGHT, GetAlpha());
#elif GTAVC
                c = CRGBA(HUD_COLOUR_GREENLIGHT, GetAlpha());
#elif GTASA
                // No separate hover color for GTA SA.
#endif

                if (hover == 2
#ifdef GTASA
                    && !skySaveTab
#endif
                ) {
#ifdef GTASA
                    if (IsNativeDeletePage(_this)) {
                        // A tab change can never authorize deletion.
                        galleryDeleteTargetPath.clear();
                        skyNativeDeleteYesPressed = false;
                    }
#endif
#ifdef GTASA
                    if (IsNativeDeletePage(_this) || IsNativeCameraSuccessPage(_this) || IsNativePhotoRemovedPage(_this)) {
                        // SKYUI_CAMERA_NATIVE_SUCCESS_V203: footer tabs may navigate.
                        if (IsNativeCameraSuccessPage(_this)) {
                            cameraPreviewSaveSuccessActive = false;
                            cameraPreviewActive = false;
                            cameraPreviewPending = false;
                            cameraPreviewStartupRequested = false;
                            cameraPreviewOpenedFrontend = false;
                            cameraPreviewPendingPath.clear();
                            cameraSaveConfirmPath.clear();
                        }
                        EnterTab(_this, i, true);
                    } else
#endif
                    SwitchTab(_this, i);
                }
            }

            // Clicking the already-selected tab should enter its page too.
            if (hover == 2 && wasSelectedTab && (currentInput == INPUT_TAB
#ifdef GTASA
                 || IsNativeDeletePage(_this) || IsNativeCameraSuccessPage(_this) || IsNativePhotoRemovedPage(_this)
#endif
                )
#ifdef GTASA
                && !skySaveTab
#endif
            ) {
                if (IsNativeCameraSuccessPage(_this)) {
                    cameraPreviewSaveSuccessActive = false;
                    cameraPreviewActive = false;
                    cameraPreviewPending = false;
                    cameraPreviewStartupRequested = false;
                    cameraPreviewOpenedFrontend = false;
                    cameraPreviewPendingPath.clear();
                    cameraSaveConfirmPath.clear();
                }
                EnterTab(_this, i, true);
            }

            #ifdef GTASA

#endif
CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha()));
            #ifdef GTASA
            // SKYUI_MENU_TAB_HOVER_SCALE_V1
            const bool selectedTab = (currentTab == i);
            const bool browsingTabs = (currentInput == INPUT_TAB);

            const bool tabMouseHover = hover != 0;
            const bool tabKeyboardHover =
                selectedTab && browsingTabs;

            const bool tabHovered =
                tabMouseHover || tabKeyboardHover;

            // SKYUI_MENU_TAB_HOVER_SCALE_V2
            // Keyboard/controller focus: white.
            // Mouse hover: pale yellow.
            if (tabKeyboardHover) {
                c = CRGBA(255, 255, 255, GetAlpha());
            }
            else if (tabMouseHover) {
                c = CRGBA(226, 192, 99, GetAlpha());
            }
            else if (selectedTab) {
                c = CRGBA(255, 255, 255, GetAlpha());
            }
            else {
                c = CRGBA(215, 146, 24, GetAlpha());
            }
#endif
CFont::SetColor(c);

#ifdef GTASA
            const float tabHoverProgress =
                GetSkyTabHoverProgress(i, tabHovered);

            const float scaleFactorX =
                1.0f +
                (skyMenuOptions.menuTabHoverScaleX - 1.0f) *
                tabHoverProgress;

            const float scaleFactorY =
                1.0f +
                (skyMenuOptions.menuTabHoverScaleY - 1.0f) *
                tabHoverProgress;

            const float baseScaleX =
                ScaleX(0.57f * skyMenuOptions.tabScale);
            const float baseScaleY =
                ScaleY(1.0f * skyMenuOptions.tabScale);

            CFont::SetScale(
                baseScaleX * scaleFactorX,
                baseScaleY * scaleFactorY);

            CFont::SetScaleForCurrentlanguage(
                baseScaleX * scaleFactorX,
                baseScaleY * scaleFactorY);

            // Keep the tab centered inside its original hitbox.
            const float animatedX =
                x - strWidth * (scaleFactorX - 1.0f) * 0.5f;

            CFont::PrintString(
                animatedX, y, str);

            // Restore normal font size for subsequent drawing.
            CFont::SetScale(baseScaleX, baseScaleY);
            CFont::SetScaleForCurrentlanguage(
                baseScaleX, baseScaleY);
#else
            CFont::PrintString(x, y, str);
#endif
        }
    }

    static inline void DrawFront(CMenuManager* _this) {
#ifdef GTASA
        // Dedicated Save Photo confirmation owns the visible UI.
        if (cameraPreviewActive && !IsNativeCameraSuccessPage(_this))
            return;
#endif
#ifdef GTASA
        // SKYUI_NATIVE_DELETE_V597: external native page may draw the safe
        // generic SkyUI tabs/helpers; never index aScreens with its page ID.
        if ((!KnownMenu(_this) && !IsNativeDeletePage(_this) && !IsNativeCameraSuccessPage(_this) && !IsNativePhotoRemovedPage(_this)) ||
            SCREEN_WIDTH <= 0 || SCREEN_HEIGHT <= 0) return;
#else
        if (!KnownMenu(_this) || SCREEN_WIDTH <= 0 || SCREEN_HEIGHT <= 0) return;
#endif
        if (timeToWaitBeforeStateChange == -1)
            return;

        if (_this->m_nPrefsLanguage != previousLanguage) {
#ifdef GTAVC
            updateItemPoly = true;
            updateBackPoly = true;
#endif
            UpdateText(_this);
            previousLanguage = _this->m_nPrefsLanguage;
        }

        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void*)rwFILTERLINEAR);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, (void*)rwBLENDSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void*)rwBLENDINVSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void*)FALSE);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);
        RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, (void*)rwTEXTUREADDRESSCLAMP);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void*)FALSE);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void*)FALSE);
        RwRenderStateSet(rwRENDERSTATETEXTUREPERSPECTIVE, (void*)FALSE);
        RwRenderStateSet(rwRENDERSTATESHADEMODE, (void*)rwSHADEMODEFLAT);

#ifdef GTAVC
        static float layoutWidth = 0, layoutHeight = 0, layoutAspect = 0;
        if (layoutWidth != SCREEN_WIDTH || layoutHeight != SCREEN_HEIGHT || layoutAspect != GetAspectRatio()) {
            layoutWidth = SCREEN_WIDTH; layoutHeight = SCREEN_HEIGHT; layoutAspect = GetAspectRatio();
            updateItemPoly = true;
            updateBackPoly = true;
        }
#endif
        if (SettingsActive()) {
#ifdef GTASA
            // Native SA frontend text has already been queued.
            // Flush it before SkyUI queues the settings overlay text.
            CFont::DrawFonts();
#endif
            DrawControllerSettings(_this);
            return;
        }

        // SKYUI_CONTROLS_HELPER_STAGE1_V1
        // Native SA draws Foot/Vehicle binding tables; SkyUI only adds prompts.
        if (_this->m_nCurrentMenuPage == MENUPAGE_KEYBOARD_CONTROLS) {
            if (skyMenuOptions.controlsHelperEnabled && currentInput == INPUT_STANDARD) {
                SetHelpText(0, "FE_HLPH");   // SELECT
                SetHelpText(1, "FE_HLPE");   // BACK, controller-layout aware
                SetHelpText(2, std::string());
                SetHelpText(3, std::string());
                SetHelpText(4, "FE_HLPG");   // UP/DOWN MOVE
                SetHelpText(5, std::string());
                DrawHelpText(_this);
            }
            return;
        }

        static bool wasControllerPage = false;
        const bool controllerPage = _this->m_nCurrentMenuPage == MENUPAGE_CONTROLLER_PS2;
        if (controllerPage && !wasControllerPage) frontendSprites.RetryMissing();
        wasControllerPage = controllerPage;
        if (controllerPage) DrawControllerScreen(_this);

#if defined(GTA3) && defined(LC01)
        if (_this->m_nCurrentMenuPage == MENUPAGE_STATS)
            DrawStats(_this);
#endif

        DrawHelpText(_this);

#if defined(GTA3) && defined(LC01)
        if (_this->m_nCurrentMenuPage == MENUPAGE_MAP && currentInput == INPUT_STANDARD)
            return;
#endif

#if defined(GTASA) || defined(GTA3)
#ifdef GTASA
        // Native page header is already drawn by onDrawStandardMenu.after.
        if (!IsNativeDeletePage(_this) && !IsNativeCameraSuccessPage(_this) && !IsNativePhotoRemovedPage(_this))
#endif
            DrawHeader(_this);
#endif

#ifdef GTASA
        // Full-screen SA map: keep map help/header, hide normal bottom tabs.
        if (_this->m_nCurrentMenuPage == MENUPAGE_MAP && currentInput == INPUT_STANDARD)
            return;
        // SKYUI_GALLERY_FULLVIEW2_V208_HIDE_TABS
        // DrawHelpText and DrawHeader already ran. Hide tabs only in Full View 2.
        // Keep the existing Full View 2 DELETE/BACK/SKIP/SCROLL helpers.
        if (_this->m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            galleryFullView && galleryFullView2 &&
            currentInput == INPUT_STANDARD && !cameraPreviewActive)
            return;
#endif
#ifdef GTASA
        // SKYUI_SAVE_SLOT_SHOW_GAME_TABS_V1
        // The save-slot list is a native submenu: show the same bottom
        // SkyUI tabs as the GAME menu, with protected input routing.
        // Keep confirmation/overwrite/save-progress pages unchanged.
        if (saveMenuActive &&
            _this->m_nCurrentMenuPage != MENUPAGE_CHOOSE_SAVE_SLOT)
            return;
#else
        if (saveMenuActive)
            return;
#endif

        CFont::SetAlphaFade(255);

#if defined(GTA3) || defined(GTAVC)
        CFont::SetPropOn();
        CFont::SetBackgroundOff();
#else
        CFont::SetProportional(true);
        #ifdef GTASA
        CFont::SetBackground(false, false);
#else
        CFont::SetBackground(false);
#endif
#endif
        CFont::SetWrapx(SCREEN_WIDTH);

#if defined GTA3 && !defined(LC01)
        CFont::SetDropShadowPosition(0);
        CFont::SetCentreOff();
        CFont::SetRightJustifyOff();
        CFont::SetFontStyle(0);
        CFont::SetScale(ScaleX(0.28f * skyMenuOptions.tabScale), ScaleY(0.54f * skyMenuOptions.tabScale));
#elif defined GTA3 && defined(LC01)
        CFont::SetDropShadowPosition(2);
        CFont::SetRightJustifyOff();
        CFont::SetCentreOff();
        CFont::SetFontStyle(2);
        CFont::SetScale(ScaleX(0.5f * skyMenuOptions.tabScale), ScaleY(1.0f * skyMenuOptions.tabScale));

        switch (_this->m_nPrefsLanguage) {
            case 1:
            case 2:
            case 3:
            case 4:
                CFont::SetScale(ScaleX(0.5f * skyMenuOptions.tabScale) * 0.8f, ScaleY(1.0f * skyMenuOptions.tabScale));
                break;
        }
#elif GTAVC
        CFont::SetDropShadowPosition(2);
        CFont::SetRightJustifyOff();
        CFont::SetCentreOff();
        CFont::SetFontStyle(2);
        CFont::SetScale(ScaleX(0.64f * skyMenuOptions.tabScale), ScaleY(1.0f * skyMenuOptions.tabScale));

        switch (_this->m_nPrefsLanguage) {
            case 1:
            case 2:
            case 3:
            case 4:
                CFont::SetScale(ScaleX(0.64f * skyMenuOptions.tabScale) * 0.8f, ScaleY(1.0f * skyMenuOptions.tabScale));
                break;
        }
#elif GTASA
        CFont::SetEdge(0);
        CFont::SetDropShadowPosition(0);
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetFontStyle(FONT_PRICEDOWN);
        CFont::SetScale(
    ScaleX(0.57f * skyMenuOptions.tabScale),
    ScaleY(1.0f * skyMenuOptions.tabScale)
);
CFont::SetScaleForCurrentlanguage(
    ScaleX(0.57f * skyMenuOptions.tabScale),
    ScaleY(1.0f * skyMenuOptions.tabScale)
);
#endif

#ifdef GTASA
        int32_t saVisibleTabCount = 0;

        for (uint32_t i = 0; i < tabs.size(); ++i) {
            if (IsTabAvailable(_this, i))
                ++saVisibleTabCount;
        }

        // Initial frontend: 5 tabs = 3 + 2.
        // Loaded game:      9 tabs = 5 + 4.
        const int32_t saFirstRowCount =
            (saVisibleTabCount <= 5) ? 3 : 5;

        auto GetSaRowWidth = [&](int32_t firstVisible, int32_t wantedCount) {
            float width = 0.0f;
            int32_t visibleIndex = 0;
            int32_t added = 0;

            for (uint32_t i = 0; i < tabs.size(); ++i) {
                if (!IsTabAvailable(_this, i))
                    continue;

                if (visibleIndex >= firstVisible && added < wantedCount) {
                    const plugin::char_t* str =
                        textLoader.Get(tabs.at(i).str);

                    if (added > 0)
                        width += ScaleX(TABS_SPACING);

                    width += GetSkyTabTrackedWidth(str);
                    ++added;
                }

                ++visibleIndex;

                if (added >= wantedCount)
                    break;
            }

            return width;
        };

        const int32_t saSecondRowCount =
            saVisibleTabCount - saFirstRowCount;

        float saFirstRowWidth =
            GetSaRowWidth(0, saFirstRowCount);

        float saSecondRowWidth =
            saSecondRowCount > 0
                ? GetSaRowWidth(saFirstRowCount, saSecondRowCount)
                : 0.0f;

        float totalWidth = saFirstRowWidth;
        float startX = (SCREEN_WIDTH - totalWidth) / 2.0f;
        float currentX = startX;
        float spacing = ScaleX(TABS_SPACING);
        float y = ScaleY(410.0f);

#elif defined(GTAVC)
        float widestRow = GetTotalTabsWidth(_this, 0);
        int visibleTabs = 0;

        for (size_t i = 0; i < tabs.size(); ++i) {
            if (IsTabAvailable(_this, i) && ++visibleTabs == 5) {
                widestRow = std::max(
                    widestRow,
                    GetTotalTabsWidth(_this, i)
                );
                break;
            }
        }

        const float reservedSpacing =
            ScaleX(TABS_SPACING * 3.0f);

        const float rowRoom =
            ScaleX(560.0f);

        if (widestRow > rowRoom && widestRow > reservedSpacing) {
            CFont::SetScale(
                ScaleX(0.64f * skyMenuOptions.tabScale) *
                (rowRoom - reservedSpacing) /
                (widestRow - reservedSpacing),
                ScaleY(1.0f * skyMenuOptions.tabScale)
            );
        }

        float totalWidth = GetTotalTabsWidth(_this, 0);
        float startX = (SCREEN_WIDTH - totalWidth) / 2.0f;
        float currentX = startX;
        float spacing = ScaleX(TABS_SPACING);
        float y = ScaleY(410.0f);

#else
        float totalWidth = GetTotalTabsWidth(_this, 0);
        float startX = (SCREEN_WIDTH - totalWidth) / 2.0f;
        float currentX = startX;
        float spacing = ScaleX(TABS_SPACING);
        float y = ScaleY(410.0f);
#endif

        int32_t count = 0;
        for (uint32_t i = 0; i < tabs.size(); i++) {
            if (!IsTabAvailable(_this, i))
                continue;

#if defined(GTA3) && !defined(LC01)
            currentX = ScaleXKeepCentered(tabs[count].x);
            y = ScaleY(tabs[count].y);
#elif defined(GTASA)
            if (count == saFirstRowCount) {
                totalWidth = saSecondRowWidth;
                startX = (SCREEN_WIDTH - totalWidth) / 2.0f;
                currentX = startX;
                y = ScaleY(432.0f);
            }
#else
            if (count == 4) { // second row
                totalWidth = GetTotalTabsWidth(_this, i);
                startX = (SCREEN_WIDTH - totalWidth) / 2;
                currentX = startX;
                y = ScaleY(432.0f);
            }
#endif

#ifdef GTASA
            const plugin::char_t* str =
                textLoader.Get(tabs.at(i).str);
#else
            const plugin::char_t* str =
                textLoader.Get(tabs.at(i).str);
#endif
#if defined(GTA3) && !defined(LC01)
            CFont::SetScale(ScaleX(0.28f * skyMenuOptions.tabScale), ScaleY(0.54f * skyMenuOptions.tabScale));
            const float naturalWidth = CFont::GetStringWidth(str, false);
            const float availableWidth = ScaleX(58.0f);
            if (naturalWidth > availableWidth)
                CFont::SetScale(ScaleX(0.28f * skyMenuOptions.tabScale) * availableWidth / naturalWidth, ScaleY(0.54f * skyMenuOptions.tabScale));
#endif
#ifdef GTASA
            const float strWidth = GetSkyTabTrackedWidth(str);
#else
            const float strWidth = CFont::GetStringWidth(str, false);
#endif
            DrawOneTab(_this, i, currentX, y, str);
#if !defined(GTA3) || defined(LC01)
            currentX += strWidth + spacing;
#endif
            count++;
        }
    }

    static inline void CheckForExternalScripts() {
        HMODULE h = nullptr;
#if defined(GTA3) && defined(GTA3_MENU_MAP)
        h = ModuleList().GetByPrefix(L"menumap");
        if (h) {
            menuMap = true;
        }
#elif defined(GTASA)
        h = ModuleList().GetByPrefix(L"modloader");
        if (h) {
            modLoader = true;
        }
#endif

}

    static inline void Init() {
#ifdef _DEBUG
        AllocConsole();
        freopen("conin$", "r", stdin);
        freopen("conout$", "w", stdout);
        freopen("conout$", "w", stderr);
        std::setvbuf(stdout, NULL, _IONBF, 0);
#endif
    }

    static inline std::vector<SafetyHookMid> retainedMidHooks;
    static bool InstallPreservingHook(uintptr_t address, std::initializer_list<uint8_t> expected, safetyhook::MidHookFn callback) {
        if (memcmp(reinterpret_cast<const void*>(address), expected.begin(), expected.size()) != 0) {
            return false;
        }
        auto hook = safetyhook::create_mid(reinterpret_cast<void*>(address), callback);
        if (!hook) return false;
        retainedMidHooks.emplace_back(std::move(hook));
        return true;
    }

    static inline void InstallPrivateText() {
        auto getText = [](CText*, uint32_t, const char* key) SKY_FASTCALL_LAMBDA -> const plugin::char_t* {
            if (const auto* nativeDelete = NativeDeletePageText(key))
                return nativeDelete;
            if (modLoader &&
                FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MODLOADER &&
                key) {

                static const struct {
                    const char* nativeKey;
                    const char* translatedKey;
                } translations[] = {
                    {"ML_F0EL", "SK_MLEL"},
                    {"ML_F0LF", "SK_MLLF"},
                    {"ML_F0LS", "SK_MLLS"},
                    {"ML_F0RR", "SK_MLRR"},
                    {"ML_F0RA", "SK_MLRA"},
                    {"ML_F0MM", "SK_MLMM"}
                };

                for (const auto& entry : translations) {
                    if (strcmp(key, entry.nativeKey) == 0)
                        return textLoader.Get(entry.translatedKey);
                }
            }

            return textLoader.Get(key);
        };


        for (uintptr_t site : SkyTextCalls) {
            const uint8_t opcode =
                *reinterpret_cast<const uint8_t*>(site);

            uintptr_t target = 0;

            if (opcode == 0xE8) {
                target =
                    site + 5 +
                    *reinterpret_cast<const int32_t*>(site + 1);
            }


            if (opcode != 0xE8)
                continue;

            if (target != SkyTextTarget)
                continue;

            plugin::patch::RedirectCall(
                site,
                LAMBDA(
                    const plugin::char_t*,
                    __fastcall,
                    getText,
                    CText*,
                    uint32_t,
                    const char*
                )
            );
        }

    }
    static inline void InitAfterRw() {
        if (initialised)
            return;

#ifdef GTASA
        aScreens = plugin::patch::Get<CMenuScreen*>(0x576B37 + 1);
#endif

        CheckForExternalScripts();

        // Install SkyUI-private text resolution before frontend text refresh.
        UpdateText(&FrontEndMenuManager);
        InstallPrivateText();

        static bool menuConfigured = false;
        if (!menuConfigured) {
        for (int i = 0; i < NUM_MENU_PAGES; i++) {
            for (int j = 0; j < NUM_ENTRIES; j++) {
#ifdef GTAVC
                if (aScreens[i].m_aEntries[j].m_nX != 0 && aScreens[i].m_aEntries[j].m_nAlign == 1) {
                    aScreens[i].m_aEntries[j].m_nX += 42;
                }

                if (i == MENUPAGE_STATS) {
                    aScreens[i].m_aEntries[j].m_nAction = MENUACTION_NOTHING;
                    aScreens[i].m_aEntries[j].m_nTargetMenu = MENUPAGE_NONE;
                    continue;
                }

#endif
#ifdef GTASA
                if (i == MENUPAGE_GALLERY) {
                    aScreens[i].m_aEntries[j].m_nAction = MENUACTION_NOTHING;
                    aScreens[i].m_aEntries[j].m_EntryName[0] = '\0';
                    aScreens[i].m_aEntries[j].m_nSaveSlot = 0;
                    aScreens[i].m_aEntries[j].m_nTargetMenu = MENUPAGE_NONE;
                }
#endif

                bool menuPage = true;

#ifndef GTAVC
                menuPage = i != MENUPAGE_CHOOSE_LOAD_SLOT && i != MENUPAGE_CHOOSE_DELETE_SLOT;
#endif

                if ((!strcmp(aScreens[i].m_aEntries[j].m_EntryName, "FEDS_TB") && menuPage) ||
                    (!strcmp(aScreens[i].m_aEntries[j].m_EntryName, "FET_DEF") && i != MENUPAGE_CONTROLLER_PC)) {
                    aScreens[i].m_aEntries[j].m_nAction = MENUACTION_NOTHING;
                    aScreens[i].m_aEntries[j].m_EntryName[0] = '\0';
                    aScreens[i].m_aEntries[j].m_nSaveSlot = 0;
                    aScreens[i].m_aEntries[j].m_nTargetMenu = MENUPAGE_NONE;
                }
            }
        }

#ifdef GTA3
        for (auto& it : tabs) {
            aScreens[it.targetPage].m_nPreviousPage = it.targetPage;
            aScreens[it.targetPage].m_nPreviousGamePage = it.targetPage;
        }

        aScreens[MENUPAGE_EXIT].m_nPreviousPage = MENUPAGE_NEW_GAME;
        aScreens[MENUPAGE_EXIT].m_nPreviousGamePage = MENUPAGE_NEW_GAME;

        aScreens[MENUPAGE_EXIT].m_nParentEntry = 3;
        aScreens[MENUPAGE_EXIT].m_nParentGameEntry = 3;
#else
        for (auto& it : tabs) {
            aScreens[it.targetPage].m_nPreviousPage = it.targetPage;
        }

        strcpy(aScreens[MENUPAGE_EXIT].m_ScreenName, "FEP_QUI");
        aScreens[MENUPAGE_EXIT].m_nPreviousPage = MENUPAGE_NEW_GAME;
        aScreens[MENUPAGE_EXIT].m_nParentEntry = 3;
#endif

#ifdef GTAVC
        aScreens[MENUPAGE_SOUND_SETTINGS].m_aEntries[4].m_nAction = MENUACTION_RADIO;
        strcpy(aScreens[MENUPAGE_SOUND_SETTINGS].m_aEntries[4].m_EntryName, "FEA_RSS");

        aScreens[MENUPAGE_SOUND_SETTINGS].m_aEntries[5].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_SOUND_SETTINGS].m_aEntries[5].m_EntryName[0] = '\0';
        aScreens[MENUPAGE_SOUND_SETTINGS].m_aEntries[6].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_SOUND_SETTINGS].m_aEntries[6].m_EntryName[0] = '\0';

        aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[8].m_nAlign = 1;
        aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[8].m_nX = 0;
        aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[8].m_nY = 0;
#endif

        strcpy(aScreens[MENUPAGE_NEW_GAME].m_ScreenName, "FEH_LOA");
        strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_ScreenName, "FEH_CON");

        aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nAction = MENUACTION_CHANGEMENU;
#ifdef GTA3
        strcpy(aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_EntryName, "FEM_QT");
#else
        strcpy(aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_EntryName, "FEP_QUI");
#endif
        aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nSaveSlot = 0;
        aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nTargetMenu = MENUPAGE_EXIT;
#if defined(GTASA) || defined(GTAVC)
        aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nX = 0;
        aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nY = 0;

#ifdef GTAVC
        aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nAlign = 0;
#else
        aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nAlign = 1;
#endif
#endif

#ifdef GTA3
        strcpy(aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_EntryName, "FET_LAN");
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nAction = MENUACTION_CHANGEMENU;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nTargetMenu = MENUPAGE_LANGUAGE_SETTINGS;

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nPreviousPage = MENUPAGE_DISPLAY_SETTINGS;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nPreviousGamePage = MENUPAGE_DISPLAY_SETTINGS;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nParentEntry = 8;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nParentGameEntry = 8;

#ifdef LC01
        strcpy(aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_EntryName, "FET_LAN");
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nAction = MENUACTION_CHANGELANG;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nTargetMenu = MENUPAGE_NONE;

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[0].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[0].m_EntryName[0] = '\0';

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[1].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[1].m_EntryName[0] = '\0';

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[2].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[2].m_EntryName[0] = '\0';

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[3].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[3].m_EntryName[0] = '\0';

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[4].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[4].m_EntryName[0] = '\0';

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[5].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[5].m_EntryName[0] = '\0';

        aScreens[MENUPAGE_SKIN_SELECT].m_aEntries[0].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_SKIN_SELECT].m_aEntries[0].m_EntryName[0] = '\0';
#endif
#elif GTAVC
        strcpy(aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_EntryName, "FEH_LAN");
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nAction = MENUACTION_CHANGEMENU;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nTargetMenu = MENUPAGE_LANGUAGE_SETTINGS;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nX = 320;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nY = 290;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nAlign = 0;

        strcpy(aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[9].m_EntryName, "FEH_SEC");
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[9].m_nAction = MENUACTION_SWITCH_DISPLAY_ADVANCED;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[9].m_nTargetMenu = 0;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[9].m_nX = 0;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[9].m_nY = 0;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[9].m_nAlign = 0;

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nPreviousPage = MENUPAGE_DISPLAY_SETTINGS;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nParentEntry = 8;
#elif GTASA
        strcpy(aScreens[MENUPAGE_GALLERY].m_ScreenName, "FEH_GAL");
        aScreens[MENUPAGE_GALLERY].m_nPreviousPage = MENUPAGE_GALLERY;

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nPreviousPage = MENUPAGE_DISPLAY_SETTINGS;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nParentEntry = 6;

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[0].m_nAction = MENUACTION_LANG_ENG;
        strcpy(aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[0].m_EntryName, "FEL_ENG");
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[0].m_nX = 320;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[0].m_nY = 140;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[0].m_nAlign = 0;

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[1].m_nAction = MENUACTION_LANG_FRE;
        strcpy(aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[1].m_EntryName, "FEL_FRE");
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[1].m_nX = 0;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[1].m_nY = 0;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[1].m_nAlign = 0;

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[2].m_nAction = MENUACTION_LANG_GER;
        strcpy(aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[2].m_EntryName, "FEL_GER");
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[2].m_nX = 0;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[2].m_nY = 0;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[2].m_nAlign = 0;

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[3].m_nAction = MENUACTION_LANG_ITA;
        strcpy(aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[3].m_EntryName, "FEL_ITA");
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[3].m_nX = 0;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[3].m_nY = 0;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[3].m_nAlign = 0;

        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[4].m_nAction = MENUACTION_LANG_SPA;
        strcpy(aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[4].m_EntryName, "FEL_SPA");
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[4].m_nX = 0;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[4].m_nY = 0;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[4].m_nAlign = 0;


        // Graphics is exposed as its own SkyUI tab rather than through
        // the old ADVANCED row on Display.
        strcpy(aScreens[MENUPAGE_DISPLAY_ADVANCED].m_ScreenName, "SK_GRA");
        aScreens[MENUPAGE_DISPLAY_ADVANCED].m_nParentEntry = 0;

        // Insert ASPECT RATIO after CUTSCENE BORDERS while preserving
        // the native Advanced Graphics options that follow it.
        for (int32_t i = 6; i >= 3; --i) {
            memcpy(
                &aScreens[MENUPAGE_DISPLAY_ADVANCED].m_aEntries[i + 1],
                &aScreens[MENUPAGE_DISPLAY_ADVANCED].m_aEntries[i],
                sizeof(CMenuScreen::CMenuEntry)
            );
        }

        strcpy(
            aScreens[MENUPAGE_DISPLAY_ADVANCED].m_aEntries[3].m_EntryName,
            "SK_ASPR"
        );
        aScreens[MENUPAGE_DISPLAY_ADVANCED].m_aEntries[3].m_nAction =
            MENUACTION_SKYUI_ASPECT;
        aScreens[MENUPAGE_DISPLAY_ADVANCED].m_aEntries[3].m_nTargetMenu =
            MENUPAGE_NONE;
        aScreens[MENUPAGE_DISPLAY_ADVANCED].m_aEntries[3].m_nX = 0;
        aScreens[MENUPAGE_DISPLAY_ADVANCED].m_aEntries[3].m_nY = 0;
        aScreens[MENUPAGE_DISPLAY_ADVANCED].m_aEntries[3].m_nAlign = 1;

        strcpy(aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_EntryName, "SKLANG");
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nAction = MENUACTION_CHANGELANG;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nTargetMenu = MENUPAGE_NONE;
        // Language: normal left-hand Display list.
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nX = 0;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nY = 0;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nAlign = 1;

        // Hide the old ADVANCED link. The native advanced page itself is
        // preserved and is reached through TAB_GRA.
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_EntryName[0] = '\0';
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nTargetMenu = MENUPAGE_NONE;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nX = 0;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nY = 0;
        // Load Game uses the normal SkyUI BACK helper.
        // Disable the redundant native CANCEL menu entry.
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_EntryName[0] = '\0';
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nTargetMenu = MENUPAGE_NONE;
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nSaveSlot = 0;
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nAlign = 0;
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nX = 0;
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nY = 0;

        strcpy(aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_EntryName, "FESZ_CA");
        aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_nAlign = 0;
        aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_nX = 0;
        aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_nY = 0;

        // SKYUI_SAVE_SLOT_HIDE_NATIVE_CANCEL_V1
        // The existing SELECT/BACK helper provides the return action.
        // Hide only the redundant SAVE-slot CANCEL entry (index 9).
        // Leave DELETE's native CANCEL and all eight save slots alone.
        aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_EntryName[0] = '\0';
        aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_nTargetMenu = MENUPAGE_NONE;
        aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_nSaveSlot = 0;
        aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_nAlign = 0;
        aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_nX = 0;
        aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_nY = 0;
#endif


        // STAGE3H_STANDALONE_CONTROLLER_MENU
        //
        // Match the Controller-PC structure used when GInput is present:
        //
        //   0 - Redefine Controls
        //   1 - Mouse Settings
        //   2 - Controller
        //   3 - Restore Defaults
        //
        // Keep Mouse and Controller as genuinely separate menu pages.

#ifdef GTASA
        // Redefine Controls
        strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].m_EntryName, "FEC_RED");
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].m_nTargetMenu = MENUPAGE_REDEFINE_CONTROLS;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].m_nAction = MENUACTION_CHANGEMENU;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].m_nSaveSlot = 11;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].pad = 0;

        // Mouse Settings
        strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_EntryName, "FEC_MOU");
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nTargetMenu = MENUPAGE_MOUSE_SETTINGS;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nAction = MENUACTION_CHANGEMENU;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nSaveSlot = 11;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].pad = 0;

        // Controller / Gamepad
        strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_EntryName, "SKCTRL");
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nTargetMenu = MENUPAGE_CONTROLLER_PS2;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nAction = MENUACTION_CHANGEMENU;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nSaveSlot = 11;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].pad = 0;

        // Restore Defaults
        strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_EntryName, "FET_DEF");
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_nTargetMenu = MENUPAGE_NONE;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_nAction = MENUACTION_RESTOREDEF;
#else
        // Existing non-SA behavior.
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nTargetMenu = MENUPAGE_MOUSE_SETTINGS;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nAction = MENUACTION_CHANGEMENU;

        strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_EntryName, "FET_CTL");
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nTargetMenu = MENUPAGE_CONTROLLER_PS2;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nAction = MENUACTION_CHANGEMENU;

        strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_EntryName, "FET_DEF");
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_nTargetMenu = MENUPAGE_NONE;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_nAction = MENUACTION_RESTOREDEF;
#endif

#ifdef GTAVC
        // Preserve the original VC Controller-PC positioning.
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].m_nX = 320;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].m_nY = 160;

        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nX = 0;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nY = 0;

        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nX = 0;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nY = 0;

        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_nX = 0;
        aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_nY = 0;
#endif

#ifdef GTASA
        // STAGE3H_CONTROLLER_PC_VISUAL_LAYOUT
        //
        // Standalone layout matching the GInput-style Controller menu:
        //
        //   Redefine Controls
        //   Mouse Settings
        //   Controller
        //   Restore Defaults
        //
        // All four entries use real coordinates so none can be suppressed
        // by SkyUI/native zero-position handling.

        for (int i = 0; i < 4; ++i) {
            auto& entry = aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[i];

            entry.m_nX = 72;
            entry.m_nY = 160 + (i * 32);
            entry.m_nAlign = 1;
        }
#endif

        aScreens[MENUPAGE_KEYBOARD_CONTROLS].m_nParentEntry = 0;
#ifdef GTA3
        aScreens[MENUPAGE_KEYBOARD_CONTROLS].m_nParentGameEntry = 0;
#endif
        aScreens[MENUPAGE_MOUSE_SETTINGS].m_nParentEntry = 1;

#ifdef GTA3
        aScreens[MENUPAGE_MOUSE_SETTINGS].m_nParentGameEntry = 1;
#endif

        aScreens[MENUPAGE_CONTROLLER_PS2] = {};
        aScreens[MENUPAGE_CONTROLLER_PS2].m_nParentEntry = 2;
#ifdef GTA3
        aScreens[MENUPAGE_CONTROLLER_PS2].m_nParentGameEntry = 2;
#endif

        aScreens[MENUPAGE_CONTROLLER_PS2].m_nPreviousPage = MENUPAGE_CONTROLLER_PC;

#ifdef GTA3
        aScreens[MENUPAGE_CONTROLLER_PS2].m_nPreviousGamePage = MENUPAGE_CONTROLLER_PC;
#endif

        strcpy(aScreens[MENUPAGE_CONTROLLER_PS2].m_ScreenName, "FET_CTL");
        strcpy(aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_EntryName, "FEC_CCF");
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nAction = MENUACTION_CONTROLLER_CONFIG;
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nTargetMenu = MENUPAGE_NONE;

        strcpy(aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[1].m_EntryName, "FEC_CDP");
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[1].m_nAction = MENUACTION_CONTROLLER_DISPLAY;
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[1].m_nTargetMenu = MENUPAGE_NONE;

        strcpy(aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[2].m_EntryName, "FEC_VIB");
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[2].m_nAction = MENUACTION_CONTROLLER_VIBRATION;
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[2].m_nTargetMenu = MENUPAGE_NONE;

#if defined(GTAVC) || defined(GTASA)
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nX = 40;
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nY = 76;
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nAlign = 1;

        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[1].m_nX = 0;
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[1].m_nY = 0;
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[1].m_nAlign = 1;

        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[2].m_nX = 0;
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[2].m_nY = 0;
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[2].m_nAlign = 1;

#ifdef GTAVC
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nX += 42;
#else
        // Explicit compact rows end before the diagram labels at y=165.
        for (int i = 0; i < 3; ++i) {
            aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[i].m_nX = 40;
            aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[i].m_nY = 90 + i * 24;
        }
#endif

#endif

#if defined(GTA3) && defined(GTA3_MENU_MAP)
        if (!menuMap) {
            aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_EntryName[0] = '\0';
            aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nAction = MENUACTION_NOTHING;
            aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nTargetMenu = MENUPAGE_NONE;
        }
#endif

#ifdef GTASA
        // ModLoader is accessed through F1 instead of a visible Game-menu row.
        aScreens[MENUPAGE_NEW_GAME].m_aEntries[4].m_EntryName[0] = '\0';
        aScreens[MENUPAGE_NEW_GAME].m_aEntries[4].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_NEW_GAME].m_aEntries[4].m_nTargetMenu = MENUPAGE_NONE;
#endif

        menuConfigured = true;
        }

        frontendSprites.Clear();
        const std::string frontendDirectory = PLUGIN_PATH("SkyUI\\frontend");
#define SKY_LOAD(store, directory, name) store.Load(directory, #name, sky_png_##name, sizeof(sky_png_##name))
#ifdef GTASA
        SKY_LOAD(frontendSprites, frontendDirectory, CONTROLLER_PS2);
#else
        SKY_LOAD(frontendSprites, frontendDirectory, fe_controller);
        SKY_LOAD(frontendSprites, frontendDirectory, fe_arrows1);
        SKY_LOAD(frontendSprites, frontendDirectory, fe_arrows2);
        SKY_LOAD(frontendSprites, frontendDirectory, fe_arrows3);
        SKY_LOAD(frontendSprites, frontendDirectory, fe_arrows4);
#endif

#ifdef GTASA
        hudSprites.Clear();
        const std::string hudDirectory = PLUGIN_PATH("SkyUI\\hud");
        SKY_LOAD(hudSprites, hudDirectory, SkipHigh);
        SKY_LOAD(hudSprites, hudDirectory, SkipIcon);

        // SkyUI frontend helper textures from models\fronten_SkyUI.txd.
        skyFrontendTxdAvailable = false;
        skyFrontendTxdSlot = -1;

        const char* skyFrontendTxdPath =
            GAME_PATH((char*)"models\\fronten_SkyUI.txd");

        {
            skyFrontendTxdSlot =
                CTxdStore::AddTxdSlot("skyui_fronten_helpers");

            if (
                skyFrontendTxdSlot != -1 &&
                CTxdStore::LoadTxd(
                    skyFrontendTxdSlot,
                    skyFrontendTxdPath)
            ) {
                CTxdStore::AddRef(skyFrontendTxdSlot);
                CTxdStore::PushCurrentTxd();
                CTxdStore::SetCurrentTxd(skyFrontendTxdSlot);

                skyPs3SelectSprite.SetTexture("x360_back");

                CTxdStore::PopCurrentTxd();
                skyFrontendTxdAvailable = true;
            }
        }

        // Optional keyboard/mouse button textures from models\pcbtns.txd.
        // Keep the existing text helpers when the TXD cannot be loaded.
        pcbtnsAvailable = false;
        pcbtnsTxdSlot = -1;

        // SKYUI_PCBTNS_MODULE_PATH_V1
        // Prefer models\pcbtns.txd beside the loaded SkyUI.asi.
        // Fall back to the GTA models directory.
        char skyModulePath[MAX_PATH] = {};
        HMODULE skyModule = nullptr;

        const BOOL foundSkyModule = GetModuleHandleExA(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCSTR>(&pcbtnsAvailable),
            &skyModule);

        std::string pcbtnsPath;

        if (foundSkyModule &&
            GetModuleFileNameA(
                skyModule,
                skyModulePath,
                MAX_PATH) != 0) {

            std::string directory(skyModulePath);
            const size_t separator =
                directory.find_last_of("\\/");

            if (separator != std::string::npos) {
                directory.resize(separator + 1);

                const std::string localPath =
                    directory + "models\\pcbtns.txd";

                if (plugin::FileExists(localPath.c_str()))
                    pcbtnsPath = localPath;
            }
        }

        if (pcbtnsPath.empty()) {
            pcbtnsPath =
                GAME_PATH((char*)"models\\pcbtns.txd");
        }

        if (plugin::FileExists(pcbtnsPath.c_str())) {
            pcbtnsTxdSlot = CTxdStore::AddTxdSlot("skyui_pcbtns");

            if (pcbtnsTxdSlot != -1 && CTxdStore::LoadTxd(pcbtnsTxdSlot, pcbtnsPath.c_str())) {
                CTxdStore::AddRef(pcbtnsTxdSlot);
                CTxdStore::PushCurrentTxd();
                CTxdStore::SetCurrentTxd(pcbtnsTxdSlot);

                for (int32_t i = 0; i < NUM_PC_BTNS; ++i)
                    pcbtnsSprites[i].SetTexture((char*)pcbtnsSpritesNames[i]);

                CTxdStore::PopCurrentTxd();
                pcbtnsAvailable = true;
            }
        }
        // Controller button textures supplied by GInput.
        x360btnsAvailable = false;
        ps3btnsAvailable = false;
        x360btnsTxdSlot = -1;
        ps3btnsTxdSlot = -1;

        const char* x360btnsPath =
            GAME_PATH((char*)"models\\x360btns.txd");

        // Do not pre-check the physical GTA root path here.
        // CTxdStore::LoadTxd() must get the models request so ModLoader
        // can resolve GInput's models\x360btns.txd.
        {
            x360btnsTxdSlot =
                CTxdStore::AddTxdSlot("skyui_x360btns");

            if (
                x360btnsTxdSlot != -1 &&
                CTxdStore::LoadTxd(
                    x360btnsTxdSlot,
                    x360btnsPath)
            ) {
                CTxdStore::AddRef(x360btnsTxdSlot);
                CTxdStore::PushCurrentTxd();
                CTxdStore::SetCurrentTxd(x360btnsTxdSlot);

                for (
                    int32_t i = 0;
                    i < NUM_CONTROLLER_BTNS;
                    ++i
                ) {
                    x360btnsSprites[i].SetTexture(
                        (char*)controllerBtnSpriteNames[i]);
                }

                CTxdStore::PopCurrentTxd();
                x360btnsAvailable = true;
            }
        }

        const char* ps3btnsPath =
            GAME_PATH((char*)"models\\ps3btns.txd");

        // Do not pre-check the physical GTA root path here.
        // CTxdStore::LoadTxd() must get the models request so ModLoader
        // can resolve GInput's models\ps3btns.txd.
        {
            ps3btnsTxdSlot =
                CTxdStore::AddTxdSlot("skyui_ps3btns");

            if (
                ps3btnsTxdSlot != -1 &&
                CTxdStore::LoadTxd(
                    ps3btnsTxdSlot,
                    ps3btnsPath)
            ) {
                CTxdStore::AddRef(ps3btnsTxdSlot);
                CTxdStore::PushCurrentTxd();
                CTxdStore::SetCurrentTxd(ps3btnsTxdSlot);

                for (
                    int32_t i = 0;
                    i < NUM_CONTROLLER_BTNS;
                    ++i
                ) {
                    ps3btnsSprites[i].SetTexture(
                        (char*)controllerBtnSpriteNames[i]);
                }

                CTxdStore::PopCurrentTxd();
                ps3btnsAvailable = true;
            }
        }
#endif

#undef SKY_LOAD
#ifdef GTASA
        if (!GalleryDirectory().empty()) {
            std::error_code ec;
            std::filesystem::create_directories(GalleryDirectory(), ec);
            if (ec) galleryStatus = "Could not create Gallery folder";
        }
#endif
        initialised = true;
    }

    static inline void SetFocus() {
        HWND wnd = RsGlobal.ps->window;
        if (wnd)
            PostMessage(wnd, WM_SETFOCUS, 0, 0);
    }

    static inline void Shutdown() {
        if (!initialised)
            return;

#ifdef GTASA
        GalleryShutdown();
#endif

        frontendSprites.Clear();

#ifdef GTASA
        hudSprites.Clear();
#endif

        menuSettings.active = false; settingsNavigation.Reset();

        initialised = false;
    }

    static inline void UpdateText(CMenuManager* _this) {
        textLoader.Clear();

        std::string path = PLUGIN_PATH("SkyUI\\text\\");
        std::string lang = "american.txt";
        switch (_this->m_nPrefsLanguage) {
            case 1:
                lang = "french.txt";
                break;
            case 2:
                lang = "german.txt";
                break;
            case 3:
                lang = "italian.txt";
                break;
            case 4:
                lang = "spanish.txt";
                break;
        };

        path += lang;

        textLoader.Load(PLUGIN_PATH("SkyUI\\text\\american.txt"));
        if (lang != "american.txt") textLoader.Load(path);
    }

    static inline void Clear(CMenuManager* _this, bool run = false) {
        menuSettings.active = false; settingsNavigation.Reset();
        if (saveMenuActive)
            currentInput = INPUT_STANDARD;
        else
            currentInput = INPUT_TAB;

#if defined(GTAVC) || (defined(GTA3) && defined(LC01))
        if (!_this->m_bGameNotLoaded && !saveMenuActive)
            currentTab = TAB_MAP;
#elif GTASA
        if (!_this->m_bGameNotLoaded && !saveMenuActive)
            currentTab = TAB_MAP;
#endif
        menuOffsetX = DEFAULT_SCREEN_WIDTH;
        menuAlpha = 0;
        previousTimeInMilliseconds = CTimer::m_snTimeInMillisecondsPauseMode;
        previousMenuEntry = -1;
#ifdef GTAVC
        updateItemPoly = true;
#endif

        if (run) {
            ChangeState(STATE_OPENING);
        }
        else
            ChangeState(STATE_NONE);

        if (_this->m_nCurrentMenuPage != GetTargetPage())
            SwitchMenuPage(_this, GetTargetPage(), true);

#ifdef GTASA
        _this->m_bStandardInput = (currentInput == INPUT_STANDARD);
        scanGalleryPhotos = true;
#endif

#if (defined(GTA3) && defined(LC01)) || defined(GTAVC)
        currPlayerSkinPage = 0;
        currPlayerSkin = 0;
        playerSkinAnim = false;
#endif

        justEnteredTab = false;

        statsScrollY = 0.0f;

#ifdef GTAVC
        RestoreAllScreenHacks(_this, true);
#endif
    }

#ifdef GTASA
    static inline std::filesystem::path galleryDirectory;
    static inline std::string galleryStatus;

    static inline const std::filesystem::path& GalleryDirectory() {
        if (galleryDirectory.empty()) {
            // Respect redirected user-file folders and restore both directory states.
            const std::string previousGameDir = CFileMgr::ms_dirName;
            wchar_t previousCwd[32768];
            const DWORD n = GetCurrentDirectoryW(32768, previousCwd);
            if (!n || n >= 32768) return galleryDirectory;
            CFileMgr::SetDirMyDocuments();
            std::error_code ec;
            auto dir = std::filesystem::current_path(ec);
            if (!ec) galleryDirectory = dir / L"Gallery";
            strcpy_s(CFileMgr::ms_dirName, DIRNAMELENGTH, previousGameDir.c_str());
            SetCurrentDirectoryW(previousCwd);
        }
        return galleryDirectory;
    }

    static inline void GalleryShutdown() {
        for (auto& it : galleryPhotos) {
            if (it.texture) RwTextureDestroy(it.texture);
        }
        galleryPhotos.clear();
        numGalleryPhotos = 0;
        currentGalleryPhoto = 0;
        galleryFullView = false;
        galleryFullView2 = false; // V207: avoid stale state after Gallery teardown
        galleryDeleteConfirmActive = false;
        galleryDeleteChoiceYes = false;
        galleryConsumeNativeInputFrame = false;
        galleryDeleteTargetPath.clear();
    }

    static inline bool ProcessGalleryDeletePic(CMenuManager*) {
        if (currentGalleryPhoto < 0 || currentGalleryPhoto >= numGalleryPhotos || GalleryDirectory().empty()) return false;
        std::error_code ec;
        const auto path = galleryPhotos[currentGalleryPhoto].path;
        const bool removed = std::filesystem::remove(path, ec);
        galleryStatus = ec ? "Could not delete photograph" : removed ? "Photograph deleted" : "Photograph no longer exists";
        scanGalleryPhotos = true;
        galleryDeleteTimer = CTimer::m_snTimeInMillisecondsPauseMode + 500;
        return !ec && removed;
    }

    // SKYUI_NATIVE_DELETE_V598: delete only discovered photographs inside
    // GalleryDirectory(), never arbitrary files outside the Gallery directory.
    static inline bool ProcessGalleryDeleteAll(CMenuManager*) {
        const auto galleryDir = GalleryDirectory().lexically_normal();
        if (galleryDir.empty()) return false;
        int removed = 0, failed = 0;
        for (const auto& photo : galleryPhotos) {
            const auto path = photo.path.lexically_normal();
            if (path.parent_path() != galleryDir) { ++failed; continue; }
            std::error_code ec;
            if (std::filesystem::remove(path, ec)) ++removed;
            else ++failed;
        }
        galleryStatus = std::to_string(removed) + " photographs deleted";
        if (failed) galleryStatus += "; " + std::to_string(failed) + " not deleted";
        scanGalleryPhotos = true;
        galleryDeleteTimer = CTimer::m_snTimeInMillisecondsPauseMode + 500;
        return removed > 0 && failed == 0;
    }

    // SKYUI_GALLERY_CONFIRM_MOUSE_CURSOR_V2
    // SKYUI_GALLERY_MODAL_LAYOUT_V54: shared row positions with renderer.
    static inline CRect GalleryDeleteChoiceHitbox(bool yes) {
        const float cx = SCREEN_WIDTH * 0.5f;
        const float cy = ScaleY(240.0f);
        const float height = std::min(
            ScaleY(152.0f), SCREEN_HEIGHT - ScaleY(40.0f));
        const float top = cy - height * 0.5f;
        const float rowY = top + ScaleY(yes ? 100.0f : 80.0f);
        return CRect(
            cx - ScaleX(92.0f), rowY - ScaleY(9.0f),
            cx + ScaleX(92.0f), rowY + ScaleY(18.0f));
    }

    static inline void ProcessGallery(CMenuManager* _this) {
        // SKYUI_CAMERA_SAVE_CONFIRM_V19_INPUT
        if (cameraPreviewActive) {
            // SKYUI_CAMERA_SAVE_SUCCESS_V20_INPUT
            if (cameraPreviewSaveSuccessActive) {
                galleryConsumeNativeInputFrame = true;
                if (GetEnter()) {
                    CameraPreviewTrace("V20_OK_PRESSED");
                    cameraPreviewSaveSuccessActive = false;
                    cameraSaveConfirmPath.clear();
                    EscTab(_this, false); // Existing V1.8 close-to-game logic
                }
                return;
            }
            galleryConsumeNativeInputFrame = true;

            const bool chooseYes = GetEnter();
            const bool chooseNo = GetEsc();

            if (!chooseYes && !chooseNo)
                return;

            if (chooseNo) {
                std::error_code ec;

                const auto root =
                    std::filesystem::weakly_canonical(
                        GalleryDirectory(), ec);

                if (ec) {
                    CameraPreviewTrace("V19_INVALID_GALLERY_PATH");
                    galleryStatus = "Could not verify Gallery path";
                    return;
                }

                ec.clear();
                const auto target =
                    std::filesystem::weakly_canonical(
                        cameraSaveConfirmPath, ec);

                // Protect all other Gallery photographs.
                if (ec ||
                    cameraSaveConfirmPath.empty() ||
                    target.parent_path() != root ||
                    target.extension() != ".jpg") {
                    CameraPreviewTrace("V19_DISCARD_REJECTED");
                    galleryStatus = "Could not verify captured photograph";
                    return;
                }

                ec.clear();
                const bool removed =
                    std::filesystem::remove(target, ec);

                if (ec || !removed) {
                    CameraPreviewTrace("V19_DISCARD_FAILED");
                    galleryStatus = "Could not discard photograph";
                    return;
                }

                CameraPreviewTrace("V19_PHOTO_DISCARDED");
            }
            else {
                CameraPreviewTrace("V19_PHOTO_SAVED");
                // SKYUI_CAMERA_SAVE_SUCCESS_V20_FLOW
                cameraPreviewSaveSuccessActive = true;
                // Native page only when ModLoader's shared page registry is valid.
                // Fall back to the working V2.0.1 overlay otherwise.
                if (TryRegisterNativeCameraSuccessPage()) {
                    currentInput = INPUT_STANDARD;
                    _this->m_bStandardInput = true;
                    _this->SwitchToNewScreen(skyNativeCameraSuccessPageId);
                    _this->m_nCurrentMenuEntry = skyNativeDeleteYesRow;
                    _this->m_nHoverOption = skyNativeDeleteYesRow;
                    CameraPreviewTrace("V202_NATIVE_PAGE_OPENED");
                } else {
                    CameraPreviewTrace("V202_NATIVE_UNAVAILABLE_FALLBACK");
                }
                ClearInput();
                return; // Keep frontend alive until OK
            }

            cameraSaveConfirmPath.clear();

            // V1.8 already knows how to close Camera Preview.
            EscTab(_this, false);
            return;
        }

        // SKYUI_GALLERY_DELETE_CONFIRM_V1
        galleryConsumeNativeInputFrame = false;
        if (numGalleryPhotos <= 0 ||
            galleryDeleteTimer > CTimer::m_snTimeInMillisecondsPauseMode)
            return;
        galleryDeleteTimer = 0;

        CPad* pad = CPad::GetPad(0);
        if (!pad) return;

        // Modal owns input, including live frontend mouse coordinates.
        if (galleryDeleteConfirmActive) {
            galleryConsumeNativeInputFrame = true;
            UpdateMouse(_this); // The normal menu path skips updates while hovered.

            const bool click = pad->NewMouseControllerState.lmb &&
                               !pad->OldMouseControllerState.lmb;
            const bool mouseMoved =
                _this->m_nMousePosX != _this->m_nMouseOldPosX ||
                _this->m_nMousePosY != _this->m_nMouseOldPosY;
            int hoveredChoice = -1;
            if (_this->m_bShowMouse) {
                const float mx = static_cast<float>(_this->m_nMousePosX);
                const float my = static_cast<float>(_this->m_nMousePosY);
                const CRect noRect = GalleryDeleteChoiceHitbox(false);
                const CRect yesRect = GalleryDeleteChoiceHitbox(true);
                if (mx >= noRect.left && mx <= noRect.right &&
                    my >= noRect.top && my <= noRect.bottom)
                    hoveredChoice = 0;
                else if (mx >= yesRect.left && mx <= yesRect.right &&
                         my >= yesRect.top && my <= yesRect.bottom)
                    hoveredChoice = 1;
            }

            if (GetEsc() || GetEscGamePadOnly()) {
                galleryDeleteConfirmActive = false;
                galleryDeleteTargetPath.clear();
                ClearInput();
                return;
            }
            if (GetUp())
                galleryDeleteChoiceYes = false;
            else if (GetDown())
                galleryDeleteChoiceYes = true;

            // Mouse movement changes selection; a stationary mouse never
            // overrides the choice made with keyboard or controller.
            if (hoveredChoice >= 0 && (mouseMoved || click))
                galleryDeleteChoiceYes = hoveredChoice == 1;

            const bool confirm = GetEnter() || (click && hoveredChoice >= 0);
            if (confirm) {
                const bool validTarget =
                    currentGalleryPhoto >= 0 &&
                    currentGalleryPhoto < numGalleryPhotos &&
                    galleryPhotos[currentGalleryPhoto].path == galleryDeleteTargetPath;
                const bool performDelete = galleryDeleteChoiceYes && validTarget;
                galleryDeleteConfirmActive = false;
                galleryDeleteTargetPath.clear();
                if (performDelete)
                    ProcessGalleryDeletePic(_this);
                ClearInput();
            }
            return;
        }
        const bool deleteKey =
            (pad->NewKeyState.del && !pad->OldKeyState.del) ||
            (pad->NewState.Select && !pad->OldState.Select);
        // SKYUI_GALLERY_V211: Full View 1 must never trigger deletion.
        if (deleteKey && (!galleryFullView || galleryFullView2) &&
            currentGalleryPhoto >= 0 &&
            currentGalleryPhoto < numGalleryPhotos) {
            // SKYUI_NATIVE_DELETE_PAGE_V593: opt-in native navigation test.
            // YES and NO both navigate back, with NO file deletion enabled.
            if (NativeDeleteTestEnabled() && TryRegisterNativeDeleteTestPage()) {
                galleryDeleteTargetPath = galleryPhotos[currentGalleryPhoto].path;
                galleryDeleteConfirmActive = false;
                galleryDeleteChoiceYes = false;
                galleryConsumeNativeInputFrame = true;
                currentInput = INPUT_STANDARD;
                _this->m_bStandardInput = true;
                skyNativeDeleteScope = 0;
                _this->SwitchToNewScreen(skyNativeDeleteChoicePageId);
                _this->m_nCurrentMenuEntry = skyNativeDeleteNoRow;
                _this->m_nHoverOption = skyNativeDeleteNoRow;
                ClearInput();
                return;
            }
            galleryDeleteConfirmActive = true;
            galleryDeleteChoiceYes = false;
            galleryDeleteTargetPath = galleryPhotos[currentGalleryPhoto].path;
            galleryConsumeNativeInputFrame = true;
            ClearInput();
            return;
        }

        // SKYUI_GALLERY_FULLVIEW2_V206_NAVIGATION
        if (galleryFullView2 && !cameraPreviewActive) {
            if (numGalleryPhotos > 1) {
                const bool skipBack =
                    (pad->NewKeyState.pgup && !pad->OldKeyState.pgup) ||
                    (pad->NewState.LeftShoulder1 && !pad->OldState.LeftShoulder1);
                const bool skipForward =
                    (pad->NewKeyState.pgdn && !pad->OldKeyState.pgdn) ||
                    (pad->NewState.RightShoulder1 && !pad->OldState.RightShoulder1);
                if (skipBack)
                    currentGalleryPhoto = (currentGalleryPhoto + numGalleryPhotos - (6 % numGalleryPhotos)) % numGalleryPhotos;
                else if (skipForward)
                    currentGalleryPhoto = (currentGalleryPhoto + 6) % numGalleryPhotos;
                else if (GetLeft())
                    currentGalleryPhoto = (currentGalleryPhoto + numGalleryPhotos - 1) % numGalleryPhotos;
                else if (GetRight())
                    currentGalleryPhoto = (currentGalleryPhoto + 1) % numGalleryPhotos;
            }
            return;
        }

        // SKYUI_CAMERA_PREVIEW_V14_NAVIGATION
        if (cameraPreviewActive) {
            galleryFullView = true;

            if (numGalleryPhotos > 1) {
                const bool skipBack =
                    (pad->NewKeyState.pgup &&
                     !pad->OldKeyState.pgup) ||
                    (pad->NewState.LeftShoulder1 &&
                     !pad->OldState.LeftShoulder1);

                const bool skipForward =
                    (pad->NewKeyState.pgdn &&
                     !pad->OldKeyState.pgdn) ||
                    (pad->NewState.RightShoulder1 &&
                     !pad->OldState.RightShoulder1);

                if (skipBack) {
                    currentGalleryPhoto =
                        (currentGalleryPhoto + numGalleryPhotos - (6 % numGalleryPhotos)) % numGalleryPhotos;
                }
                else if (skipForward) {
                    currentGalleryPhoto =
                        (currentGalleryPhoto + 6) % numGalleryPhotos;
                }
                else if (GetLeft()) {
                    currentGalleryPhoto =
                        (currentGalleryPhoto + numGalleryPhotos - 1) %
                        numGalleryPhotos;
                }
                else if (GetRight()) {
                    currentGalleryPhoto =
                        (currentGalleryPhoto + 1) % numGalleryPhotos;
                }
            }
            return;
        }

        // Preserve the original single-image mode for tileGallery=0.
        if (!skyMenuOptions.tileGallery) {
            galleryFullView = false;
            if (GetLeft())
                currentGalleryPhoto = (currentGalleryPhoto + numGalleryPhotos - 1) % numGalleryPhotos;
            else if (GetRight())
                currentGalleryPhoto = (currentGalleryPhoto + 1) % numGalleryPhotos;
            return;
        }

        if (!galleryFullView) {
            const int pageStart = (currentGalleryPhoto / 6) * 6;
            const int pageEnd = std::min(pageStart + 6, numGalleryPhotos);
            const int slot = currentGalleryPhoto - pageStart;
            const int column = slot % 3;
            if (GetLeft()) {
                if (slot > 0) --currentGalleryPhoto;
            }
            else if (GetRight()) {
                if (currentGalleryPhoto + 1 < pageEnd) ++currentGalleryPhoto;
            }
            else if (GetUp()) {
                if (slot >= 3) currentGalleryPhoto -= 3;
                else if (pageStart >= 6)
                    currentGalleryPhoto = std::min(pageStart - 3 + column, pageStart - 1);
            }
            else if (GetDown()) {
                if (slot < 3 && currentGalleryPhoto + 3 < pageEnd)
                    currentGalleryPhoto += 3;
                else if (pageStart + 6 < numGalleryPhotos)
                    currentGalleryPhoto = std::min(pageStart + 6 + column, numGalleryPhotos - 1);
            }
            if (GetEnter()) {
                galleryFullView = true;
                galleryFullView2 = false; // V207: first SELECT opens Full View 1 only
                ClearInput();
            }
        }
        else {
            if (GetLeft())
                currentGalleryPhoto = (currentGalleryPhoto + numGalleryPhotos - 1) % numGalleryPhotos;
            else if (GetRight())
                currentGalleryPhoto = (currentGalleryPhoto + 1) % numGalleryPhotos;
            // SKYUI_GALLERY_FULLVIEW2_V207_ENTER
            // Second SELECT opens Full View 2, without replacing Full View 1.
            if (GetEnter()) {
                galleryFullView2 = true;
                ClearInput();
            }
        }
    }
    static inline CRect ScaleImage(float imageWidth, float imageHeight, float targetWidth, float targetHeight, float x, float y) {
        const float scale = std::min(targetWidth / std::max(imageWidth, 1.0f), targetHeight / std::max(imageHeight, 1.0f));
        const float w = imageWidth * scale * 0.5f, h = imageHeight * scale * 0.5f;
        return {x - w, y - h, x + w, y + h};
    }

    static inline void ScanGallery(CMenuManager* _this) {
        if (!scanGalleryPhotos) return;
        const std::filesystem::path selectedPath = currentGalleryPhoto >= 0 && currentGalleryPhoto < numGalleryPhotos ? galleryPhotos[currentGalleryPhoto].path : std::filesystem::path{};
        GalleryShutdown();
        if (!GalleryDirectory().empty()) {
            for (const auto& path : skyui::ScanGalleryFiles(GalleryDirectory())) {
                if (path == selectedPath) currentGalleryPhoto = static_cast<int>(galleryPhotos.size());
                galleryPhotos.push_back({path, nullptr, false});
            }
        }
        numGalleryPhotos = static_cast<int>(galleryPhotos.size());
        if (!numGalleryPhotos) EscTab(_this, false);
        scanGalleryPhotos = false;
    }

    static inline void LoadCurrentGalleryPhoto() {
        if (currentGalleryPhoto < 0 || currentGalleryPhoto >= numGalleryPhotos) return;
        // Keep just one full-size image resident, rather than 128 unbounded textures.
        for (int i = 0; i < numGalleryPhotos; ++i) {
            auto& photo = galleryPhotos[i];
            // SKYUI_GALLERY_V3
            // Keep only the current grid page (maximum six photos)
            // or the currently opened full-size photograph.
            const int firstVisible = (currentGalleryPhoto / 6) * 6;
            const bool keepTexture = galleryFullView
                ? (i == currentGalleryPhoto)
                : (i >= firstVisible && i < firstVisible + 6);

            if (!keepTexture && photo.texture) {
                RwTextureDestroy(photo.texture);
                photo.texture = nullptr;
                photo.attempted = false;
            }
        }
        auto& photo = galleryPhotos[currentGalleryPhoto];
        if (photo.texture || photo.attempted) return;
        photo.attempted = true;
        plugin::Image* img = nullptr;
        const auto path = photo.path;
        if (plugin::CreateImageFromFile(path.string(), img) && img) {
            photo.texture = CreateRwTexture(img->width, img->height, img->pixels);
        }
        if (img) img->Release();
        if (!photo.texture) galleryStatus = "This photograph could not be loaded";
    }

    // SKYUI_GALLERY_DELETE_CONFIRM_V1
    // Native GTA menu-font overlay, kept on MENUPAGE_GALLERY (no page-ID alias).
    // Native Quit Game-inspired layout: no modal box, actual fronten1 arrow.
    static inline void DrawGalleryDeleteConfirm() {
        if (!galleryDeleteConfirmActive) return;

        const float cx = SCREEN_WIDTH * 0.5f;
        const float cy = ScaleY(240.0f);
        const float width = std::min(
            ScaleX(440.0f), SCREEN_WIDTH - ScaleX(40.0f));
        const float height = std::min(
            ScaleY(152.0f), SCREEN_HEIGHT - ScaleY(40.0f));
        const float left = cx - width * 0.5f;
        const float top = cy - height * 0.5f;

        // Borderless photo-delete confirmation.
        CSprite2d::DrawRect(
            CRect(left, top, left + width, top + height),
            CRGBA(0, 0, 0, 240));

        const CRGBA headerColor(172, 203, 241, 255);
        const CRGBA activeColor(172, 203, 241, 255);
        const CRGBA inactiveColor(74, 90, 107, 255);

        // Equalized VISUAL gaps: Gothic title -> subtitle question -> NO.
        // Font glyph heights differ, so the baseline steps are intentionally unequal.
        const float titleY = top + ScaleY(16.0f);
        const float questionY = top + ScaleY(52.0f);
        const float noY = top + ScaleY(80.0f);
        const float yesY = top + ScaleY(100.0f);
        const float activeY = galleryDeleteChoiceYes ? yesY : noY;

        CFont::SetProportional(true);
        CFont::SetBackground(false, false);
        CFont::SetOrientation(ALIGN_CENTER);
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetRightJustifyWrap(0.0f);
        CFont::SetDropShadowPosition(1);
        CFont::SetDropColor(CRGBA(0, 0, 0, 255));
        CFont::SetEdge(1);

        CFont::SetFontStyle(FONT_GOTHIC);
        CFont::SetScaleForCurrentlanguage(
            ScaleX(0.78f), ScaleY(1.38f));
        CFont::SetColor(headerColor);
        CFont::PrintString(cx, titleY, "Delete Photo");

        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScaleForCurrentlanguage(
            ScaleX(0.54f), ScaleY(0.92f));
        CFont::SetColor(inactiveColor);
        CFont::PrintString(cx, questionY,
            "Are you sure you want to delete this photo?");

        CFont::SetFontStyle(FONT_MENU);
        CFont::SetScaleForCurrentlanguage(
            ScaleX(0.55f), ScaleY(1.05f));
        CFont::SetColor(
            galleryDeleteChoiceYes ? inactiveColor : activeColor);
        CFont::PrintString(cx, noY, TheText.Get("FEM_NO"));
        CFont::SetColor(
            galleryDeleteChoiceYes ? activeColor : inactiveColor);
        CFont::PrintString(cx, yesY, TheText.Get("FEM_YES"));

        // SKYUI_GALLERY_NATIVE_ARROW_BORROW_V592: no duplicate TXD; borrow the game-owned arrow.
        auto& galleryArrow = FrontEndMenuManager.FrontEndSprites[MENUSPRITE_ARROW];
        if (FrontEndMenuManager.m_bTexturesLoaded && galleryArrow.m_pTexture != nullptr) {
            // Base offset was adjusted from V5.3 to sit beside NO/YES;
            // additional XY tuning is live-configurable, no rebuild needed.
            const float arrowLeft = cx - ScaleX(45.0f)
                + ScaleX(galleryDeleteCursorOffsetX);
            const float arrowTop = activeY + ScaleY(2.0f)
                + ScaleY(galleryDeleteCursorOffsetY);
            galleryArrow.Draw(
                CRect(arrowLeft, arrowTop,
                      arrowLeft + ScaleY(galleryDeleteCursorWidth),
                      arrowTop + ScaleY(galleryDeleteCursorHeight)),
                activeColor);
        }
    }

        // SKYUI_CAMERA_SAVE_CONFIRM_V19_RENDER
    // SKYUI_CAMERA_SAVE_CONFIRM_V191_ROW_LAYOUT
    static inline void DrawCameraSaveConfirm() {
        // SKYUI_CAMERA_SAVE_HELPER_V212_OUTLINE_COLOR_ALIGNMENT
        // SKYUI_CAMERA_SAVE_HELPER_V209_MATCH_NATIVE
        if (!cameraPreviewActive || cameraPreviewSaveSuccessActive) return;

        const float cx = SCREEN_WIDTH * 0.5f;

        // V1.9.1: question and both options share the same row.
        const float actionY = ScaleY(421.0f);
        const float questionY = actionY + ScaleY(savePhotoQuestionY);
        const float questionX = cx + ScaleX(savePhotoQuestionX);
        const float yesY = actionY + ScaleY(savePhotoYesY);
        const float noY = actionY + ScaleY(savePhotoNoY);

        // Move both action groups outward, preserving symmetry.
        const float yesX = cx - ScaleX(265.0f) + ScaleX(savePhotoYesX);
        const float noX  = cx + ScaleX(225.0f) + ScaleX(savePhotoNoX);

        // Match the shared SkyUI helper renderer used by native confirmation pages.
        const auto& helperLayout = skyMenuOptions.PromptLayout(false);
        const float spriteW = ScaleY(SKY_HELPER_SPRITE_SIZE) * helperLayout.spriteScaleX;
        const float spriteH = ScaleY(SKY_HELPER_SPRITE_SIZE) * helperLayout.spriteScaleY;
        const float textOffset = spriteW + ScaleX(helperLayout.spriteTextGap);
        // Match the vertical sprite baseline used by native SkyUI helpers.
        const float yesSpriteY = yesY + ScaleY(1.5f);
        const float noSpriteY = noY + ScaleY(1.5f);

        const CRGBA white(255, 255, 255, 255);
        const CRGBA questionColor(255, 255, 255, GetAlpha(255));
        const CRGBA actionColor(74, 90, 107, GetAlpha(255));

        // Question: preserve the existing Delete-style font.
        CFont::SetProportional(true);
        CFont::SetBackground(false, false);
        CFont::SetOrientation(ALIGN_CENTER);
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetRightJustifyWrap(0.0f);
        CFont::SetDropShadowPosition(1);
        CFont::SetDropColor(CRGBA(0, 0, 0, 255));
        CFont::SetEdge(1);
        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScaleForCurrentlanguage(
            ScaleX(0.54f), ScaleY(0.92f));
        CFont::SetColor(questionColor);

        CFont::PrintString(
            questionX,
            questionY,
            "Do you wish to save this photograph?");

        // Action labels: same Y position as question.
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetFontStyle(FONT_MENU);
        CFont::SetScaleForCurrentlanguage(
            ScaleX(helperLayout.textScaleX * skyMenuOptions.helpScale),
            ScaleY(helperLayout.textScaleY * skyMenuOptions.helpScale));
        CFont::SetDropShadowPosition(1);
        CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha(255)));
        CFont::SetEdge(1); // V2.1.2: outlined YES/NO labels
        CFont::SetColor(actionColor);

        if (ShowControllerPrompts()) {
            auto& sprites = controllerPlayStationButtons
                ? ps3btnsSprites
                : x360btnsSprites;

            const bool available = controllerPlayStationButtons
                ? ps3btnsAvailable
                : x360btnsAvailable;

            if (available) {
                // YES: cross / A for both controller layouts.
                sprites[CTRBTN_A].Draw(
                    yesX, yesSpriteY,
                    spriteW, spriteH, white);

                // NO: triangle / Y for layout 1;
                //     circle / B for layout 2.
                const int noSprite =
                    GetLiveControllerLayout() == 1
                        ? CTRBTN_Y
                        : CTRBTN_B;

                sprites[noSprite].Draw(
                    noX, noSpriteY,
                    spriteW, spriteH, white);
            }
        }
        else if (pcbtnsAvailable) {
            pcbtnsSprites[PCBTN_ENTER].Draw(
                yesX, yesSpriteY,
                spriteW, spriteH, white);

            pcbtnsSprites[PCBTN_ESCAPE].Draw(
                noX, noSpriteY,
                spriteW, spriteH, white);
        }

        CFont::PrintString(
            yesX + textOffset,
            yesY,
            "YES");

        CFont::PrintString(
            noX + textOffset,
            noY,
            "NO");
    }
    // SKYUI_CAMERA_SAVE_SUCCESS_V20_RENDER
    // SKYUI_CAMERA_SAVE_SUCCESS_V201_RENDER: use real Gallery/Delete typography.
    static inline void DrawCameraSaveSuccess() {
        if (!cameraPreviewSaveSuccessActive) return;
        const float cx = SCREEN_WIDTH * 0.5f;
        const CRGBA activeColor(172, 203, 241, 255);
        const CRGBA inactiveColor(74, 90, 107, 255);
        CSprite2d::DrawRect(CRect(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT),
                            CRGBA(0, 0, 0, 255));
        CFont::SetProportional(true);
        CFont::SetBackground(false, false);
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetRightJustifyWrap(0.0f);
        CFont::SetDropShadowPosition(1);
        CFont::SetDropColor(CRGBA(0, 0, 0, 255));
        CFont::SetEdge(1);

        // Same Gothic typography as the Delete Photo confirmation.
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetFontStyle(FONT_GOTHIC);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.78f), ScaleY(1.38f));
        CFont::SetColor(activeColor);
        CFont::PrintString(ScaleX(38.0f), ScaleY(42.0f), "Gallery");

        // Exactly the Delete Photo question's font, scale, outline and color.
        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.54f), ScaleY(0.92f));
        CFont::SetColor(inactiveColor);
        CFont::PrintString(ScaleX(38.0f), ScaleY(106.0f),
                           "Save Successful. Select OK to continue.");

        // Native selection arrow, not an A button sprite.
        const float rowY = ScaleY(284.0f);
        CFont::SetOrientation(ALIGN_CENTER);
        CFont::SetFontStyle(FONT_MENU);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.55f), ScaleY(1.05f));
        CFont::SetColor(activeColor);
        CFont::PrintString(cx, rowY, "OK");
        auto& arrow = FrontEndMenuManager.FrontEndSprites[MENUSPRITE_ARROW];
        if (FrontEndMenuManager.m_bTexturesLoaded && arrow.m_pTexture) {
            const float arrowX = cx - ScaleX(53.0f);
            const float arrowY = rowY + ScaleY(2.0f);
            arrow.Draw(CRect(arrowX, arrowY, arrowX + ScaleY(22.0f),
                            arrowY + ScaleY(36.0f)), activeColor);
        }

        // Only one bottom-left helper: SkyUI SELECT, Xbox A/cross in both layouts.
        const float helperX = ScaleX(14.0f);
        const float helperY = SCREEN_HEIGHT - ScaleY(38.0f);
        const float size = ScaleY(20.0f);
        const CRGBA white(255, 255, 255, 255);
        if (ShowControllerPrompts()) {
            auto& sprites = controllerPlayStationButtons ? ps3btnsSprites : x360btnsSprites;
            const bool available = controllerPlayStationButtons ? ps3btnsAvailable : x360btnsAvailable;
            if (available) sprites[CTRBTN_A].Draw(helperX, helperY, size, size, white);
        } else if (pcbtnsAvailable) {
            pcbtnsSprites[PCBTN_ENTER].Draw(helperX, helperY, size, size, white);
        }
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetFontStyle(FONT_MENU);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.55f), ScaleY(1.0f));
        CFont::SetColor(activeColor);
        CFont::PrintString(helperX + ScaleX(28.0f), helperY, "SELECT");
    }
    static inline void DrawGallery(CMenuManager* _this) {
        SkyRenderStateGuard renderState;
        ScanGallery(_this);

        // SKYUI_CAMERA_PREVIEW_V14_ACTIVATE
        if (cameraPreviewPending && numGalleryPhotos > 0) {
            int found = -1;
            for (int i = 0; i < numGalleryPhotos; ++i) {
                if (galleryPhotos[i].path == cameraPreviewPendingPath) {
                    found = i;
                    break;
                }
            }
            if (found < 0 && !cameraPreviewPendingPath.empty()) {
                for (int i = 0; i < numGalleryPhotos; ++i) {
                    if (galleryPhotos[i].path.filename() ==
                        cameraPreviewPendingPath.filename()) {
                        found = i;
                        break;
                    }
                }
            }
            if (found >= 0) {
                currentGalleryPhoto = found;
                galleryFullView = true;
                cameraPreviewActive = true;
                cameraSaveConfirmPath = galleryPhotos[found].path;
                CameraPreviewTrace("PREVIEW_ACTIVATED");
                cameraPreviewPending = false;
                cameraPreviewPendingPath.clear();
            }
        }

        CFont::SetFontStyle(FONT_MENU);
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetScale(ScaleX(0.3f), ScaleY(0.7f));
        CFont::SetColor(CRGBA(225, 225, 225, 255));
        // SKYUI_GALLERY_V58_STATUS_RENDER
        // Photo event/status at user-adjustable top-row position.
        if (!galleryStatus.empty()) {
            std::string statusLine;
            statusLine.reserve(galleryStatus.size() + 22);
            bool previousSpace = false;
            for (char ch : galleryStatus) {
                if (ch == '\r' || ch == '\n' || ch == '\t') ch = ' ';
                if (ch == ' ' && previousSpace) continue;
                statusLine.push_back(ch);
                previousSpace = (ch == ' ');
            }
            if (!statusLine.empty()) {
                statusLine += " ( " + std::to_string(numGalleryPhotos) + " )";
                // [GALLERY] offsets are retained for backwards compatibility.
                // [GALLERY_TOP_ROW] offsets add independent user positioning.
                const float statusLeft = SCREEN_WIDTH * 0.5f +
                    ScaleX(45.0f + skyMenuOptions.galleryStatusOffsetX + galleryTopStatusX);
                const float statusY = ScaleY(
                    100.0f + skyMenuOptions.galleryStatusOffsetY + galleryTopStatusY);
                const float maxWidth = std::max(ScaleX(80.0f),
                    SCREEN_WIDTH - statusLeft - ScaleX(20.0f));

                CFont::SetProportional(true);
                CFont::SetFontStyle(FONT_MENU);
                CFont::SetOrientation(ALIGN_LEFT);
                CFont::SetColor(CRGBA(
                    galleryTopTextR, galleryTopTextG, galleryTopTextB, GetAlpha(255)));
                CFont::SetScaleForCurrentlanguage(
                    ScaleX(galleryTopTextScaleX), ScaleY(galleryTopTextScaleY));
                const float measuredWidth =
                    CFont::GetStringWidth(statusLine.c_str(), true);
                if (measuredWidth > maxWidth && measuredWidth > 0.0f) {
                    CFont::SetScaleForCurrentlanguage(
                        ScaleX(galleryTopTextScaleX * (maxWidth / measuredWidth)),
                        ScaleY(galleryTopTextScaleY));
                }
                CFont::SetWrapx(SCREEN_WIDTH - ScaleX(10.0f));
                CFont::SetRightJustifyWrap(0.0f);
                CFont::PrintString(statusLeft, statusY, statusLine.c_str());
                CFont::SetScale(ScaleX(0.3f), ScaleY(0.7f));
                CFont::SetOrientation(ALIGN_LEFT);
            }
        }

        if (currentInput == INPUT_TAB) {
            CFont::SetProportional(true);
            #ifdef GTASA
        CFont::SetBackground(false, false);
#else
        CFont::SetBackground(false);
#endif
            CFont::SetOrientation(ALIGN_CENTER);
            CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 100.0f));
            CFont::SetDropShadowPosition(2);
            CFont::SetDropColor(CRGBA(0, 0, 0, 255));
            CFont::SetColor(CRGBA(HUD_COLOUR_ORANGE, 255));
            CFont::SetFontStyle(FONT_PRICEDOWN);
            CFont::SetScale(ScaleX(2.1f), ScaleY(3.3f));

            char buff[32];
            snprintf(buff, sizeof(buff), "%d", numGalleryPhotos);
            CFont::PrintString(SCREEN_WIDTH / 2, ScaleY(161.0f), buff);

            CFont::SetDropShadowPosition(2);
            CFont::SetColor(CRGBA(HUD_COLOUR_AZUREDARK, 255));
            CFont::SetFontStyle(FONT_MENU);
            CFont::SetOrientation(ALIGN_LEFT);
            CFont::SetScale(ScaleX(0.41f), ScaleY(0.89f));

            strcpy(gString, textLoader.Get("FEG_HOW"));

            if (!ShowControllerPrompts())
                CMessages::InsertPlayerControlKeysInString(gString);
            CFont::PrintString(ScaleXKeepCentered(100.0f), ScaleY(247.0f), gString);
        }
        else {
            // SKYUI_GALLERY_V3
            if (skyMenuOptions.tileGallery && !galleryFullView) {
                if (numGalleryPhotos <= 0)
                    return;

                const int firstPhoto = (currentGalleryPhoto / 6) * 6;

                const float tileW = ScaleX(168.0f);
                const float tileH = ScaleY(108.0f);

                for (int slot = 0; slot < 6; ++slot) {
                    const int photoIndex = firstPhoto + slot;

                    if (photoIndex >= numGalleryPhotos)
                        break;

                    const int column = slot % 3;
                    const int row = slot / 3;

                    const float cx =
                        SCREEN_WIDTH * 0.5f +
                        ScaleX((column - 1) * 178.0f);

                    const float cy =
                        ScaleY(190.0f + row * 122.0f);

                    const float halfW = tileW * 0.5f;
                    const float halfH = tileH * 0.5f;

                    CSprite2d::DrawRect(
                        CRect(
                            cx - halfW,
                            cy - halfH,
                            cx + halfW,
                            cy + halfH
                        ),
                        CRGBA(0, 0, 0, 255)
                    );

                    // Reuse existing JPEG texture loading.
                    const int selectedPhoto = currentGalleryPhoto;
                    currentGalleryPhoto = photoIndex;
                    LoadCurrentGalleryPhoto();
                    currentGalleryPhoto = selectedPhoto;

                    RwTexture* texture =
                        galleryPhotos[photoIndex].texture;

                    if (texture && texture->raster) {
                        CRect imageRect = ScaleImage(
                            texture->raster->width,
                            texture->raster->height,
                            tileW,
                            tileH,
                            cx,
                            cy
                        );

                        RwRenderStateSet(
                            rwRENDERSTATETEXTURERASTER,
                            RwTextureGetRaster(texture)
                        );

                        CSprite2d::SetVertices(
                            imageRect,
                            CRGBA(255, 255, 255, 255),
                            CRGBA(255, 255, 255, 255),
                            CRGBA(255, 255, 255, 255),
                            CRGBA(255, 255, 255, 255)
                        );

                        RwIm2DRenderPrimitive(
                            rwPRIMTYPETRIFAN,
                            CSprite2d::maVertices,
                            4
                        );
                    }

                    const bool selected =
                        photoIndex == currentGalleryPhoto;

                    DrawUnfilledRect(
                        cx,
                        cy,
                        ScaleY(selected ? 4.0f : 2.0f),
                        tileW,
                        tileH,
                        selected
                            ? CRGBA(215, 146, 24, 255)
                            : CRGBA(100, 100, 100, 255)
                    );
                }

                DrawGalleryDeleteConfirm();
                return;
            }

             // SKYUI_GALLERY_FLUID_VIEW_V1
            // Dynamically fit both image and border within the viewer.
            const float photoCenterX = SCREEN_WIDTH * 0.5f;
            const float photoCenterY = ScaleY(252.0f);

            if (currentGalleryPhoto < 0 || currentGalleryPhoto >= numGalleryPhotos)
                return;

            LoadCurrentGalleryPhoto();

            RwTexture* t = galleryPhotos[currentGalleryPhoto].texture;
            RwRaster* raster = t ? RwTextureGetRaster(t) : nullptr;

            const float imageWidth =
                raster && raster->width > 0
                    ? static_cast<float>(raster->width) : 528.0f;

            const float imageHeight =
                raster && raster->height > 0
                    ? static_cast<float>(raster->height) : 264.0f;

            const float maxWidth = std::max(
                1.0f,
                std::min(ScaleX(528.0f),
                         SCREEN_WIDTH - ScaleX(80.0f))
            );

            const float topLimit = ScaleY(120.0f);
            const float bottomLimit = std::min(
                ScaleY(384.0f),
                SCREEN_HEIGHT - ScaleY(50.0f)
            );

            const float maxHeight = std::max(
                1.0f,
                2.0f * std::min(
                    photoCenterY - topLimit,
                    bottomLimit - photoCenterY
                )
            );

            const float scale = std::min(
                maxWidth / imageWidth,
                maxHeight / imageHeight
            );

            const float frameWidth = imageWidth * scale;
            const float frameHeight = imageHeight * scale;

            const float w = frameWidth * 0.5f;
            const float h = frameHeight * 0.5f;

            const CRect frameRect(
                photoCenterX - w,
                photoCenterY - h,
                photoCenterX + w,
                photoCenterY + h
            );

            CSprite2d::DrawRect(
                frameRect,
                CRGBA(HUD_COLOUR_BLACK, 255)
            );

            if (t && raster) {
                const float inset = std::min(
                    ScaleY(4.0f),
                    std::min(w, h) * 0.25f
                );

                CRect rect(
                    frameRect.left + inset,
                    frameRect.top + inset,
                    frameRect.right - inset,
                    frameRect.bottom - inset
                );

                RwRenderStateSet(rwRENDERSTATETEXTURERASTER, RwTextureGetRaster(t));
                CSprite2d::SetVertices(rect, CRGBA(255, 255, 255, 255), CRGBA(255, 255, 255, 255), CRGBA(255, 255, 255, 255), CRGBA(255, 255, 255, 255));
                RwIm2DRenderPrimitive(rwPRIMTYPETRIFAN, CSprite2d::maVertices, 4);

                CFont::SetProportional(true);
                #ifdef GTASA
        CFont::SetBackground(false, false);
#else
        CFont::SetBackground(false);
#endif
                CFont::SetOrientation(ALIGN_RIGHT);
                CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 100.0f));
                CFont::SetDropShadowPosition(0);
                CFont::SetEdge(2);
                CFont::SetDropColor(CRGBA(0, 0, 0, 255));
                CFont::SetColor(CRGBA(HUD_COLOUR_WHITE, 255));
                CFont::SetFontStyle(FONT_PRICEDOWN);
                CFont::SetScale(ScaleX(0.8f), ScaleY(0.8f));

                char buff[32];
                snprintf(buff, sizeof(buff), "%d/%d ( %d )", currentGalleryPhoto + 1, numGalleryPhotos, numGalleryPhotos);
                CFont::PrintString(frameRect.right - ScaleX(33.0f), frameRect.bottom - ScaleY(37.0f), buff);
            }

            DrawUnfilledRect(photoCenterX, photoCenterY, ScaleY(4.0f), frameWidth, frameHeight, CRGBA(HUD_COLOUR_BLACK, 255));
            DrawUnfilledRect(photoCenterX, photoCenterY, ScaleY(3.0f), frameWidth, frameHeight, CRGBA(HUD_COLOUR_GREYDARK, 255));
            DrawGalleryDeleteConfirm();
        }
    }

#endif

#if (defined(GTA3) && defined(LC01)) || defined(GTAVC)
#ifdef LC01
    static inline void SetLCSFontStyle(bool white = false) {
        CFont::SetScale(ScaleX(CONSOLE_MENU_SCALE_X * 0.9f), ScaleY(CONSOLE_MENU_SCALE_Y * 0.9f));
        CFont::SetFontStyle(0);

        unsigned char a = std::min(CFont::Details.m_Color.a, (uint8_t)GetAlpha());
        if (white)
            CFont::SetColor(CRGBA(HUD_COLOUR_WHITE, a));
        else
            CFont::SetColor(CRGBA(HUD_COLOUR_LCS_MENU, a));
    }
#endif

    static inline std::vector<CPlayerSkinData> playerSkins = {};
    static inline float playerRotation = -25.0f;
    static inline float playerRotationLerp = -25.0f;
    static inline bool playerSkinAnim = false;

    static inline std::string RemoveEx(std::string str) {
        size_t pos = str.find_last_of('.');
        if (pos != std::string::npos)
            str = str.substr(0, pos);
        return str;
    }

    static void ClearSkins() {
        playerSkins = {};
    }

    static inline void PushSkin(uint32_t id, const char* name, const char* displayName, const char* date) {
        CPlayerSkinData skin;
        skin.m_nSkinId = id;

        // Reject filenames that the native menu cannot represent without truncation.
        if ((displayName && strlen(displayName) >= sizeof(skin.m_aSkinNameDisplayed)) ||
            (name && strlen(name) >= sizeof(skin.m_aSkinNameOriginal))) return;
        if (displayName)
            strcpy(skin.m_aSkinNameDisplayed, displayName);

        if (name)
            strcpy(skin.m_aSkinNameOriginal, name);

        if (date)
            snprintf(skin.m_aDateInfo, sizeof(skin.m_aDateInfo), "%s", date);

        playerSkins.push_back(skin);
    }

    static inline void ScanPlayerSkins() {
        WIN32_FIND_DATA findFileData;
        HANDLE hFind = FindFirstFile("skins\\*.bmp", &findFileData);
        SYSTEMTIME systemTime;

        int32_t i = 1;
        if (hFind != INVALID_HANDLE_VALUE) {
            do {
                char date[255];
                FileTimeToSystemTime(&findFileData.ftLastWriteTime, &systemTime);
                GetDateFormat(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &systemTime, 0, date, 255);

                PushSkin(i, findFileData.cFileName, RemoveEx(findFileData.cFileName).c_str(), date);

                i++;
            } while (FindNextFile(hFind, &findFileData) != 0);

            FindClose(hFind);
        }
    }

    static inline void ApplySkin(CMenuManager* _this, CPlayerSkinData* skin) {
        _this->m_pSelectedSkin = skin;
        snprintf(_this->m_nPrefsSkinFile, sizeof(_this->m_nPrefsSkinFile), "%s", skin->m_aSkinNameDisplayed);
        CWorld::Players[0].SetPlayerSkin(_this->m_nPrefsSkinFile);
        _this->SaveSettings();
    }

#define DEFAULT_SKIN_NAME "$$\"\""
#define NUM_VISIBLE_ITEMS (14)

    static inline int32_t currPlayerSkinPage = 0;
    static inline int32_t currPlayerSkin = 0;

    static inline int32_t GetLastSkinOnCurrentPage() {
        int32_t last = NUM_VISIBLE_ITEMS * currPlayerSkinPage;
        const uint32_t lastSkin = (uint32_t)playerSkins.size();

        for (uint32_t i = NUM_VISIBLE_ITEMS * currPlayerSkinPage; i < lastSkin; i++) {
            if (last > NUM_VISIBLE_ITEMS * (currPlayerSkinPage + 1))
                break;

            if (i > lastSkin)
                break;

            last++;
        }

        return last - 1;
    }

    static inline int32_t GetLastPage() {
        int32_t items = 0;
        int32_t pages = 0;
        for (auto& it : playerSkins) {
            if (items > NUM_VISIBLE_ITEMS) {
                items = 0;
                pages++;
            }

            items++;
        }

        return pages;
    }

    static inline RpAtomic* GetAnimHierarchyCallback(RpAtomic* atomic, void* data) {
        *(RpHAnimHierarchy**)data = RpSkinAtomicGetHAnimHierarchy(atomic);
        return nullptr;
    }

    static inline RpHAnimHierarchy* GetAnimHierarchyFromSkinClump(RpClump* clump) {
        RpHAnimHierarchy* hier = nullptr;
        RpClumpForAllAtomics(clump, GetAnimHierarchyCallback, &hier);
        return hier;
    }

    static inline RpClump* GetClump(const char* img, const char* dir, const char* dff) {
        bool removeImage = false;
        if (plugin::CallAndReturn<int32_t, 0x406370>() == 0) {
            plugin::CallAndReturn<uint8_t, 0x406270>(img);
            removeImage = true;
        }

        CDirectory::DirectoryInfo info = {};
        int32_t file = CFileMgr::OpenFile(dir, "rb");

        do {
            if (!CFileMgr::Read(file, (char*)&info, sizeof(CDirectory::DirectoryInfo)))
                break;
        } while (strcmp(dff, info.m_szName) != 0);

        uint8_t* buf = new uint8_t[(info.m_nSize << 11) + (2048 - 1)];
        plugin::Call<0x405E40>(0, buf, info.m_nOffset, info.m_nSize);
        plugin::Call<0x406010>(0);

        RwMemory mem = {};
        mem.start = buf;
        mem.length = info.m_nSize << 11;
        RwStream* stream = RwStreamOpen(rwSTREAMMEMORY, rwSTREAMREAD, &mem);

        RpClump* clump = nullptr;
        if (RwStreamFindChunk(stream, rwID_CLUMP, nullptr, nullptr))
            clump = RpClumpStreamRead(stream);

        RwStreamClose(stream, &mem);
        delete[] buf;

        if (removeImage)
            plugin::Call<0x406300>();

        return clump;
    }

    static inline float playerZoom = 1.0f;
    static inline float playerZoomLerp = 1.0f;

    static inline RpAtomic* IsSkinnedCb(RpAtomic* atomic, void* data) {
        RpAtomic** ret = (RpAtomic**)data;
        if (*ret)
            return NULL;
        assert(atomic->geometry->object.type = rpGEOMETRY);
        if (RpSkinGeometryGetSkin(atomic->geometry))
            *ret = atomic;
        return atomic;
    }

    static inline bool IsClumpSkinned(RpClump* clump) {
        RpAtomic* atomic = nullptr;
        RpClumpForAllAtomics(clump, IsSkinnedCb, &atomic);
        return atomic != nullptr;
    }

    static inline void RenderClump(RpClump* clump) {
        RwV3d pos = { -1.15f, -0.005f, 8.0f };

        pos.x *= playerZoomLerp;
        pos.y -= 1.0f - std::max(playerZoomLerp, 0.445f);
        pos.z *= playerZoomLerp;

        const RwV3d axis1 = { 1.0f, 0.0f, 0.0f };
        const RwV3d axis2 = { 0.0f, 0.0f, 1.0f };
        const RwV3d scale = { 0.7f, 1.0f, 1.0f };

        RpAnimBlendClumpUpdateAnimations(clump, 1.0f / 50.0f);
        if (IsClumpSkinned(clump)) {
            RpHAnimHierarchy* hier = GetAnimHierarchyFromSkinClump(clump);
            RpHAnimHierarchyUpdateMatrices(hier);
        }

        RwFrame* frame = (RwFrame*)clump->object.parent;

        RwFrameTransform(frame, RwFrameGetMatrix(RwCameraGetFrame(Scene.m_pCamera)), rwCOMBINEREPLACE);
        RwFrameScale(frame, &scale, rwCOMBINEPRECONCAT);
        RwFrameTranslate(frame, &pos, rwCOMBINEPRECONCAT);
        RwFrameRotate(frame, &axis1, -90.0f, rwCOMBINEPRECONCAT);
        RwFrameRotate(frame, &axis2, playerRotationLerp, rwCOMBINEPRECONCAT);

        RwFrameUpdateObjects(frame);

        RwRGBAReal ambientColor = { 1.0f, 1.0f, 1.0f, 1.0f };
        SetAmbientColours(&ambientColor);

        RpClumpRender(clump);
    }

    static void DrawPlayerSetupScreen(CMenuManager* _this) {
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);

        if (!_this->m_bSkinsEnumerated) {
            ClearSkins();
            PushSkin(0, UnicodeToAscii((wchar_t*)textLoader.Get("FET_DSN")), RemoveEx(UnicodeToAscii((wchar_t*)textLoader.Get("FET_DSN"))).c_str(), nullptr);

            ScanPlayerSkins();

            // Fix default saved name
            if (!strcmp(_this->m_nPrefsSkinFile, DEFAULT_SKIN_NAME))
                strcpy(_this->m_nPrefsSkinFile, playerSkins[0].m_aSkinNameDisplayed);

            _this->m_bSkinsEnumerated = true;
        }

        float x = 96.0f;
        float y = 96.0f;

        // Render menu
        CFont::SetPropOn();
        CFont::SetBackgroundOff();
        CFont::SetCentreOff();
        CFont::SetRightJustifyOff();
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetDropShadowPosition(2);
        CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha()));
        CFont::SetColor(CRGBA(HUD_COLOUR_RED_LC01, GetAlpha()));
        CFont::SetFontStyle(2);
        CFont::SetScale(ScaleX(0.4f), ScaleY(0.8f));
        CFont::PrintString(ScaleXKeepCentered(x + GetMenuOffsetX()), ScaleY(y), textLoader.Get("FES_SKN"));

        CFont::SetRightJustifyOn();
        CFont::PrintString(ScaleXKeepCentered(x + 256.0f + GetMenuOffsetX()), ScaleY(y), textLoader.Get("FES_DAT"));

        CFont::SetScale(ScaleX(0.3f), ScaleY(0.6f));
        CFont::SetFontStyle(0);
        CFont::SetDropShadowPosition(0);

        CPad* pad = CPad::GetPad(0);
        const int32_t lastPage = GetLastPage();
        const uint32_t lastSkin = (uint32_t)playerSkins.size();
        const int32_t lastSkinForThisPage = GetLastSkinOnCurrentPage();

        bool left = pad->NewKeyState.left && !pad->OldKeyState.left;
        bool right = pad->NewKeyState.right && !pad->OldKeyState.right;
        bool up = pad->NewKeyState.up && !pad->OldKeyState.up;
        bool down = pad->NewKeyState.down && !pad->OldKeyState.down;

        bool zoomIn = pad->NewMouseControllerState.wheelUp;
        bool zoomOut = pad->NewMouseControllerState.wheelDown;

        bool enter = (pad->NewKeyState.extenter && !pad->OldKeyState.extenter) || (pad->NewKeyState.enter && !pad->OldKeyState.enter);

        float rot = 0.0f;

        if (!playerSkins.empty()) {
            if (currentInput == INPUT_STANDARD) {
                if (HasPadInHands()) {
                    enter |= pad->NewState.ButtonCross && !pad->OldState.ButtonCross;
                    left |= pad->NewState.DPadLeft && !pad->OldState.DPadLeft;
                    right |= pad->NewState.DPadRight && !pad->OldState.DPadRight;
                    up |= pad->NewState.DPadUp && !pad->OldState.DPadUp;
                    down |= pad->NewState.DPadDown && !pad->OldState.DPadDown;
                    zoomIn |= (pad->NewState.RightShoulder1) & 1;
                    zoomOut |= (pad->NewState.LeftShoulder1) & 1;

                    rot = pad->NewState.RightStickX / 14.0f;
                }

                if (enter) {
                    auto& skin = playerSkins[currPlayerSkin];
                    ApplySkin(_this, &skin);
                }

                if (lastPage > 0) {
                    if (left) {
                        currPlayerSkinPage--;
                        currPlayerSkin = 0;
                    }
                    else if (right) {
                        currPlayerSkinPage++;
                        currPlayerSkin = 0;
                    }
                }

                if (up)
                    currPlayerSkin--;
                else if (down)
                    currPlayerSkin++;

                if (currPlayerSkinPage < 0)
                    currPlayerSkinPage = 0;
                else if (currPlayerSkinPage > lastPage)
                    currPlayerSkinPage = lastPage;

                if (currPlayerSkin < NUM_VISIBLE_ITEMS * currPlayerSkinPage)
                    currPlayerSkin = NUM_VISIBLE_ITEMS * currPlayerSkinPage;
                else if (currPlayerSkin > lastSkinForThisPage)
                    currPlayerSkin = lastSkinForThisPage;

                if (zoomOut) {
                    playerZoom += 0.1f;
                }
                else if (zoomIn) {
                    playerZoom -= 0.1f;
                }

                playerZoom = CLAMP(playerZoom, 0.3f, 1.0f);

                static uint32_t prevTime = 0;
                const float f = skyMenuOptions.Blend(CTimer::m_snTimeInMillisecondsPauseMode - prevTime, 0.01f);
                playerZoomLerp = std::lerp(playerZoomLerp, playerZoom, f);
                prevTime = CTimer::m_snTimeInMillisecondsPauseMode;

            }

            uint32_t renderedItems = 0;
            CRGBA col = { HUD_COLOUR_LCS_MENU, (uint8_t)GetAlpha() };

            for (uint32_t i = NUM_VISIBLE_ITEMS * currPlayerSkinPage; i < lastSkin; i++) {
                if (renderedItems > NUM_VISIBLE_ITEMS)
                    break;

                if (i > lastSkin)
                    break;

                auto& skin = playerSkins[i];
                CFont::SetRightJustifyOff();
                float nexty = 12.0f * renderedItems;

                if (_this->m_bShowMouse &&
                    _this->CheckHover(ScaleXKeepCentered(x + GetMenuOffsetX()), ScaleXKeepCentered(x + 256.0f + GetMenuOffsetX()), ScaleY(y + 22.0f + nexty), ScaleY(y + 22.0f + nexty + 12.0f))) {

                    if (currPlayerSkin != i)
                        currPlayerSkin = i;

                    if (pad->NewMouseControllerState.lmb && !pad->OldMouseControllerState.lmb) {
                        ApplySkin(_this, &skin);
                    }
                }

                CFont::SetColor(CRGBA(HUD_COLOUR_LCS_MENU, GetAlpha()));

                if (currentInput == INPUT_STANDARD) {
                    if (!strcmp(skin.m_aSkinNameDisplayed, _this->m_nPrefsSkinFile))
                        CFont::SetColor(CRGBA(HUD_COLOUR_YELLOW_LIGHT, GetAlpha()));

                    if (i == currPlayerSkin)
                        CFont::SetColor(CRGBA(HUD_COLOUR_WHITE, GetAlpha()));
                }

                CFont::PrintString(ScaleXKeepCentered(x + GetMenuOffsetX()), ScaleY(y + 22.0f + nexty), skin.m_aSkinNameDisplayed);

                CFont::SetRightJustifyOn();
                CFont::PrintString(ScaleXKeepCentered(x + 256.0f + GetMenuOffsetX()), ScaleY(y + 22.0f + nexty), skin.m_aDateInfo);

                renderedItems++;
            }

            CRGBA c = { 255, 255, 255, 255 };
            CRect rect;
            rect.left = ScaleXKeepCentered(x + GetMenuOffsetX());
            rect.top = ScaleY(y + 20.0f);

            rect.right = ScaleXKeepCentered(x + 256.0f + GetMenuOffsetX());
            rect.bottom = ScaleY(y + 20.0f + 0.5f);

            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
            CSprite2d::SetVertices(rect, c, c, c, c);
            RwIm2DRenderPrimitive(rwPRIMTYPETRIFAN, CSprite2d::maVertices, 4);

            rect.left = ScaleXKeepCentered(x + GetMenuOffsetX());
            rect.top = ScaleY(y + 38.0f + 12.0f * NUM_VISIBLE_ITEMS);

            rect.right = ScaleXKeepCentered(x + 256.0f + GetMenuOffsetX());
            rect.bottom = ScaleY(y + 38.5f + 12.0f * NUM_VISIBLE_ITEMS);

            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
            CSprite2d::SetVertices(rect, c, c, c, c);
            RwIm2DRenderPrimitive(rwPRIMTYPETRIFAN, CSprite2d::maVertices, 4);

            CFont::SetColor(CRGBA(HUD_COLOUR_LCS_MENU, GetAlpha()));

            char buff[256];
            sprintf(buff, "Current: %s", _this->m_nPrefsSkinFile);
            CFont::SetRightJustifyOff();
            CFont::PrintString(ScaleXKeepCentered(x + GetMenuOffsetX()), ScaleY(y + 42.0f + 12.0f * NUM_VISIBLE_ITEMS), buff);

            sprintf(buff, "%d/%d", currPlayerSkinPage + 1, lastPage + 1);
            CFont::SetRightJustifyOn();
            CFont::PrintString(ScaleXKeepCentered(x + 256.0f + GetMenuOffsetX()), ScaleY(y + 42.0f + 12.0f * NUM_VISIBLE_ITEMS), buff);

            RwRenderStateSet(rwRENDERSTATESRCBLEND, (void*)rwBLENDONE);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void*)rwBLENDONE);

            CRGBA ssc = CRGBA(40, 40, 50, 255);
            if (SkinSelSprite().m_pTexture)
                SkinSelSprite().Draw(CRect((SCREEN_WIDTH / 2) + ScaleX(38.0f - ((1.0f - playerZoomLerp) * 128.0f)), 0.0f, (SCREEN_WIDTH / 2) + ScaleX(38.0f + 160.0f + ((1.0f - playerZoomLerp) * 128.0f)), SCREEN_HEIGHT - ScaleY(90.25f)), ssc);

            RwRenderStateSet(rwRENDERSTATESRCBLEND, (void*)rwBLENDSRCALPHA);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void*)rwBLENDINVSRCALPHA);

            CSprite2d::DrawRect(CRect(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT), CRGBA(0, 0, 0, 0));
            RenderFrontendPlayer(_this, rot);
        }
    }

    static inline void RenderFrontendPlayer(CMenuManager* _this, float rot) {
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void*)TRUE);
        D3DVIEWPORT8 previousViewport = {};
        D3DVIEWPORT8 newViewport = {};
        newViewport.X = 0.0f; // (SCREEN_WIDTH / 2) + ScaleX(38.0f);
        newViewport.Y = ScaleY(4.0f), (SCREEN_WIDTH / 2) + ScaleX(198.0f);
        newViewport.Width = SCREEN_WIDTH;// (SCREEN_WIDTH / 2) + ScaleX(198.0f);
        newViewport.Height = SCREEN_HEIGHT - ScaleY(90.25f);

        newViewport.Width -= newViewport.X;
        newViewport.Height -= newViewport.Y;

        auto dev = (IDirect3DDevice8*)GetD3DDevice();
        dev->GetViewport(&previousViewport);
        dev->SetViewport(&newViewport);

        // Render player
        static uint32_t prevTime = 0;

        // Input
        if (currentInput == INPUT_STANDARD
            && ((CPad::GetPad(0)->NewMouseControllerState.lmb
            && _this->m_nMousePosX >= (SCREEN_WIDTH / 2) + ScaleX(48.0f) && _this->m_nMousePosX <= (SCREEN_WIDTH / 2) + ScaleX(64.0f + 128.0f))
            || rot))
            playerRotation += (_this->m_nMousePosX - _this->m_nMouseOldPosX) + rot;

        if (playerRotation >= 360.0f) {
            playerRotation -= 360.0f;
            playerRotationLerp -= 360.0f;
        }

        if (playerRotation < 0.0f) {
            playerRotation += 360.0f;
            playerRotationLerp += 360.0f;
        }

        const float f = skyMenuOptions.Blend(CTimer::m_snTimeInMillisecondsPauseMode - prevTime, 0.01f);
        playerRotationLerp = std::lerp(playerRotationLerp, playerRotation, f);

        prevTime = CTimer::m_snTimeInMillisecondsPauseMode;

        RpClump* clump = gpPlayerClump;
        if (clump)
            RenderClump(clump);

        dev->SetViewport(&previousViewport);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void*)FALSE);
    }
#endif

    static inline void LoadSettings() {
        plugin::config_file config(true, false);
        prefsConfigSetup = std::clamp(static_cast<int>(config["PrefsConfigSetup"].asInt(0)), 0, PAD_IV_CONTROLS_MODE);
        prefsVibration = config["PrefsVibration"].asBool(false);
        // Retain old flat-key files as a fallback; sectioned values take priority.
        prefsConfigSetup = std::clamp(int(GetPrivateProfileIntA("CONTROLLER", "PrefsConfigSetup",
            prefsConfigSetup, skyMenuOptions.path.c_str())), 0, PAD_IV_CONTROLS_MODE);
        prefsVibration = GetPrivateProfileIntA("CONTROLLER", "PrefsVibration", prefsVibration,
            skyMenuOptions.path.c_str()) != 0;

        saveOrLoadCallbacks.Invoke(true);
    }

    static inline void SaveSettings() {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif
        // Profile writes update only these keys; retain UI/MAIN and unknown 1.2 settings.
        const auto setup = std::to_string(prefsConfigSetup);
        WritePrivateProfileStringA("CONTROLLER", "PrefsConfigSetup", setup.c_str(), skyMenuOptions.path.c_str());
        WritePrivateProfileStringA("CONTROLLER", "PrefsVibration", prefsVibration ? "1" : "0", skyMenuOptions.path.c_str());

        saveOrLoadCallbacks.Invoke(false);
    }

#ifdef GTASA
    static inline bool saFrontendInstalled = false;
    struct SaCursorDraw { CSprite2d* sprite; CRect rect; CRGBA color; };
    static inline std::vector<SaCursorDraw> saCursorDraws;
    static inline bool deferSaCursor = false;
    static void __fastcall QueueSaCursor(CSprite2d* sprite, void*, const CRect& rect, const CRGBA& color) {
        if (deferSaCursor) saCursorDraws.push_back({sprite, rect, color});
        else sprite->Draw(rect, color);
    }
    static void InstallSaCursor() {
        // Native normal/map cursor and their shadows. Preserve visibility/geometry.
        constexpr uintptr_t calls[] = {0x57C0BC, 0x57C128, 0x57C1B2, 0x57C21E};
        for (auto call : calls)
            if (*reinterpret_cast<const uint8_t*>(call) != 0xE8 ||
                call + 5 + *reinterpret_cast<const int32_t*>(call + 1) != 0x728350) return;
        for (auto call : calls) plugin::patch::RedirectCall(call, QueueSaCursor);
    }

    static inline void DrawSaModLoaderChrome(CMenuManager* menu) {
        if (!modLoader ||
            menu->m_nCurrentMenuPage != MENUPAGE_MODLOADER ||
            SCREEN_WIDTH <= 0 ||
            SCREEN_HEIGHT <= 0)
            return;

        // Page 44 belongs to ModLoader and is outside SkyUI's aScreens[].
        // Draw only the SkyUI chrome here; ModLoader retains ownership of
        // its menu entries and their native rendering.

        // Header
        CFont::SetAlphaFade(255.0f);
        CFont::SetEdge(0);
        CFont::SetProportional(true);
        CFont::SetBackground(false, false);
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetJustify(false);
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetRightJustifyWrap(0.0f);
        CFont::SetDropShadowPosition(0);
        CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha()));
        CFont::SetColor(CRGBA(HUD_COLOUR_BLUEWHITE, GetAlpha()));
        CFont::SetFontStyle(FONT_GOTHIC);
        CFont::SetScale(ScaleY(skyMenuOptions.modloaderHeaderLayout.scaleX),
                        ScaleY(skyMenuOptions.modloaderHeaderLayout.scaleY));

        // SKYUI_MODLOADER_HEADER_OUTLINE_V1
        // Match the normal SkyUI header outline and letter spacing.
        const auto& cfg = skyMenuOptions.modloaderHeaderLayout;

        const float headerX = ScaleX(cfg.positionX);
        const float headerY = ScaleY(cfg.positionY);
        const float thickness = cfg.outlineThickness;
        const float headerLetterSpacing = ScaleX(cfg.letterSpacing);

        const plugin::char_t* headerText = textLoader.Get("SK_MODC");

        auto printModLoaderHeader = [&](float x, float y) {
            if (headerLetterSpacing == 0.0f && cfg.wordSpacing == 1.0f) {
                CFont::PrintString(x, y, headerText);
                return;
            }

            for (const unsigned char* p =
                     reinterpret_cast<const unsigned char*>(headerText);
                 *p; ++p) {

                // SKYUI_GOTHIC_WORD_SPACING_V1
                // Advance explicitly for spaces in Gothic header tracking.
                if (*p == 0x20) {
                    x += ScaleY(12.0f * cfg.wordSpacing);
                    if (p[1] != 0)
                        x += ScaleX(cfg.letterSpacing);
                    continue;
                }

                plugin::char_t glyph[2] = {
                    static_cast<plugin::char_t>(*p), 0
                };

                CFont::PrintString(x, y, glyph);
                x += CFont::GetStringWidth(glyph, false);

                if (p[1] != 0)
                    x += headerLetterSpacing;
            }
        };

        if (!menu->m_bGameNotLoaded &&
            cfg.outlineEnabled &&
            thickness > 0.0f) {

            CFont::SetColor(CRGBA(0, 0, 0, GetAlpha()));

            printModLoaderHeader(headerX - thickness, headerY);
            printModLoaderHeader(headerX + thickness, headerY);
            printModLoaderHeader(headerX, headerY - thickness);
            printModLoaderHeader(headerX, headerY + thickness);
        }

        CFont::SetColor(CRGBA(172, 203, 241, GetAlpha()));
        printModLoaderHeader(headerX, headerY);

        // ModLoader root mirrors the five initial frontend tabs.
        // Layout: GAME / CONTROLS / AUDIO, then DISPLAY / GRAPHICS.
        const int32_t modLoaderTabs[] = {
            TAB_SAV,
            TAB_CON,
            TAB_AUD,
            TAB_DIS,
            TAB_GRA
        };

        CFont::SetProportional(true);
        CFont::SetBackground(false, false);
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetJustify(false);
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetRightJustifyWrap(0.0f);

        // Match the normal SkyUI SA tab renderer exactly.
        CFont::SetEdge(0);
        CFont::SetDropShadowPosition(0);
        CFont::SetFontStyle(FONT_PRICEDOWN);
        CFont::SetScale(
            ScaleX(0.57f * skyMenuOptions.tabScale),
            ScaleY(1.0f * skyMenuOptions.tabScale)
        );

        float spacing = ScaleX(TABS_SPACING);

        auto GetModLoaderTabText =
            [&](int32_t tab) -> const plugin::char_t* {
                return textLoader.Get(tabs.at(tab).str);
            };

        auto GetModLoaderRowWidth =
            [&](int32_t first, int32_t rowCount) {
                float width = 0.0f;

                for (int32_t i = 0; i < rowCount; ++i) {
                    if (i > 0)
                        width += spacing;

                    width += GetSkyTabTrackedWidth(
                        GetModLoaderTabText(
                            modLoaderTabs[first + i]
                        )
                    );
                }

                return width;
            };

        const int32_t firstRowCount = 3;
        const int32_t secondRowCount = 2;

        const float firstRowWidth =
            GetModLoaderRowWidth(0, firstRowCount);

        const float secondRowWidth =
            GetModLoaderRowWidth(
                firstRowCount,
                secondRowCount
            );

        float x =
            (SCREEN_WIDTH - firstRowWidth) / 2.0f;

        float y = ScaleY(410.0f);

        for (int32_t index = 0; index < 5; ++index) {
            if (index == firstRowCount) {
                x =
                    (SCREEN_WIDTH - secondRowWidth) /
                    2.0f;

                y = ScaleY(432.0f);
            }

            const int32_t tab =
                modLoaderTabs[index];

            const plugin::char_t* str =
                GetModLoaderTabText(tab);

            const float width =
                GetSkyTabTrackedWidth(str);

            CRGBA colour(
                215, 146, 24, GetAlpha()
            );

            CRect rect;
            rect.left   = x;
            rect.top    = y + ScaleY(-3.0f);
            rect.right  = x + width;
            rect.bottom = rect.top + ScaleY(22.0f);


            modLoaderTabHitboxes[index] = rect;

                        // SKYUI_MODLOADER_GOLD_SELECTION
            // Match normal SkyUI mouse, keyboard and controller tab colors.
            const bool selectedModLoaderTab = (currentTab == tab);
            const bool browsingModLoaderTabs = (currentInput == INPUT_TAB);

            const bool modLoaderMouseHover =
                menu->m_bShowMouse &&
                menu->m_nMousePosX >= rect.left &&
                menu->m_nMousePosX <= rect.right &&
                menu->m_nMousePosY >= rect.top &&
                menu->m_nMousePosY <= rect.bottom;

            const bool modLoaderKeyboardHover =
                selectedModLoaderTab && browsingModLoaderTabs;

            const bool modLoaderHovered =
                modLoaderMouseHover || modLoaderKeyboardHover;

            // Keyboard/controller focus: white.
            // Mouse hover: pale yellow.
            if (modLoaderKeyboardHover) {
                colour = CRGBA(255, 255, 255, GetAlpha());
            }
            else if (modLoaderMouseHover) {
                colour = CRGBA(226, 192, 99, GetAlpha());
            }
            else if (selectedModLoaderTab) {
                colour = CRGBA(255, 255, 255, GetAlpha());
            }
            else {
                colour = CRGBA(215, 146, 24, GetAlpha());
            }

            CFont::SetColor(colour);

            const float tabHoverProgress =
                GetSkyTabHoverProgress(tab, modLoaderHovered);

            const float scaleFactorX =
                1.0f +
                (skyMenuOptions.menuTabHoverScaleX - 1.0f) *
                tabHoverProgress;

            const float scaleFactorY =
                1.0f +
                (skyMenuOptions.menuTabHoverScaleY - 1.0f) *
                tabHoverProgress;

            const float baseScaleX =
                ScaleX(0.57f * skyMenuOptions.tabScale);
            const float baseScaleY =
                ScaleY(1.0f * skyMenuOptions.tabScale);

            CFont::SetScale(
                baseScaleX * scaleFactorX,
                baseScaleY * scaleFactorY);

            const float animatedX =
                x - width * (scaleFactorX - 1.0f) * 0.5f;

            PrintSkyTabTracked(animatedX, y, str);

            CFont::SetScale(baseScaleX, baseScaleY);

            x += width + spacing;
        }
        modLoaderTabHitboxesValid = true;

        // ModLoader page 44 bypasses the normal KnownMenu helper lifecycle.
        ClearHelpText();
        SetHelpText(4, "FE_HLPG");
        DrawHelpText(menu);

        const float modLoaderHelpX = ScaleX(skyMenuOptions.helperLeftX + skyMenuOptions.helperLayout.offsetX);
        const float modLoaderHelpY = ScaleY(skyMenuOptions.helperStartY + skyMenuOptions.helperLayout.offsetY);

        const auto drawModLoaderLeftHelp =
            [&](const std::string& key, float y) {

                const bool controllerMode =
                    ShowControllerPrompts();

                const bool promptDrawn =
                    controllerMode
                        ? (
                            ShouldDrawControllerHelpPrompt(key, true)
                                ? DrawControllerHelpPrompt(
                                    key,
                                    modLoaderHelpX,
                                    y,
                                    false)
                                : false
                        )
                        : DrawPcHelpPrompt(
                            key,
                            modLoaderHelpX,
                            y,
                            false);

                if (!promptDrawn && controllerMode) {
                    const plugin::char_t* str =
                        GetGtaHelperText(key);

                    CFont::PrintString(
                        modLoaderHelpX,
                        y,
                        str);
                }
            };
        drawModLoaderLeftHelp(
            "FEDS_SE",
            modLoaderHelpY);

        drawModLoaderLeftHelp(
            "FE_HLPE",
            modLoaderHelpY + ScaleY(skyMenuOptions.helperRowSpacing));
    }
    static void __fastcall DrawSaFrontend(CMenuManager* menu, void*) {
        saCursorDraws.clear();
        deferSaCursor = true;

        // Remove ModLoader's native seventh BACK entry. SkyUI handles
        // Back/Esc separately, so ML_FTB must not participate in native
        // keyboard/controller navigation, mouse hover, or mouse clicks.
        if (modLoader &&
            menu->m_nCurrentMenuPage == MENUPAGE_MODLOADER) {

            auto* modLoaderScreens =
                *reinterpret_cast<CMenuScreen**>(0x576B38);

            if (modLoaderScreens) {
                auto& page =
                    modLoaderScreens[MENUPAGE_MODLOADER];

                for (int32_t i = 0; i < NUM_ENTRIES; ++i) {
                    auto& entry = page.m_aEntries[i];

                    if (!strcmp(
                            entry.m_EntryName,
                            "ML_FTB")) {

                        entry.m_EntryName[0] = '\0';
                        entry.m_nAction = MENUACTION_NOTHING;
                        entry.m_nSaveSlot = 0;
                        entry.m_nTargetMenu = MENUPAGE_NONE;

                        break;
                    }
                }
            }
        }

        // Preserve ModLoader's native GXT keys and runtime text.
        // SKYUI_MAP_AREA_NAME_NATIVE_DRAW_OFFSET
        // Temporary map-only position adjustment.
        static float skyAreaDrawY = 0.0f;

        const bool mapAreaPage =
            menu && menu->m_nCurrentMenuPage == MENUPAGE_MAP;

        const uint32_t mapAreaOriginalRef = mapAreaPage
            ? *reinterpret_cast<const uint32_t*>(0x575F4A)
            : 0u;

        const bool mapAreaCanAdjust =
            mapAreaPage && SCREEN_HEIGHT > 0.0f &&
            (mapAreaOriginalRef == 0x865350 ||
             mapAreaOriginalRef == 0x858FCC);

        if (mapAreaCanAdjust) {
            const float originalY =
                *reinterpret_cast<const float*>(
                    static_cast<uintptr_t>(mapAreaOriginalRef));

            constexpr float skyAreaReferenceHeight = 1080.0f;
            // Preserve the approved 1080p offset proportionally.
            skyAreaDrawY = originalY + (20.0f / skyAreaReferenceHeight);

            plugin::patch::SetInt(
                0x575F4A,
                static_cast<int32_t>(
                    reinterpret_cast<uintptr_t>(&skyAreaDrawY)));
        }

        // SKYUI_MAP_LEGEND_FIX_TOGGLE_V1
        // SKYUI_MAP_LEGEND_LAYOUT_UP_30PX
        // GTA SA 1.0 US native map legend positioning.
        // Experimentally shift background and columns upward.

        static float skyLegendAdjusted[5] = {};

        const uintptr_t skyLegendOperands[5] = {
            0x576048, // Background top
            0x576243, // Legend column
            0x576198, // Legend column
            0x575FFA, // Native row-height increment
            0x575FD0  // Background height-loop origin
        };

        uint32_t skyLegendOriginal[5] = {};

        bool skyLegendActive = false;

        if (skyMenuOptions.mapLegendFix && menu &&
            menu->m_nCurrentMenuPage == MENUPAGE_MAP &&
            SCREEN_HEIGHT > 0.0f) {

            bool refsValid = true;

            for (int i = 0; i < 5; ++i) {
                skyLegendOriginal[i] =
                    *reinterpret_cast<const uint32_t*>(
                        skyLegendOperands[i]);

                // Only accept references into GTA's
                // expected constant-data region.
                if (skyLegendOriginal[i] < 0x850000 ||
                    skyLegendOriginal[i] >= 0x870000) {
                    refsValid = false;
                }
            }

            if (refsValid) {
                float originalValues[5] = {};

                for (int i = 0; i < 5; ++i) {
                    originalValues[i] =
                        *reinterpret_cast<const float*>(
                            static_cast<uintptr_t>(
                                skyLegendOriginal[i]));
                }

                // Validate expected native legend constants.
                if (skyLegendOriginal[4] == skyLegendOriginal[0] &&
                    originalValues[0] > 0.15f &&
                    originalValues[0] < 0.30f &&
                    originalValues[1] > 0.15f &&
                    originalValues[1] < 0.30f &&
                    originalValues[2] > 0.15f &&
                    originalValues[2] < 0.30f &&
                    originalValues[3] > 0.02f &&
                    originalValues[3] < 0.08f) {

                    // SKYUI_LEGEND_11_ROW_PIVOT_V2
                    // GTA SA 1.0 US native Map Legend.
                    // Center smaller legends normally.
                    // After 11 rows, move upward progressively.

                    const uint16_t legendCount =
                        *reinterpret_cast<const volatile uint16_t*>(
                            0xBA86B8);

                    const unsigned int legendRows =
                        legendCount == 0u
                            ? 1u
                            : (static_cast<unsigned int>(legendCount) + 1u) / 2u;

                    constexpr unsigned int pivotRows = 11u;

                    // GTA native row spacing, normalized to 448 units.
                    const float nativeRowPitch = originalValues[3];

                    // Native row-dependent background height estimate.
                    const float nativePanelHeight =
                        (static_cast<float>(legendRows) + 2.0f) *
                        nativeRowPitch;

                    constexpr float titleOverhang = 16.0f / 448.0f;
                    constexpr float screenMargin = 0.02f;

                    // Basic center for the complete legend envelope.
                    const float centeredTop =
                        (1.0f - nativePanelHeight + titleOverhang) *
                        0.5f;

                    // Additional upward movement above 11 rows.
                    // This supplements normal half-row centering.
                    constexpr float extraLiftPerRow = 0.35f;

                    const unsigned int overflowRows =
                        legendRows > pivotRows
                            ? legendRows - pivotRows
                            : 0u;

                    const float extraLift =
                        static_cast<float>(overflowRows) *
                        nativeRowPitch *
                        extraLiftPerRow;

                    const float desiredTop =
                        centeredTop - extraLift;

                    // Protect the title and maintain screen boundaries.
                    const float minimumTop =
                        titleOverhang + screenMargin;

                    const float maximumTop =
                        1.0f - nativePanelHeight - screenMargin;

                    const float targetTop =
                        maximumTop >= minimumTop
                            ? std::max(
                                minimumTop,
                                std::min(desiredTop, maximumTop))
                            : minimumTop;

                    // Existing delta calculation remains below.
const float delta =
                        originalValues[0] - targetTop;

                    // Move the background and both columns together.
                    for (int i = 0; i < 3; ++i) {
                        skyLegendAdjusted[i] =
                            originalValues[i] - delta;
                    }

                    // Restore GTA's native row-dependent background sizing.
                    // No experimental 0.820/0.945 multiplier.
                    skyLegendAdjusted[3] = originalValues[3];

                    // SKYUI_LEGEND_SYNC_BACKGROUND_ORIGIN
                    // Move the background height-loop origin
                    // together with the already-adjusted background top.
                    skyLegendAdjusted[4] = skyLegendAdjusted[0];
for (int i = 0; i < 5; ++i) {
                        plugin::patch::SetInt(
                            skyLegendOperands[i],
                            static_cast<int32_t>(
                                reinterpret_cast<uintptr_t>(
                                    &skyLegendAdjusted[i])));
                    }

                    skyLegendActive = true;
                }
            }
        }

        // SKYUI_SAVE_NATIVE_DRAW_POINTER_V7
        // onProcess.after restores the real cursor before rendering. The
        // native frontend render pass also runs hover checks, so shield it
        // just while drawing native Save Game, then restore for SkyUI tabs.
        const bool shieldNativeDraw =
            IsSkySavePicker(menu) && saveTabInputBlockedFrame;
        float realDrawX = 0.0f, realDrawY = 0.0f;
        float realOldDrawX = 0.0f, realOldDrawY = 0.0f;
        float realTempDrawX = 0.0f, realTempDrawY = 0.0f;
        if (shieldNativeDraw) {
            realDrawX = static_cast<float>(menu->m_nMousePosX);
            realDrawY = static_cast<float>(menu->m_nMousePosY);
            realOldDrawX = static_cast<float>(menu->m_nMouseOldPosX);
            realOldDrawY = static_cast<float>(menu->m_nMouseOldPosY);
            realTempDrawX = static_cast<float>(menu->m_nMouseTempPosX);
            realTempDrawY = static_cast<float>(menu->m_nMouseTempPosY);
            menu->m_nMousePosX = 0;
            menu->m_nMousePosY = 0;
            menu->m_nMouseOldPosX = 0;
            menu->m_nMouseOldPosY = 0;
            menu->m_nMouseTempPosX = 0;
            menu->m_nMouseTempPosY = 0;
        }
        plugin::CallMethod<0x57B750, CMenuManager*>(menu);
        if (shieldNativeDraw) {
            menu->m_nMousePosX = realDrawX;
            menu->m_nMousePosY = realDrawY;
            menu->m_nMouseOldPosX = realOldDrawX;
            menu->m_nMouseOldPosY = realOldDrawY;
            menu->m_nMouseTempPosX = realTempDrawX;
            menu->m_nMouseTempPosY = realTempDrawY;
            // The cursor was queued by our existing deferred cursor hook
            // using masked (0,0). Reposition its queued rectangles so it
            // still renders at the player's real pointer location.
            for (auto& draw : saCursorDraws) {
                draw.rect.left += realDrawX;
                draw.rect.right += realDrawX;
                draw.rect.top += realDrawY;
                draw.rect.bottom += realDrawY;
            }
        }

        // Restore native operands after the map draw.
        if (skyLegendActive) {
            for (int i = 0; i < 5; ++i) {
                const uint32_t ourRef =
                    static_cast<uint32_t>(
                        reinterpret_cast<uintptr_t>(
                            &skyLegendAdjusted[i]));

                if (*reinterpret_cast<const uint32_t*>(
                        skyLegendOperands[i]) == ourRef) {

                    plugin::patch::SetInt(
                        skyLegendOperands[i],
                        static_cast<int32_t>(
                            skyLegendOriginal[i]));
                }
            }
        }

        if (mapAreaCanAdjust) {
            const uint32_t ourRef =
                static_cast<uint32_t>(
                    reinterpret_cast<uintptr_t>(&skyAreaDrawY));

            if (*reinterpret_cast<const uint32_t*>(0x575F4A) == ourRef) {
                plugin::patch::SetInt(
                    0x575F4A,
                    static_cast<int32_t>(mapAreaOriginalRef));
            }
        }
        deferSaCursor = false;
        SkyRenderStateGuard renderState;

                // SKYUI_CUSTOM_OVERVIEW_BORDER_V2_DRAW
        // Apply only to the pause-menu MAP preview.
        // Never draw this border on the expanded map.
        if (menu &&
            menu->m_nCurrentMenuPage == MENUPAGE_MAP &&
            currentInput != INPUT_STANDARD &&
            skyMenuOptions.mapBorderEnabled &&
            !skyMenuOptions.mapRemoveBorder &&
            SCREEN_WIDTH > 0.0f &&
            SCREEN_HEIGHT > 0.0f) {

            // Initial native 448-unit reference alignment.
            // SKYUI_BORDER_NATIVE_SIZE_V4
            const float mapSide = ScaleY(300.0f);
            const float thickness = ScaleY(5.0f);

            const float left = (SCREEN_WIDTH - mapSide) * 0.5f;
            const float top = (SCREEN_HEIGHT - mapSide) * 0.5f;
            const float right = left + mapSide;
            const float bottom = top + mapSide;

            const CRGBA frameColor(
                static_cast<unsigned char>(skyMenuOptions.mapBorderR),
                static_cast<unsigned char>(skyMenuOptions.mapBorderG),
                static_cast<unsigned char>(skyMenuOptions.mapBorderB),
                static_cast<unsigned char>(skyMenuOptions.mapBorderA)
            );

            RwRenderStateSet(
                rwRENDERSTATEZTESTENABLE, (void*)FALSE);
            RwRenderStateSet(
                rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);
            RwRenderStateSet(
                rwRENDERSTATESRCBLEND, (void*)rwBLENDSRCALPHA);
            RwRenderStateSet(
                rwRENDERSTATEDESTBLEND, (void*)rwBLENDINVSRCALPHA);

            CSprite2d::DrawRect(
                CRect(left - thickness, top - thickness,
                      right + thickness, top),
                frameColor);

            CSprite2d::DrawRect(
                CRect(left - thickness, bottom,
                      right + thickness, bottom + thickness),
                frameColor);

            CSprite2d::DrawRect(
                CRect(left - thickness, top,
                      left, bottom),
                frameColor);

            CSprite2d::DrawRect(
                CRect(right, top,
                      right + thickness, bottom),
                frameColor);
        }
// Match the original 1.3 SA frontend ordering:
        // draw normal SkyUI chrome after the native frontend pass.
        DrawFront(menu);
        // SKYUI_NATIVE_DELETE_V5910_FINAL: question drawn by GTA.
        if (menu->m_nCurrentMenuPage == MENUPAGE_GALLERY) {
            if (!cameraPreviewSaveSuccessActive) DrawGallery(menu);
            DrawCameraSaveConfirm();
            if (!IsNativeCameraSuccessPage(menu)) DrawCameraSaveSuccess();
        }

        DrawSaModLoaderChrome(menu);
        CFont::DrawFonts();
        for (const auto& cursor : saCursorDraws) cursor.sprite->Draw(cursor.rect, cursor.color);
        saCursorDraws.clear();
    }

    // SKYUI_NATIVE_QUIT_PRINT_TRACE_V5910
    // Temporary, read-only observation of the four verified native
    // DrawStandardMenu -> CFont::PrintString call sites. Does not affect text.
    static void __cdecl SkyV5910NativePrintTrace(float x, float y, const plugin::char_t* str) {
        if (FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_EXIT && str) {
            static unsigned int recorded = 0;
            if (recorded < 160) {
                // ASCII-safe projection for diagnostic purposes only.
                char display[160] = {};
                unsigned int i = 0;
                for (; i < 159 && str[i]; ++i) {
                    const unsigned int ch = static_cast<unsigned int>(str[i]);
                    display[i] = ch >= 32 && ch < 127 ? static_cast<char>(ch) : '?';
                }
                display[i] = 0;
                FILE* f = std::fopen("SkyUI_V5910_NativePrintCalls.log", "a");
                if (f) {
                    std::fprintf(f, "page=35 x=%.5f y=%.5f text=%s\n", x, y, display);
                    std::fclose(f);
                }
                ++recorded;
            }
        }
        CFont::PrintString(x, y, str);
    }
    static void SkyV5910InstallNativePrintTrace() {
        // Only replace each call if GTA SA 1.0 US still has its original bytes.
        // Otherwise leave that site alone (other ASIs may hook it).
        static const uintptr_t sites[] = {0x579698, 0x579878, 0x57A1FA, 0x57A405};
        static const unsigned char callBytes[][5] = {
            {0xE8,0x63,0x10,0x1A,0x00},
            {0xE8,0x83,0x0E,0x1A,0x00},
            {0xE8,0x01,0x05,0x1A,0x00},
            {0xE8,0xF6,0x02,0x1A,0x00}
        };
        for (int i = 0; i < 4; ++i) {
            if (std::memcmp(reinterpret_cast<const void*>(sites[i]), callBytes[i], 5) == 0)
                plugin::patch::RedirectCall(sites[i], SkyV5910NativePrintTrace);
        }
    }
    static void InstallSaFrontend() {
        // IDB: DrawFrontEnd tail-jumps to DrawBackground, E9 27 F4 FF FF.
        const uint8_t expected[] = {0xE9, 0x27, 0xF4, 0xFF, 0xFF};
        if (memcmp(reinterpret_cast<const void*>(0x57C324), expected, sizeof(expected)) != 0) {
            return;
        }
        plugin::patch::RedirectJump(0x57C324, DrawSaFrontend);
        SkyV5910InstallNativePrintTrace();
        saFrontendInstalled = true;
        InstallSaCursor();
    }
#endif


    SkyUI() {
        // Every inherited hook below uses the 1.0 address map.
        if (!plugin::IsSupportedGameVersion()) return;
        std::string iniName = PLUGIN_FILENAME;
        iniName = iniName.substr(0, iniName.find_last_of('.')) + ".ini";
        skyMenuOptions.Load(PLUGIN_PATH(iniName.c_str()));
        ReloadGalleryDeleteCursorSettings();
        ReloadGalleryTopRowSettings();
        ReloadGalleryPositionSettings();
#ifdef GTASA
        TraceSaveTabInput("asi-startup", -1, nullptr);
#endif
        if (!skyMenuOptions.enabled) return;
#ifdef GTASA
#endif

#ifdef GTA3
        // No green bar
        plugin::patch::Nop(0x47C597, 5);

        //auto drawHeader = [](float, float, wchar_t* str) {
        //
        //};
        //plugin::patch::RedirectCall(0x47AF76, LAMBDA(void, __cdecl, drawHeader, float, float, wchar_t*));
        plugin::patch::Nop(0x47AF76, 5);

        auto drawAction = [](float, float, wchar_t* str) {
            CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 64.0f + GetMenuOffsetX()));
            CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)GetAlpha());
            CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)GetAlpha());
            CFont::PrintString(ScaleXKeepCentered(64.0f + GetMenuOffsetX()), ScaleY(64.0f), str);
        };
        plugin::patch::RedirectCall(0x47B132, LAMBDA(void, __cdecl, drawAction, float, float, wchar_t*));

        auto drawBriefs = [](float, float y, wchar_t* str) {
            CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 64.0f + GetMenuOffsetX()));
            CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)GetAlpha());
            CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)GetAlpha());

#if defined(GTA3) && defined(LC01)
            SetLCSFontStyle();
#endif
            CFont::PrintString(ScaleXKeepCentered(52.0f + GetMenuOffsetX()), y + ScaleY(38.0f + MENU_OFFSET_Y), str);
        };
        plugin::patch::RedirectCall(0x484F3A, LAMBDA(void, __cdecl, drawBriefs, float, float, wchar_t*));

        static int32_t previousOrientation = -1;
        auto drawLeftString = [](float, float y, wchar_t* str) {


            CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)GetAlpha());
            CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)GetAlpha());

            if (FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_CONTROLLER_PS2)
                CFont::SetOrientation(ALIGN_LEFT);

            int32_t action = aScreens[FrontEndMenuManager.m_nCurrentMenuPage].m_aEntries[currentEntryOnLoopHackyHacky].m_nAction;
            if (!menuOptionOrientationsMap.empty()) {
                auto orientation = menuOptionOrientationsMap.find(action);

                if (orientation != menuOptionOrientationsMap.end()) {
                    previousOrientation = CFont::Details.m_bCentre ? ALIGN_CENTER : CFont::Details.m_bRightJustify ? ALIGN_RIGHT : ALIGN_LEFT;
                    CFont::SetOrientation((eFontAlignment)orientation->second);
                }
            }

#if defined(GTA3) && defined(LC01)
            float x = ScaleX(64.0f);

            if (CFont::Details.m_bCentre)
                x = SCREEN_WIDTH / 2;

            CFont::PrintString(x, y, str);
#else
            float center = 0.0f;

            if (CFont::Details.m_bCentre)
                center = 240.0f;

            CFont::PrintString(ScaleXKeepCentered(64.0f + center + GetMenuOffsetX()), y, str);

#endif
            if (previousOrientation != -1)
                CFont::SetOrientation((eFontAlignment)previousOrientation);
        };
        plugin::patch::RedirectCall(0x47C666, LAMBDA(void, __cdecl, drawLeftString, float, float, wchar_t*));


        auto drawRightString = [](float, float y, wchar_t* str) {
            CFont::SetOrientation(ALIGN_RIGHT);
            CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)GetAlpha());
            CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)GetAlpha());

#if defined(GTA3) && defined(LC01)
            CFont::PrintString(SCREEN_WIDTH - ScaleX(64.0f + GetMenuOffsetX()), y, str);
#else
            CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 64.0f + GetMenuOffsetX()), y, str);
#endif

            if (previousOrientation != -1) {
                CFont::SetOrientation((eFontAlignment)previousOrientation);
                previousOrientation = -1;
            }
        };
        plugin::patch::RedirectCall(0x47C74C, LAMBDA(void, __cdecl, drawRightString, float, float, wchar_t*));
        plugin::patch::SetUChar(0x47DA11 + 6, 255);

            // Stats
            if (0) {
                auto drawCrimRa = [](float, float, wchar_t* str) {
                    CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)GetAlpha());
                    CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)GetAlpha());

#if defined(GTA3) && defined(LC01)
                    SetLCSFontStyle();
                    str = UpperCase(str);
#endif
                    CFont::PrintString(ScaleXKeepCentered(64.0f + GetMenuOffsetX()), ScaleY(52.0f + MENU_OFFSET_Y), str);
                };
                plugin::patch::RedirectCall(0x4825AD, LAMBDA(void, __cdecl, drawCrimRa, float, float, wchar_t*));

                auto drawRate = [](float, float, wchar_t* str) {
                    char buff[32];
                    sprintf(buff, "%d", CStats::FindCriminalRatingNumber());

                    float x = CFont::GetStringWidth(buff, 1);
                    CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)GetAlpha());
                    CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)GetAlpha());
                    CFont::SetRightJustifyOn();

#if defined(GTA3) && defined(LC01)
                    SetLCSFontStyle();
                    str = UpperCase(str);
#endif
                    CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 64.0f + GetMenuOffsetX() - 16.0f) - x, ScaleY(52.0f + MENU_OFFSET_Y), str);
                };
                plugin::patch::RedirectCall(0x482620, LAMBDA(void, __cdecl, drawRate, float, float, wchar_t*));

                auto drawRate2 = [](float, float, wchar_t* str) {
                    CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)GetAlpha());
                    CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)GetAlpha());
                    CFont::SetRightJustifyOn();

#if defined(GTA3) && defined(LC01)
                    SetLCSFontStyle();
                    str = UpperCase(str);
#endif
                    CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 64.0f + GetMenuOffsetX()), ScaleY(52.0f + MENU_OFFSET_Y), str);
                };
                plugin::patch::RedirectCall(0x4826D0, LAMBDA(void, __cdecl, drawRate2, float, float, wchar_t*));

                auto drawStatLeft = [](float, float y, wchar_t* str) {
                    CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 64.0f + GetMenuOffsetX()));
                    CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)GetAlpha());
                    CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)GetAlpha());

#if defined(GTA3) && defined(LC01)
                    SetLCSFontStyle(true);
#endif
                    CFont::PrintString(ScaleXKeepCentered(64.0f + GetMenuOffsetX()), y + ScaleY(30.0f + MENU_OFFSET_Y), str);
                };
                plugin::patch::RedirectCall(0x4824E1, LAMBDA(void, __cdecl, drawStatLeft, float, float, wchar_t*));


                auto drawStatRight = [](float, float y, wchar_t* str) {
                    CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 64.0f + GetMenuOffsetX()));
                    CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)GetAlpha());
                    CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)GetAlpha());

#if defined(GTA3) && defined(LC01)
                    SetLCSFontStyle(true);
#endif
                    CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 64.0f + GetMenuOffsetX()), y + ScaleY(30.0f + MENU_OFFSET_Y), str);
                };
                plugin::patch::RedirectCall(0x482527, LAMBDA(void, __cdecl, drawStatRight, float, float, wchar_t*));
            }
        else
            plugin::patch::Nop(0x47AE6F, 7);

        plugin::patch::Nop(0x4827AE, 5); // No stats header

        // No help text
        plugin::patch::Nop(0x47F107, 7);

        // No sliders
        plugin::patch::RedirectJump(0x47CA11, (void*)0x47D9B9);
#elif GTAVC

        // No help text
        plugin::patch::Nop(0x48F9AF, 5);

        // No green bar
        plugin::patch::Nop(0x49F4D6, 5);
        plugin::patch::Nop(0x49FB7E, 5);

        //plugin::patch::Nop(0x4A269F, 8);
        //plugin::patch::Nop(0x4985BD, 8);
        //plugin::patch::Nop(0x4985C5, 8);

        // No background
        //plugin::patch::Nop(0x4A21E0, 5);
        plugin::patch::Nop(0x4A2DB9, 5);
        plugin::patch::Nop(0x4A2EB3, 5);
        plugin::patch::Nop(0x4A2FC2, 5);
        plugin::patch::Nop(0x4A2831, 5);
        plugin::patch::Nop(0x4A292B, 5);
        plugin::patch::Nop(0x4A2A34, 5);
        plugin::patch::Nop(0x4A30D1, 5);
        plugin::patch::Nop(0x4A271E, 17);
        plugin::patch::Nop(0x4A2CA6, 17);

        // No map
        plugin::patch::SetUChar(0x4A2CBE, 0xEB);
        plugin::patch::SetUChar(0x4A2736, 0xEB);

        // No logo
        plugin::patch::Set<BYTE>(0x4A330B + 1, 0x85);
        plugin::patch::Set<BYTE>(0x4A3302 + 6, -1);

        auto drawHeader = [](float, float, wchar_t* str) {
            CFont::SetScale(ScaleX(1.0f), ScaleY(2.2f));
            CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 30.0f + GetMenuOffsetX()), ScaleY(32.0f), str);
        };
        plugin::patch::RedirectCall(0x49E3D9, (void(__cdecl*)(float, float, wchar_t*))drawHeader);

        auto drawHeaderShadow = [](float, float, wchar_t* str) {
            CFont::SetScale(ScaleX(1.0f), ScaleY(2.2f));
            CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 36.0f + GetMenuOffsetX()), ScaleY(36.0f), str);
        };
        plugin::patch::RedirectCall(0x49E30E, (void(__cdecl*)(float, float, wchar_t*))drawHeaderShadow);

        auto drawAction = [](float, float, wchar_t* str) {
            CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 64.0f + GetMenuOffsetX()));
            CFont::PrintString(ScaleXKeepCentered(92.0f + GetMenuOffsetX()), ScaleY(92.0f), str);
        };
        plugin::patch::RedirectCall(0x49E656, (void(__cdecl*)(float, float, wchar_t*))drawAction);

        auto drawLeftString = [](float x, float y, wchar_t* str) {
            float _x = x;
            if (SCREEN_WIDTH != DEFAULT_SCREEN_WIDTH) {
                _x = x / (0.0015625 * SCREEN_WIDTH);
            }

            CFont::PrintString(ScaleXKeepCentered(_x), y, str);
        };
        plugin::patch::RedirectCall(0x49FCAD, (void(__cdecl*)(float, float, wchar_t*))drawLeftString);

        auto leftStringTextGet = [](CText*, uint32_t, const char* str) SKY_FASTCALL_LAMBDA {
            return textLoader.Get(str);
        };
        plugin::patch::RedirectCall({ 0x49EE23, 0x49EAB8 }, LAMBDA(const plugin::char_t*, __fastcall, leftStringTextGet, CText*, uint32_t, const char*));

        auto drawRightString = [](float, float y, wchar_t* str) {
            CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 84.0f + GetMenuOffsetX()), y, str);
        };
        plugin::patch::RedirectCall(0x49FE4E, (void(__cdecl*)(float, float, wchar_t*))drawRightString);

        // No blue background
        plugin::patch::Nop(0x49BB31, 5);
        plugin::patch::Nop(0x49E1B5, 5);

        auto drawStatLeftString = [](float, float y, wchar_t* str) {
            CFont::SetScale(ScaleX(0.43f), ScaleY(0.75f));
            CFont::PrintString(ScaleXKeepCentered(110.0f + GetMenuOffsetX()), y, str);
        };
        plugin::patch::RedirectCall(0x49C0F3, (void(__cdecl*)(float, float, wchar_t*))drawStatLeftString);

        auto drawStatRightString = [](float, float y, wchar_t* str) {
            CFont::SetScale(ScaleX(0.43f), ScaleY(0.75f));
            CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 110.0f + GetMenuOffsetX()), y, str);
        };
        plugin::patch::RedirectCall(0x49C135, (void(__cdecl*)(float, float, wchar_t*))drawStatRightString);

        auto drawBriefs = [](float, float y, wchar_t* str) {
            CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 82.0f + GetMenuOffsetX()));
            CFont::Details.m_Color.a = std::min<unsigned int>(CFont::Details.m_Color.a, GetAlpha());
            CFont::Details.m_DropColor.a = std::min<unsigned int>(CFont::Details.m_DropColor.a, GetAlpha());

#if defined(GTA3) && defined(LC01)
            SetLCSFontStyle();
#endif
            CFont::PrintString(ScaleXKeepCentered(92.0f + GetMenuOffsetX()), y, str);
        };
        plugin::patch::RedirectCall(0x49A59F, LAMBDA(void, __cdecl, drawBriefs, float, float, wchar_t*));

        // No sliders
        plugin::patch::RedirectJump(0x4A00B8, (void*)0x4A00F1);

        // No radio icons
        //plugin::patch::Nop(0x49DFF6, 7);

        const float yoff = 0.85f;
        plugin::patch::SetFloat(0x68D718, 0.63616073 * yoff);
        plugin::patch::SetFloat(0x68D704, 0.78125 * yoff);
        plugin::patch::SetFloat(0x68D724, 0.13392857 * yoff);
        plugin::patch::SetFloat(0x68D720, 0.64285713 * yoff);
        plugin::patch::SetFloat(0x68D79C, 0.73660713 * yoff);
        plugin::patch::SetFloat(0x68D7AC, 0.7098214 * yoff);
        plugin::patch::SetFloat(0x68D7B4, 0.6785714 * yoff);

        //plugin::patch::SetFloat(0x68D6AC, 0.71651787 * yoff);
        static float f = 0.71651787 * yoff;
        plugin::patch::SetPointer(0x49D9A2 + 2, &f);
        plugin::patch::SetPointer(0x49DA22 + 2, &f);
        plugin::patch::SetPointer(0x49DCA0 + 2, &f);
        plugin::patch::SetPointer(0x49DD20 + 2, &f);

        plugin::patch::SetFloat(0x68D78C, 0.68526787 * yoff);
        plugin::patch::SetFloat(0x68D77C, 0.7433036 * yoff);
        plugin::patch::SetFloat(0x68D4E8, 0.044642858 * yoff);
        plugin::patch::SetFloat(0x68D744, 0.62053573 * yoff);

        plugin::patch::RedirectJump(0x4A3241, (void*)0x4A325E);
        plugin::patch::RedirectJump(0x4A3290, (void*)0x4A32AD);

        // Setup skin
        plugin::patch::Nop(0x4998FA, 5);
        plugin::patch::Nop(0x4984B7, 5);

        plugin::patch::SetChar(0x49955E + 6, -1);
        plugin::patch::Nop(0x499526, 7);
        plugin::patch::Nop(0x4995EF, 7);
#elif GTASA
        // Native photo save call: IDB 0x70539D -> JPegCompressScreenToFile 0x5D0820.
        // If another mod owns it, leave that mod's capture pipeline untouched.
        if (*reinterpret_cast<const uint8_t*>(0x70539D) == 0xE8 &&
            0x7053A2 + *reinterpret_cast<const int32_t*>(0x70539E) == 0x5D0820) {
            auto savePhoto = [](RwCamera* camera, const char* name) {
                                // SKYUI_CAMERA_SAVE_PATH_V17
                std::error_code ec;
                const auto directory = GalleryDirectory();

                if (!directory.empty()) {
                    std::filesystem::create_directories(directory, ec);
                    ec.clear();
                }

                // Preserve GTA's original JPEG writer.
                plugin::Call<0x5D0820>(camera, name);

                const std::filesystem::path requestedPath =
                    (name && *name) ? std::filesystem::path(name) :
                    std::filesystem::path();

                std::filesystem::path resolvedPath;
                bool saved = false;

                auto checkPhoto = [&](const std::filesystem::path& candidate) {
                    if (candidate.empty() || saved)
                        return;

                    ec.clear();
                    const auto size = std::filesystem::file_size(candidate, ec);

                    const std::string details =
                        std::string("CHECK path=") + candidate.string() +
                        " error=" + ec.message() +
                        " size=" + std::to_string(ec ? 0 : size);

                    CameraPreviewTrace(details.c_str());

                    if (!ec && size > 0) {
                        saved = true;
                        resolvedPath = candidate;
                    }
                };

                CameraPreviewTrace(
                    (std::string("PHOTO_NAME=") +
                     requestedPath.string()).c_str());

                CameraPreviewTrace(
                    (std::string("GALLERY_DIR=") +
                     directory.string()).c_str());

                checkPhoto(requestedPath);

                if (!saved && !directory.empty() && !requestedPath.empty()) {
                    checkPhoto(directory / requestedPath.filename());
                }

                CameraPreviewTrace(
                    saved ? "PHOTO_SAVED" : "PHOTO_SAVE_FAILED");
                galleryStatus = saved
                    ? "Photograph saved"
                    : "Could not save photograph";

                scanGalleryPhotos = true;

                // Queue the successfully written photograph.
                // Frontend transition happens later, outside this callback.
                if (saved && name && *name) {
                    cameraPreviewPendingPath = resolvedPath;
                    cameraPreviewPending = true;
                    CameraPreviewTrace("PREVIEW_QUEUED");
                }
            };
            plugin::patch::RedirectCall(0x70539D, LAMBDA(void, __cdecl, savePhoto, RwCamera*, const char*));
        }

        // No half size map key.
        // SKYUI_MAP_FONT_DIAGNOSTIC_V1
        // Temporarily preserve both native map instructions.
        // plugin::patch::Nop(0x57516D, 4);
        // plugin::patch::Nop(0x576307, 4);

        // SKYUI_NATIVE_GREY_MAP_BORDER_NOP
        // GTA SA 1.0 US: disable native grey overview-map border.
        // Only patch the known five-byte original instruction.
        const auto* skyNativeMapBorder =
            reinterpret_cast<const uint8_t*>(0x5757B3);

        if (skyMenuOptions.mapBorderEnabled &&
            skyNativeMapBorder[0] == 0xE8 &&
            skyNativeMapBorder[1] == 0xA8 &&
            skyNativeMapBorder[2] == 0x23 &&
            skyNativeMapBorder[3] == 0x1B &&
            skyNativeMapBorder[4] == 0x00) {
            plugin::patch::Nop(0x5757B3, 5);
        }

        InstallSaFrontend();
        // Suppress stock labels only when our replacement pass is installed.
        if (saFrontendInstalled) plugin::patch::Nop(0x57E3AE, 5);

        // Legend key
        auto legendKey = []() {
            if (FrontEndMenuManager.n_nMenuSystemPanelId != -99)
                return false;

            if (HasPadInHands())
                return CPad::GetPad(0)->NewState.ButtonCross && !CPad::GetPad(0)->OldState.ButtonCross;

            return CPad::NewKeyState.standardKeys['L'] && !CPad::OldKeyState.standardKeys['L'];
        };
        plugin::patch::RedirectCall(0x578BE8, LAMBDA(bool, _cdecl, legendKey));
        plugin::patch::SetUInt(0x578BED, 0x5F75C084);
        plugin::patch::SetUShort(0x578BF1, 0x05EB);

        if (saFrontendInstalled) {
            injector::MakeNOP(0x57F737, 5);
            injector::MakeNOP(0x579698, 5);
        }
#endif

        Init();

        plugin::Events::initRwEvent += []() {
            LoadSettings();

            InitAfterRw();
        };

        plugin::Events::shutdownRwEvent += []() {
            Shutdown();
        };

                // SKYUI_CAMERA_PREVIEW_V15_GAME_EVENT
        // Request GTA's native frontend startup outside the photo callback.
        plugin::Events::gameProcessEvent += []() {
#ifdef GTASA
            auto& menu = FrontEndMenuManager;

            if (!cameraPreviewPending ||
                cameraPreviewActive ||
                cameraPreviewStartupRequested ||
                menu.m_bMenuActive ||
                menu.m_bSaveMenuActive ||
                menu.m_bGameNotLoaded ||
                menu.m_bShutDownFrontEndRequested) {
                return;
            }

            cameraPreviewStartupRequested = true;
            cameraPreviewOpenedFrontend = true;

            CameraPreviewTrace("FRONTEND_START_REQUEST");
            menu.RequestFrontEndStartUp();
#endif
        };
        onProcess.before += [](CMenuManager* _this) {
            // SKYUI_GALLERY_V211_GLOBAL_START_RESUME
#ifdef GTASA
            CPad* resumePad = CPad::GetPad(0);
            if (_this && _this->m_bMenuActive && !_this->m_bGameNotLoaded &&
                resumePad && resumePad->NewState.Start && !resumePad->OldState.Start) {
                galleryDeleteConfirmActive = false;
                galleryDeleteTargetPath.clear();
                skyNativeDeleteYesPressed = false;
                cameraPreviewSaveSuccessActive = false;
                cameraPreviewActive = false;
                cameraPreviewPending = false;
                cameraPreviewStartupRequested = false;
                cameraPreviewOpenedFrontend = false;
                cameraPreviewPendingPath.clear();
                cameraSaveConfirmPath.clear();
                galleryFullView2 = false;
                galleryFullView = false;
                saveTabPendingNavigation = -1;
                saveTabCapturedMouse = -1;
                saveTabInputBlockedFrame = false;
                menuSettings.active = false;
                ChangeState(STATE_CLOSING);
                _this->RequestFrontEndShutDown();
                ClearInput();
                return;
            }
#endif
            PollIniHotReload();
#ifdef GTASA
            // SKYUI_NATIVE_DELETE_V595: sample the actual native selected row.
            // Native GTA handles up/down and hover/click navigation itself.
            skyNativeDeleteYesPressed = false;
            ClampNativeDeleteSelection(_this);
            // SKYUI_CAMERA_NATIVE_SUCCESS_V204_MOUSE
            // External native pages bypass some of SkyUI's normal mouse update.
            // Restore cursor visibility when the physical mouse moves, before
            // the native page and SkyUI footer consume the click.
            if (IsNativeCameraSuccessPage(_this) || IsNativePhotoRemovedPage(_this)) {
                UpdateMouse(_this);
            }
            if (IsNativeDeletePage(_this)) {
                const CPad* pad = CPad::GetPad(0);
                const bool pressedConfirm = GetEnter() ||
                    (pad && !pad->NewMouseControllerState.lmb &&
                            pad->OldMouseControllerState.lmb);
                const bool cancel = GetEsc() || GetEscGamePadOnly();
                const int row = _this->m_nCurrentMenuEntry;
                if (pressedConfirm && !cancel) {
                    if (_this->m_nCurrentMenuPage == skyNativeDeleteChoicePageId) {
                        if (row == skyNativeDeleteNoRow) skyNativeDeleteScope = 0;
                        if (row == skyNativeDeleteYesRow) skyNativeDeleteScope = 1;
                    } else if (row == skyNativeDeleteYesRow) {
                        skyNativeDeleteYesPressed = true;
                    }
                }
            }
            // SKYUI_SAVE_V8_PROCESS_PROBE: checks whether Save uses this hook.
            if (_this->m_nCurrentMenuPage == MENUPAGE_CHOOSE_SAVE_SLOT) {
                static DWORD lastProcessTrace = 0;
                const DWORD now = GetTickCount();
                if (static_cast<DWORD>(now - lastProcessTrace) >= 1000) {
                    TraceSaveTabInput("process-before", -1, _this);
                    lastProcessTrace = now;
                }
            }
#endif

#ifdef GTASA
            // SKYUI_SAVE_BACK_SAME_FRAME_V7
            // The native save picker can close on Esc before v6's next-frame
            // request is handled. Switch input ownership in this frame.
            if (IsSkySavePicker(_this) &&
                (GetEsc() || GetEscGamePadOnly())) {
                saveTabPendingNavigation = TAB_SAV;
                TraceSaveTabInput("back-same-frame", TAB_SAV, _this);
            }
            // SKYUI_SAVE_TAB_INPUT_V4_TRANSITION
            // One frame after the click was consumed, leave the save picker
            // and enter the ordinary frontend menu before native input runs.
            if (saveTabPendingNavigation >= 0) {
                const int32_t requestedTab = saveTabPendingNavigation;
                saveTabPendingNavigation = -1;
                saveTabHitboxesValid.fill(false);
                saveTabCapturedMouse = -1;
                saveTabInputBlockedFrame = false;
                TraceSaveTabInput("transition-request", requestedTab, _this);

                if (IsSkySavePicker(_this) &&
                    requestedTab >= 0 && requestedTab < NUM_TABS &&
                    IsTabAvailable(_this, requestedTab)) {

                    // SKYUI_SAVE_GAME_BACK_V6
                    // GAME is a real destination from the save picker.
                    // Previously it was a no-op and Esc resumed gameplay.
                    {
                        // Switching away explicitly ends save selection.
                        // Do not carry its native input state into the
                        // normal menu or the same click can select a slot.
                        saveMenuActive = false;
                        _this->m_bSaveMenuActive = false;
                        menuActive = true;
                        _this->m_bMenuActive = true;
                        // SKYUI_SAVE_CLEAR_NATIVE_SHUTDOWN_V7
                        // A native Back path may have queued frontend shutdown.
                        _this->m_bShutDownFrontEndRequested = false;

                        menuSettings.active = false;
                        settingsNavigation.Reset();

                        currentTab = static_cast<uint8_t>(requestedTab);
                        currentInput = INPUT_STANDARD;
                        _this->m_bStandardInput = true;
                        _this->SwitchToNewScreen(tabs[requestedTab].targetPage);
                        _this->m_nCurrentMenuEntry = 0;
                        _this->m_nHoverOption = 0;
                        previousMenuPage = _this->m_nCurrentMenuPage;
                        previousMenuEntry = -1;
                        justEnteredTab = true;
                        AudioEngine.ReportFrontendAudioEvent(
                            FE_SOUND_ENTER, 0.0f, 1.0f);
                    }
                    ClearInput();
                }
            }
#endif
#ifdef GTASA
            // SKYUI_SAVE_TAB_INPUT_V5_CAPTURE_BEFORE_NATIVE_PROCESS
            // The old hook at 0x57B457 is too late for some save-slot input
            // paths, and its press-only check misses the release action.
            // Capture *both* phases before the native menu Process call.
            const bool onSavePicker = IsSkySavePicker(_this);

            saveTabInputBlockedFrame = false;
            if (!onSavePicker) {
                saveTabCapturedMouse = -1;
                saveTabDebugPageSeen = false;
            } else {
                if (!saveTabDebugPageSeen) {
                    TraceSaveTabInput("save-picker-enter", -1, _this);
                    saveTabDebugPageSeen = true;
                }

                CPad* pad = CPad::GetPad(0);
                const bool mouseDown = pad->NewMouseControllerState.lmb != 0;
                const float mx = static_cast<float>(_this->m_nMousePosX);
                const float my = static_cast<float>(_this->m_nMousePosY);
                const float newMx = static_cast<float>(_this->m_nMouseTempPosX);
                const float newMy = static_cast<float>(_this->m_nMouseTempPosY);

                int32_t hoveredTab = -1;
                for (int32_t i = 0; i < NUM_TABS; ++i) {
                    if (!saveTabHitboxesValid[i] || !IsTabAvailable(_this, i))
                        continue;
                    const CRect& r = saveTabHitboxes[i];
                    const float marginX = ScaleX(4.0f);
                    const float marginY = ScaleY(5.0f);
                    const bool hitCurrent =
                        mx >= r.left - marginX && mx <= r.right + marginX &&
                        my >= r.top - marginY && my <= r.bottom + marginY;
                    const bool hitLatest =
                        newMx >= r.left - marginX && newMx <= r.right + marginX &&
                        newMy >= r.top - marginY && newMy <= r.bottom + marginY;
                    if (hitCurrent || hitLatest) {
                        hoveredTab = i;
                        break;
                    }
                }

                // Native SA save-slot hitboxes can reach the bottom menu.
                // Never send footer clicks into native save-slot selection,
                // even if the click is between two SkyUI tab labels.
                const bool insideFooter =
                    (my >= ScaleY(403.0f) && my <= ScaleY(463.0f)) ||
                    (newMy >= ScaleY(403.0f) && newMy <= ScaleY(463.0f));

                if (saveTabCapturedMouse != -1) {
                    saveTabInputBlockedFrame = true;
                    if (!mouseDown) {
                        if (saveTabCapturedMouse >= 0 &&
                            hoveredTab == saveTabCapturedMouse) {
                            saveTabPendingNavigation = saveTabCapturedMouse;
                            TraceSaveTabInput("tab-released", saveTabCapturedMouse, _this);
                        } else {
                            TraceSaveTabInput("footer-release-cancel", saveTabCapturedMouse, _this);
                        }
                        saveTabCapturedMouse = -1;
                    }
                } else if (mouseDown && (hoveredTab >= 0 || insideFooter)) {
                    saveTabCapturedMouse = hoveredTab >= 0 ? hoveredTab : -2;
                    saveTabInputBlockedFrame = true;
                    TraceSaveTabInput("press-captured", saveTabCapturedMouse, _this);
                }

                // SKYUI_SAVE_POINTER_MASK_V6
                // Even on a *hover*, native Save Game cannot own the footer.
                // Capture is sticky through release so a drag cannot click a
                // save slot when the pointer exits the footer mid-gesture.
                const bool footerOwnsPointer = saveTabInputBlockedFrame;
                // SKYUI_SAVE_HOVER_SMOOTH_V9:
                // Hover alone must not freeze native mouse position updates.
                // Protect native input only during a captured click gesture.
                if (footerOwnsPointer) {
                    saveTabInputBlockedFrame = true;
                    saveTabNativePointerMasked = true;
                    saveTabMouseX = static_cast<float>(_this->m_nMousePosX);
                    saveTabMouseY = static_cast<float>(_this->m_nMousePosY);
                    saveTabOldMouseX = static_cast<float>(_this->m_nMouseOldPosX);
                    saveTabOldMouseY = static_cast<float>(_this->m_nMouseOldPosY);
                    saveTabTempMouseX = static_cast<float>(_this->m_nMouseTempPosX);
                    saveTabTempMouseY = static_cast<float>(_this->m_nMouseTempPosY);
                    saveTabShowMouse = _this->m_bShowMouse;
                    saveTabNewLmb = pad->NewMouseControllerState.lmb;
                    saveTabOldLmb = pad->OldMouseControllerState.lmb;

                    // Off the save-slot area during native Process/UserInput.
                    // Restore all cursor and button fields in onProcess.after,
                    // *before* SkyUI's own drawing and hover calculation.
                    _this->m_nMousePosX = 0;
                    _this->m_nMousePosY = 0;
                    _this->m_nMouseOldPosX = 0;
                    _this->m_nMouseOldPosY = 0;
                    _this->m_nMouseTempPosX = 0;
                    _this->m_nMouseTempPosY = 0;
                    _this->m_bShowMouse = false;
                    pad->NewMouseControllerState.lmb = 0;
                    pad->OldMouseControllerState.lmb = 0;
                }
            }
#endif
            if (!saveMenuActive && _this->m_bSaveMenuActive) {
#ifdef GTASA
                saveTabHitboxesValid.fill(false);
                saveTabPendingNavigation = -1;
#endif
                SwitchTab(_this, TAB_SAV);
                saveMenuActive = true;
                // SKYUI_SAVE_CANCEL_SELECTION_V7
                // Native SwitchToNewScreen(initial save) selects entry 9,
                // which v3 removed. Start on the first real save-slot.
                if (_this->m_nCurrentMenuPage == MENUPAGE_CHOOSE_SAVE_SLOT) {
                    _this->m_nCurrentMenuEntry = 0;
                    _this->m_nHoverOption = 0;
                }
            }

            if (menuActive || saveMenuActive)
                Process(_this);
        };

        onProcess.after += [](CMenuManager* _this) {
#ifdef GTASA
            ClampNativeDeleteSelection(_this);
            // SKYUI_NATIVE_DELETE_V595: GTA has already processed NO/YES/BACK.
            if (skyNativeDeleteTestPageId >= 0 &&
                _this->m_nPreviousMenuPage == skyNativeDeleteTestPageId &&
                _this->m_nCurrentMenuPage == MENUPAGE_GALLERY &&
                !galleryDeleteTargetPath.empty()) {
                const bool samePhoto = currentGalleryPhoto >= 0 &&
                    currentGalleryPhoto < numGalleryPhotos &&
                    galleryPhotos[currentGalleryPhoto].path == galleryDeleteTargetPath;
                const bool deleteApproved = skyNativeDeleteYesPressed && samePhoto;
                const int scope = skyNativeDeleteScope;
                galleryDeleteTargetPath.clear();
                skyNativeDeleteYesPressed = false;
                skyNativeDeleteScope = 0;
                if (deleteApproved) {
                    const bool deleted = scope == 1
                        ? ProcessGalleryDeleteAll(_this)
                        : ProcessGalleryDeletePic(_this);
                    // SKYUI_GALLERY_REMOVED_SUCCESS_V205_TRANSITION
                    if (deleted && TryRegisterNativePhotoRemovedPage()) {
                        _this->SwitchToNewScreen(skyNativePhotoRemovedPageId);
                        _this->m_nCurrentMenuEntry = skyNativeDeleteYesRow;
                        _this->m_nHoverOption = skyNativeDeleteYesRow;
                    }
                } else if (!samePhoto) {
                    galleryStatus = "Photograph selection changed - deletion cancelled";
                }
                _this->m_nPreviousMenuPage = MENUPAGE_GALLERY;
            }
            if (skyNativeDeleteChoicePageId >= 0 &&
                _this->m_nPreviousMenuPage == skyNativeDeleteChoicePageId &&
                _this->m_nCurrentMenuPage == MENUPAGE_GALLERY) {
                galleryDeleteTargetPath.clear();
                skyNativeDeleteYesPressed = false;
                skyNativeDeleteScope = 0;
                _this->m_nPreviousMenuPage = MENUPAGE_GALLERY;
            }
            // SKYUI_SAVE_POINTER_RESTORE_V6
            // Never leave native cursor masking active across render frames.
            if (saveTabNativePointerMasked) {
                _this->m_nMousePosX = saveTabMouseX;
                _this->m_nMousePosY = saveTabMouseY;
                _this->m_nMouseOldPosX = saveTabOldMouseX;
                _this->m_nMouseOldPosY = saveTabOldMouseY;
                _this->m_nMouseTempPosX = saveTabTempMouseX;
                _this->m_nMouseTempPosY = saveTabTempMouseY;
                _this->m_bShowMouse = saveTabShowMouse;
                CPad* pad = CPad::GetPad(0);
                pad->NewMouseControllerState.lmb = saveTabNewLmb;
                pad->OldMouseControllerState.lmb = saveTabOldLmb;
                saveTabNativePointerMasked = false;
            }
            if (pendingLanguageReinit) {
                pendingLanguageReinit = false;
                _this->InitialiseChangedLanguageSettings(false);
            }
#endif

            if (_this->m_bMenuActive || _this->m_bSaveMenuActive) {
                if (!menuActive) {
                    Clear(_this, true);
                    menuActive = true;
                }
            }
            else if (menuActive || saveMenuActive) {
                saveMenuActive = false;
                menuActive = false;
                Clear(_this, false);
            }
#ifdef GTASA
            // SKYUI_CAMERA_PREVIEW_LIFECYCLE_V18
            // SkyUI's Clear() has already initialized the frontend.
            // Select Gallery only AFTER it finishes resetting the tabs.
            if (cameraPreviewStartupRequested &&
                cameraPreviewPending &&
                menuActive &&
                _this->m_bMenuActive &&
                !_this->m_bSaveMenuActive &&
                !_this->m_bShutDownFrontEndRequested) {

                currentTab = TAB_GAL;
                currentInput = INPUT_STANDARD;
                _this->m_bStandardInput = true;

                galleryFullView = true;
                scanGalleryPhotos = true;

                _this->SwitchToNewScreen(MENUPAGE_GALLERY);
                _this->m_nCurrentMenuEntry = 0;
                _this->m_nHoverOption = 0;

                previousMenuPage = _this->m_nCurrentMenuPage;
                previousMenuEntry = -1;
                justEnteredTab = true;

                cameraPreviewStartupRequested = false;

                CameraPreviewTrace("V18_GALLERY_SELECTED");
                ClearInput();
            }
#endif
        };

#ifdef GTA3
        InstallPreservingHook(0x47B59C, {0x03, 0x44, 0x24, 0x38, 0x8B, 0x90, 0x58, 0x19, 0x61, 0x00}, [](plugin::patch::RegPack& regs) {
            int32_t i = *(int32_t*)(regs.esp + 0x408 + -0x3E8);
            (*(const plugin::char_t**)(regs.esp + 0x408 + -0x3FC)) = ProcessMenuOptionsStrings((CMenuManager*)regs.ebp, i);
        });
#elif GTAVC
        InstallPreservingHook(0x49E72E, {0x89, 0xD1, 0x8D, 0x04, 0xD1}, [](plugin::patch::RegPack& regs) {
            int32_t i = *(int32_t*)(&regs.eax);
            (*(const plugin::char_t**)(&regs.ebx)) = ProcessMenuOptionsStrings((CMenuManager*)regs.ebp, i);
        });
#elif GTASA

        // Resolve native SA menu-entry keys through the active GXT.
        // Native call at 0x579824 is CText::Get.
        static const plugin::char_t* (__fastcall *saMenuEntryTextGetPtr)(
            CText*,
            void*,
            const char*
        ) = [](CText* text, void*, const char* key) -> const plugin::char_t* {
            if (const auto* nativeDelete = NativeDeletePageText(key))
                return nativeDelete;

            if (modLoader &&
                FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MODLOADER &&
                key) {
                static const struct {
                    const char* nativeKey;
                    const char* localizedKey;
                } translations[] = {
                    {"ML_F0EL", "SK_MLEL"},
                    {"ML_F0LF", "SK_MLLF"},
                    {"ML_F0LS", "SK_MLLS"},
                    {"ML_F0RR", "SK_MLRR"},
                    {"ML_F0RA", "SK_MLRA"},
                    {"ML_F0MM", "SK_MLMM"}
                };

                for (const auto& entry : translations) {
                    if (!strcmp(key, entry.nativeKey))
                        return textLoader.Get(entry.localizedKey);
                }
            }

            // SKYUI_PRIVATE_ENTRY_ROUTING
            // SkyUI owns these labels independently of native GTA GXT.
            if (key &&
                (strncmp(key, "SK_", 3) == 0 ||
                 strcmp(key, "SKLANG") == 0 ||
                 strcmp(key, "SKCTRL") == 0)) {
                return textLoader.Get(key);
            }

            // Leave all original GTA and other-mod keys native.
            return text->Get(key);
        };

        injector::MakeCALL(0x579824, saMenuEntryTextGetPtr);

        InstallPreservingHook(0x57990D, {0x49, 0x83, 0xE1, 0x0A, 0x83, 0xC1, 0x14}, [](plugin::patch::RegPack& regs) {
            auto* menu = reinterpret_cast<CMenuManager*>(regs.ebp);


            const int32_t i =
                *reinterpret_cast<int32_t*>(regs.esp + 0x130 - 0x10C);

            if (modLoader &&
                menu->m_nCurrentMenuPage == MENUPAGE_MODLOADER) {

                if (i < 0 || i >= NUM_ENTRIES)
                    return;

                auto* screens =
                    *reinterpret_cast<CMenuScreen**>(0x576B38);

                if (!screens)
                    return;

                const char* key =
                    screens[MENUPAGE_MODLOADER].m_aEntries[i].m_EntryName;

                static const struct {
                    const char* nativeKey;
                    const char* translatedKey;
                } translations[] = {
                    {"ML_F0EL", "SK_MLEL"},
                    {"ML_F0LF", "SK_MLLF"},
                    {"ML_F0LS", "SK_MLLS"},
                    {"ML_F0RR", "SK_MLRR"},
                    {"ML_F0RA", "SK_MLRA"},
                    {"ML_F0MM", "SK_MLMM"}
                };

                for (const auto& entry : translations) {
                    if (!strcmp(key, entry.nativeKey)) {
                        const auto* translated = textLoader.Get(entry.translatedKey);

                        regs.esi = reinterpret_cast<uintptr_t>(translated);
                        return;
                    }
                }

                return;
            }

            // Preserve existing behavior for other external pages.
            if (!KnownMenu(menu))
                return;
            if (const auto* str = ProcessMenuOptionsStrings(menu, i))
                regs.esi = reinterpret_cast<uintptr_t>(str);
        });
        InstallPreservingHook(0x57A202, {0x85, 0xF6}, [](plugin::patch::RegPack& regs) {
            auto* menu = reinterpret_cast<CMenuManager*>(regs.ebp);
            const int32_t page = menu->m_nCurrentMenuPage;

            // ModLoader owns its state values. Direct F1 entry can leave the
            // initial value null, so supply config data only when needed.
            if (page == MENUPAGE_MODLOADER) {
                if (regs.esi == 0) {
                    const int32_t modLoaderEntry =
                        *reinterpret_cast<int32_t*>(
                            regs.esp + 0x24
                        );

                    if (const char* fallback =
                            GetModLoaderConfigFallbackValue(
                                menu,
                                modLoaderEntry
                            )) {

                        regs.esi =
                            reinterpret_cast<uintptr_t>(
                                fallback
                            );
                    }
                }

                return;
            }

            if (SettingsActive())
                return;

            if (page != MENUPAGE_DISPLAY_SETTINGS &&
                page != MENUPAGE_CONTROLLER_PS2 &&
                page != MENUPAGE_DISPLAY_ADVANCED)
                return;

            const int32_t i = *reinterpret_cast<int32_t*>(regs.esp + 0x24);
            if (i < 0 || i >= NUM_ENTRIES)
                return;

            const int32_t action = aScreens[page].m_aEntries[i].m_nAction;

            const bool languageValue =
                page == MENUPAGE_DISPLAY_SETTINGS &&
                action == MENUACTION_CHANGELANG;

            const bool controllerValue =
                page == MENUPAGE_CONTROLLER_PS2 &&
                (action == MENUACTION_CONTROLLER_CONFIG ||
                 action == MENUACTION_CONTROLLER_DISPLAY ||
                 action == MENUACTION_CONTROLLER_VIBRATION);

            const bool graphicsAspectValue =
                page == MENUPAGE_DISPLAY_ADVANCED &&
                action == MENUACTION_SKYUI_ASPECT;

            if (languageValue || controllerValue || graphicsAspectValue)
                regs.esi = reinterpret_cast<uintptr_t>(
                    ProcessMenuOptionsStrings(menu, i)
                );
        });
#endif


#if defined(GTA3) || defined(GTAVC)
        onDrawStandardMenu.before += [](CMenuManager* _this) {
            DrawBack(_this);

#ifdef GTA3
            int32_t y = 40;
            switch (_this->m_nCurrentMenuPage) {
                case MENUPAGE_CONTROLLER_PS2:
                    y = 200;
                    break;
            }
            plugin::patch::SetInt(0x47B41F + 4, y);
#endif
        };
#endif

#ifdef GTASA
        //
        // remove_border=1:
        //   Do not constrain the native map to SkyUI's square viewport.
        //   This removes the side frame produced by the viewport proof.
        //
        // remove_border=0:
        //   Preserve the square map viewport and fill the surrounding
        //   area with the configured [MAP] RGBA colour.
        //
        // This deliberately does not patch CMenuManager::PrintMap,
        // because another loaded module may already own its entry hook.

        static D3DVIEWPORT9 skyMapPreviousViewport = {};
        static bool skyMapViewportActive = false;

        onDrawStandardMenu.before += [](CMenuManager* _this) {
            skyMapViewportActive = false;

            if (_this->m_nCurrentMenuPage != MENUPAGE_MAP) {
                return;
            }


#if 0 // SKYUI_TEMP_DISABLE_MAP_AREA_NAME_OFFSET
                        // SKYUI_MAP_AREA_NAME_OFFSET
            // GTA SA 1.0 US: map area-name position reference.
            // Preserve the current source constant and move Y upward.
            static float skyMapAreaNameY = 0.0f;
            static float skyMapBaseAreaNameY = 0.0f;
            static bool skyMapAreaNameReady = false;

            const uintptr_t areaNameRef =
                *reinterpret_cast<const uint32_t*>(0x575F4A);

            const uintptr_t ourAreaNameRef =
                reinterpret_cast<uintptr_t>(&skyMapAreaNameY);

            if (areaNameRef == 0x865350 ||
                areaNameRef == 0x858FCC) {

                skyMapBaseAreaNameY =
                    *reinterpret_cast<const float*>(0x858FCC);

                skyMapAreaNameReady = true;
            }

            if (skyMapAreaNameReady &&
                (areaNameRef == 0x865350 ||
                 areaNameRef == 0x858FCC ||
                 areaNameRef == ourAreaNameRef)) {

                const float offsetY =
                    10.0f * (
                        static_cast<float>(DEFAULT_SCREEN_HEIGHT) /
                        static_cast<float>(SCREEN_HEIGHT)
                    );

                skyMapAreaNameY = skyMapBaseAreaNameY - offsetY;

                if (areaNameRef != ourAreaNameRef) {
                    plugin::patch::SetInt(
                        0x575F4A,
                        static_cast<int32_t>(ourAreaNameRef)
                    );
                }
            }
#endif // SKYUI_TEMP_DISABLE_MAP_AREA_NAME_OFFSET
            // SKYUI_CUSTOM_OVERVIEW_BORDER_V2
            // Keep the native viewport unchanged.
            // Do not clear the entire screen.
            // Draw the frame after GTA's frontend rendering.
        };
#endif

        onDrawStandardMenu.after += [](CMenuManager* _this) {
#ifdef GTASA
            // SKYUI_NATIVE_DELETE_V596: reuse SkyUI's actual Gothic header
            // renderer, including configured color, size and position.
            if (IsNativeDeletePage(_this) || IsNativeCameraSuccessPage(_this) || IsNativePhotoRemovedPage(_this)) {
                DrawHeader(_this);
            }
            if (skyMapViewportActive) {
                auto dev = (IDirect3DDevice9*)GetD3DDevice();

                if (dev)
                    dev->SetViewport(&skyMapPreviousViewport);

                skyMapViewportActive = false;
            }
#endif

#ifndef GTASA
            SkyRenderStateGuard renderState;
            DrawFront(_this);
#endif
        };

#ifdef GTA3
        auto processButtonPresses = [](CMenuManager* _this, uint32_t) SKY_FASTCALL_LAMBDA {
            if (!KnownMenu(_this)) { _this->ProcessButtonPresses(); return; }
            if (!SettingsActive() && currentInput == INPUT_STANDARD) {
                if (GetEsc() || GetEscGamePadOnly() || GetCheckHoverForStandardInput(_this)) {
                    _this->ProcessButtonPresses();
                }
            }

            // Items selection
            plugin::patch::SetUChar(0x47AE0C + 4, currentInput == INPUT_STANDARD ? 1 : 0);
            plugin::patch::SetUChar(0x47B50A + 4, currentInput == INPUT_STANDARD ? 0 : 1);
        };
#else
        auto userInput = [](CMenuManager* _this, uint32_t) SKY_FASTCALL_LAMBDA {
#ifdef GTASA
            // SKYUI_GALLERY_V211: prevent a native YES/NO/OK after global START.
            if (_this->m_bShutDownFrontEndRequested) return;
            // SKYUI_GALLERY_REMOVED_SUCCESS_V205_INPUT: same hitbox/mouse as camera OK,
            // but stay in the frontend and go back to Gallery, never gameplay.
            if (IsNativePhotoRemovedPage(_this)) {
                CPad* p = CPad::GetPad(0);
                const bool click = p && !p->NewMouseControllerState.lmb &&
                    p->OldMouseControllerState.lmb && _this->m_bShowMouse;
                const float mx = static_cast<float>(_this->m_nMousePosX);
                const float my = static_cast<float>(_this->m_nMousePosY);
                const bool overOk = click &&
                    mx >= SCREEN_WIDTH * 0.5f - ScaleX(100.0f) &&
                    mx <= SCREEN_WIDTH * 0.5f + ScaleX(100.0f) &&
                    my >= ScaleY(225.0f) && my <= ScaleY(290.0f);
                if (GetEnter() || GetEsc() || GetEscGamePadOnly() || overOk) {
                    _this->SwitchToNewScreen(MENUPAGE_GALLERY);
                    currentInput = INPUT_STANDARD;
                    scanGalleryPhotos = true;
                    ClearInput();
                }
                return;
            }
            // SKYUI_CAMERA_NATIVE_SUCCESS_V203: preserve real mouse/footer input.
            if (IsNativeCameraSuccessPage(_this)) {
                CPad* p = CPad::GetPad(0);
                // Native menu processing updates the cursor. The SkyUI footer
                // consumes its own clicks in DrawOneTab; never close here.
                const bool click = p && !p->NewMouseControllerState.lmb &&
                    p->OldMouseControllerState.lmb && _this->m_bShowMouse;
                const float mx = static_cast<float>(_this->m_nMousePosX);
                const float my = static_cast<float>(_this->m_nMousePosY);
                const bool overOk = click &&
                    mx >= SCREEN_WIDTH * 0.5f - ScaleX(100.0f) &&
                    mx <= SCREEN_WIDTH * 0.5f + ScaleX(100.0f) &&
                    my >= ScaleY(225.0f) && my <= ScaleY(290.0f);
                if (GetEnter() || GetEsc() || GetEscGamePadOnly() || overOk) {
                    CameraPreviewTrace("V203_NATIVE_OK_OR_BACK");
                    cameraPreviewSaveSuccessActive = false;
                    cameraPreviewActive = false;
                    cameraPreviewPending = false;
                    cameraPreviewStartupRequested = false;
                    cameraPreviewOpenedFrontend = false;
                    cameraPreviewPendingPath.clear();
                    cameraSaveConfirmPath.clear();
                    ChangeState(STATE_CLOSING);
                    _this->RequestFrontEndShutDown();
                    ClearInput();
                }
                return; // only the selected OK or BACK can close the page
            }
            // SKYUI_NATIVE_DELETE_V597: dedicated two-row native navigation.
            // GTA's default external-page selection can get stuck on the
            // informational question. Keep actual native confirm/back.
            if (IsNativeDeletePage(_this)) {
                if (GetUp() || GetDown()) {
                    const int previous = _this->m_nCurrentMenuEntry;
                    const int next = previous == skyNativeDeleteYesRow
                        ? skyNativeDeleteNoRow : skyNativeDeleteYesRow;
                    _this->m_nCurrentMenuEntry = next;
                    _this->m_nHoverOption = next;
                    AudioEngine.ReportFrontendAudioEvent(FE_SOUND_SWITCH, 0.0f, 1.0f);
                    return;
                }
                // Mouse clicks on footer tabs belong to SkyUI DrawOneTab,
                // not to native NO/YES. Prevent accidental confirmation.
                if (_this->m_bShowMouse && GetLMB() &&
                    _this->m_nMousePosY >= ScaleY(398.0f))
                    return;
                _this->UserInput();
                return;
            }
            // The Gallery confirmation uses native fonts but owns its input.
            // Even on the frame it closes, do not forward Esc/Enter to GTA.
            if (_this->m_nCurrentMenuPage == MENUPAGE_GALLERY &&
                currentInput == INPUT_STANDARD && galleryConsumeNativeInputFrame)
                return;
            // SKYUI_SAVE_V8_USERINPUT_PROBE: non-click sampled input trace.
            if (_this->m_nCurrentMenuPage == MENUPAGE_CHOOSE_SAVE_SLOT) {
                static DWORD lastUserInputTrace = 0;
                const DWORD now = GetTickCount();
                if (static_cast<DWORD>(now - lastUserInputTrace) >= 1000) {
                    TraceSaveTabInput("userinput-enter", -1, _this);
                    lastUserInputTrace = now;
                }
            }
            // SKYUI_SAVE_USERINPUT_TRACE_V7
            if (IsSkySavePicker(_this)) {
                CPad* p = CPad::GetPad(0);
                if (GetEsc() || GetEscGamePadOnly() ||
                    p->NewMouseControllerState.lmb != p->OldMouseControllerState.lmb)
                    TraceSaveTabInput("userinput", saveTabInputBlockedFrame ? 1 : 0, _this);
            }
            // SKYUI_SAVE_TAB_INPUT_V5_NATIVE_USERINPUT_GUARD
            // onProcess.before already captured and suppressed press/release.
            // Do not forward the same input to the native save-slot handler.
            if (saveTabInputBlockedFrame && IsSkySavePicker(_this))
                return;

            // ModLoader root owns a native BACK control in the same lower-screen
            // region as the SkyUI tabs. Consume our tab click here BEFORE
            // ModLoader's native UserInput can interpret it as BACK.
            if (_this->m_nCurrentMenuPage == MENUPAGE_MODLOADER &&
                modLoaderTabHitboxesValid &&
                _this->m_bShowMouse) {

                CPad* pad = CPad::GetPad(0);

                const bool leftClick =
                    pad->NewMouseControllerState.lmb &&
                    !pad->OldMouseControllerState.lmb;

                if (leftClick) {
                    const float mx = static_cast<float>(_this->m_nMousePosX);
                    const float my = static_cast<float>(_this->m_nMousePosY);

                    const int32_t tabIds[5] = {
                        TAB_SAV,
                        TAB_CON,
                        TAB_AUD,
                        TAB_DIS,
                        TAB_GRA
                    };

                    for (int32_t i = 0; i < 5; ++i) {
                        const CRect& rect = modLoaderTabHitboxes[i];

                        if (mx > rect.left && mx < rect.right &&
                            my > rect.top  && my < rect.bottom) {

                            modLoaderPendingTab = tabIds[i];
                            modLoaderReturnPending = false;

                            // Consume this physical click so native ModLoader
                            // BACK cannot receive the same mouse event.
                            ClearInput();
                            break;
                        }
                    }
                }
            }

            // A ModLoader bottom-tab click was consumed above.
            // Perform the actual page transition here in the input/update pass.
            if (modLoaderPendingTab != -1 &&
                _this->m_nCurrentMenuPage == MENUPAGE_MODLOADER) {

                const int32_t tab = modLoaderPendingTab;
                modLoaderPendingTab = -1;
                modLoaderReturnPending = false;

                int32_t targetPage = MENUPAGE_NEW_GAME;

                switch (tab) {
                    case TAB_SAV:
                        targetPage = MENUPAGE_NEW_GAME;
                        break;

                    case TAB_CON:
                        targetPage = tabs.at(TAB_CON).targetPage;
                        break;

                    case TAB_AUD:
                        targetPage = MENUPAGE_SOUND_SETTINGS;
                        break;

                    case TAB_DIS:
                        targetPage = MENUPAGE_DISPLAY_SETTINGS;
                        break;

                    case TAB_GRA:
                        targetPage = MENUPAGE_DISPLAY_ADVANCED;
                        break;

                    default:
                        return;
                }

                menuSettings.active = false;
                menuSettings.active = false;
                settingsNavigation.Reset();

                currentTab = static_cast<uint8_t>(tab);
                currentInput = INPUT_STANDARD;
                _this->m_bStandardInput = true;

                _this->SwitchToNewScreen(targetPage);
                _this->m_nCurrentMenuEntry = 0;
                _this->m_nHoverOption = 0;

                previousMenuPage = targetPage;
                previousMenuEntry = -1;
                justEnteredTab = true;

                ClearInput();

                AudioEngine.ReportFrontendAudioEvent(
                    FE_SOUND_ENTER,
                    0.0f,
                    1.0f
                );

                return;
            }
            // Page 44 is ModLoader's root. When opened through SkyUI F1,
            // Back returns directly to GAME without the native return chain.
            if (modLoaderReturnPending &&
                _this->m_nCurrentMenuPage == MENUPAGE_MODLOADER &&
                (GetEsc() || GetEscGamePadOnly())) {
                modLoaderReturnPending = false;

                currentTab = TAB_SAV;
                currentInput = INPUT_STANDARD;
                _this->m_bStandardInput = true;

                _this->SwitchToNewScreen(MENUPAGE_NEW_GAME);
                _this->m_nCurrentMenuEntry = 0;

                menuSettings.active = false;
                settingsNavigation.Reset();
                ClearInput();
                return;
            }
#endif

#ifdef GTASA
            // SKYUI_CONTROLLER_SETTINGS_BACK_INPUT_FIX
            // Layout 1: Y/Triangle is Back, not B/Circle.
            // Leave keyboard Esc and Layout 2 on their existing paths.
            if (_this->m_nCurrentMenuPage == MENUPAGE_CONTROLLER_PS2 &&
                !SettingsActive() &&
                currentInput == INPUT_STANDARD &&
                prefsConfigSetup != PAD_IV_CONTROLS_MODE) {

                CPad* pad = CPad::GetPad(0);

                if (!pad->NewState.ButtonTriangle &&
                     pad->OldState.ButtonTriangle) {
                    EscTab(_this);
                    ClearInput();
                    return;
                }

                // Prevent GTA's native handler from treating B as Back.
                if (pad->NewState.ButtonCircle ||
                    pad->OldState.ButtonCircle) {
                    return;
                }
            }
#endif
if (!KnownMenu(_this)) { _this->UserInput(); return; }
            if (!SettingsActive() && currentInput == INPUT_STANDARD) {
                if (GetEsc() || GetEscGamePadOnly() || GetCheckHoverForStandardInput(_this)) {
                    _this->UserInput();
                }
            }
        };
#endif

#if defined(GTA3)
#if defined(LC01)
        // fontstyles
        plugin::patch::SetUChar(0x47B404 + 1, 0);
        plugin::patch::SetUChar(0x47B39B + 1, 0);
        plugin::patch::SetUChar(0x47B2B7 + 1, 0);
        plugin::patch::SetUChar(0x47B32F + 1, 0);
        plugin::patch::SetUChar(0x47B167 + 1, 0);
        plugin::patch::SetUChar(0x47B1D3 + 1, 0);
        plugin::patch::SetUChar(0x48270A + 1, 0);

        // font scale
        plugin::patch::SetFloat(0x47B415 + 6, CONSOLE_MENU_SCALE_X); // x
        plugin::patch::SetFloat(0x47B406 + 6, CONSOLE_MENU_SCALE_Y); // y

        plugin::patch::SetFloat(0x47B3AC + 6, CONSOLE_MENU_SCALE_X); // x
        plugin::patch::SetFloat(0x47B39D + 6, CONSOLE_MENU_SCALE_Y); // y

        plugin::patch::SetFloat(0x47B2C8 + 6, CONSOLE_MENU_SCALE_X); // x
        plugin::patch::SetFloat(0x47B2B9 + 6, CONSOLE_MENU_SCALE_Y); // y

        plugin::patch::SetFloat(0x47B250 + 6, CONSOLE_MENU_SCALE_X); // x
        plugin::patch::SetFloat(0x47B241 + 6, CONSOLE_MENU_SCALE_Y); // y

        plugin::patch::SetFloat(0x47B340 + 6, CONSOLE_MENU_SCALE_X); // x
        plugin::patch::SetFloat(0x47B331 + 6, CONSOLE_MENU_SCALE_Y); // y

        plugin::patch::SetFloat(0x47B178 + 6, CONSOLE_MENU_SCALE_X); // x
        plugin::patch::SetFloat(0x47B169 + 6, CONSOLE_MENU_SCALE_Y); // y

        plugin::patch::SetFloat(0x47B1E4 + 6, CONSOLE_MENU_SCALE_X); // x
        plugin::patch::SetFloat(0x47B1D5 + 6, CONSOLE_MENU_SCALE_Y); // y

        // item col selected
        static uint8_t colSelected[] = { HUD_COLOUR_WHITE, 255 };
        plugin::patch::SetUChar(0x47C782 + 1, colSelected[0]);
        plugin::patch::SetUChar(0x47C77D + 1, colSelected[1]);
        plugin::patch::SetUChar(0x47C77B + 1, colSelected[2]);

        // item col
        static uint8_t col[] = { HUD_COLOUR_LCS_MENU, 255 };
        plugin::patch::SetUChar(0x47C7B0 + 1, col[0]);
        plugin::patch::SetUChar(0x47C7AB + 1, col[1]);
        plugin::patch::SetUChar(0x47C7A9 + 1, col[2]);

        static uint8_t colDisabled[] = { HUD_COLOUR_LCS_GREY, 255 };
        plugin::patch::SetUChar(0x47C6E2 + 1, colDisabled[0]);
        plugin::patch::SetUChar(0x47C6E0 + 1, colDisabled[1]);
        plugin::patch::SetUChar(0x47C6DE + 1, colDisabled[2]);

        // action
        plugin::patch::SetUChar(0x47B013 + 1, col[0]);
        plugin::patch::SetUChar(0x47B00E + 1, col[1]);
        plugin::patch::SetUChar(0x47B00C + 1, col[2]);
#endif
        // redefine controls page
        // no control header
        plugin::patch::Nop(0x4813DB, 5);

        // global y
        plugin::patch::SetFloat(0x5F36D4, 50.0f);

        // rect h
        plugin::patch::SetFloat(0x5F3968, 118.0f);

        plugin::patch::SetInt(0x481990 + 1, 0x31 + 0x8);
        plugin::patch::SetInt(0x481997 + 1, 0x36 + 0x8);

        static uint8_t boundcol[] = { HUD_COLOUR_WHITE, 255 };
        plugin::patch::SetUChar(0x489D02 + 1, boundcol[0]);
        plugin::patch::SetUChar(0x489D00 + 1, boundcol[1]);
        plugin::patch::SetUChar(0x489CFE + 1, boundcol[2]);

        plugin::patch::SetUChar(0x489F32 + 1, boundcol[0]);
        plugin::patch::SetUChar(0x489F30 + 1, boundcol[1]);
        plugin::patch::SetUChar(0x489F2E + 1, boundcol[2]);

        // rect
        //static uint8_t rectcol[] = { HUD_COLOUR_BLUELIGHT, 150 };
        //plugin::patch::SetUChar(0x481751 + 1, rectcol[0]);
        //plugin::patch::SetUChar(0x48174C + 1, rectcol[1]);
        //plugin::patch::SetUChar(0x48174A + 1, rectcol[2]);
        //plugin::patch::SetUChar(0x48173B + 1, rectcol[3]);

        auto rect = [](CRect const&, CRGBA const& col) {
            CSprite2d::DrawRect(CRect(ScaleX(14.0f), ScaleY(34.0f), SCREEN_WIDTH - ScaleX(14.0f), SCREEN_HEIGHT - ScaleY(38.0f)), col);
        };
        plugin::patch::RedirectCall(0x4817D0, LAMBDA(void, __cdecl, rect, CRect const&, CRGBA const&));

        plugin::patch::Nop(0x489FEB, 5);
        plugin::patch::Nop(0x48A051, 5);
        //

        // Setup skin
        plugin::patch::Nop(0x4876F7, 5);
        plugin::patch::Nop(0x487D85, 5);

        // global y
        plugin::patch::SetInt(0x47FB6C + 1, 0x2E + 0x14);
        plugin::patch::SetInt(0x47FB79 + 4, 0x39 + 0x14);
        plugin::patch::SetInt(0x47FB81 + 1, 0x2F + 0x14);

        // global w/h
        static float val = 0.5f;
        plugin::patch::SetPointer({ 0x48185E + 0x2, 0x48184D + 0x2 }, &val);

        plugin::patch::Nop(0x4809B9, 7);
        plugin::patch::Nop(0x4809D3, 10);
        plugin::patch::Nop(0x481010, 5);
        plugin::patch::Nop(0x47F3E8, 5);

        plugin::patch::Nop(0x47AAFC, 7);
        plugin::patch::RedirectJump(0x47AAF5, (void*)0x47AB10);

        plugin::patch::SetChar(0x4871FD + 6, -1);
        plugin::patch::Nop(0x4871D9, 7);
        plugin::patch::Nop(0x487277, 5);

        // no print controller
        plugin::patch::Nop(0x47F292, 7);
#endif

#ifdef GTA3
        plugin::patch::RedirectCall(0x4852FC, LAMBDA(void, __fastcall, processButtonPresses, CMenuManager*, uint32_t));
#elif GTAVC
        plugin::patch::RedirectCall(0x49A03C, LAMBDA(void, __fastcall, userInput, CMenuManager*, uint32_t));

        onDrawRedefinePage.before += [](CMenuManager* _this) {
            CSprite2d::DrawRect(CRect(-5.0f, -5.0f, SCREEN_WIDTH + 5.0f, SCREEN_HEIGHT + 5.0f), CRGBA(0, 0, 0, 255));
        };
#elif GTASA
        plugin::patch::RedirectCall(0x57B457, LAMBDA(void, __fastcall, userInput, CMenuManager*, uint32_t));
        plugin::patch::SetUChar(0x57C2E4, 0xEB);

                // SKYUI_V27_SYNCHRONIZED_ROW_ORIGIN
        // GTA SA 1.0 US: shift native controls-table origins
        // from 69 to 65 without changing row spacing.
        {
            const uintptr_t sites[] = {
                0x57F933, // Mouse top
                0x57F966, // Mouse bottom
                0x57FA86, // Action label Y
                0x57FAA2  // Action label Y
            };

            bool validOrigins = true;

            for (const auto address : sites) {
                const auto* instruction =
                    reinterpret_cast<const uint8_t*>(address);

                if (instruction[0] != 0x83 ||
                    instruction[2] != 0x45) {
                    validOrigins = false;
                    break;
                }
            }

            const auto* tableOrigin =
                reinterpret_cast<const uint8_t*>(0x57FAF5);

            if (tableOrigin[0] != 0x6A ||
                tableOrigin[1] != 0x45) {
                validOrigins = false;
            }

            if (validOrigins) {
                for (const auto address : sites) {
                    plugin::patch::SetUChar(address + 2, 0x41);
                }

                plugin::patch::SetUChar(0x57FAF6, 0x41);
            }
        }
        // SKYUI_V28_BINDING_COLUMN_SPACING
        // GTA SA 1.0 US - horizontal binding-table adjustment.
        // Preserve action labels, vertical geometry and highlight.
        {
            const uint8_t expectedBindingX[] = {
                0x68, 0x00, 0x00, 0x87, 0x43
            };

            if (memcmp(
                    reinterpret_cast<const void*>(0x57E7A0),
                    expectedBindingX,
                    sizeof(expectedBindingX)) == 0) {

                // Original: 270.0f
                // V28:      290.0f
                plugin::patch::SetFloat(0x57E7A1, 490.0f);
            }
        }
// SKYUI_HIDE_NATIVE_BACK_FOOT_VEHICLE_V2
        // GTA SA 1.0 US: DrawControllerSetupScreen native footer.
        // At 0x57FD27 it looks up GXT key FEDS_TB (Back).
        // At 0x57FD5F it prints this label via CFont::PrintString.
        // Suppress only that print call. Keep the surrounding hit-testing,
        // stack cleanup, control bindings, and native Back input unchanged.
        // The four-line immediate byte check avoids touching another game build.
        {
            const unsigned char expectedBackPrint[] = { 0xE8, 0x9C, 0xA9, 0x19, 0x00 };
            if (memcmp(reinterpret_cast<const void*>(0x57FD5F), expectedBackPrint,
                       sizeof(expectedBackPrint)) == 0) {
                plugin::patch::Nop(0x57FD5F, sizeof(expectedBackPrint));
            }
        }
// SKYUI_SA_CONTROLS_ORANGE_V2
        // Style Foot Controls and Vehicle Controls.
        // Native GTA SA 1.0 US drawing instructions.
        {
            const uint8_t expectedPanel[] = {
                0xE8, 0xE4, 0x82, 0x1A, 0x00
            };

            const uint8_t expectedBlue[] = {
                0x68, 0xF1, 0x00, 0x00, 0x00
            };

            const uint8_t expectedGreen[] = {
                0x68, 0xCB, 0x00, 0x00, 0x00
            };

            const uint8_t expectedRed[] = {
                0x68, 0xAC, 0x00, 0x00, 0x00
            };

            const bool valid =
                memcmp((const void*)0x57F877,
                       expectedPanel, sizeof(expectedPanel)) == 0 &&
                memcmp((const void*)0x57EAAD,
                       expectedBlue, sizeof(expectedBlue)) == 0 &&
                memcmp((const void*)0x57EAB2,
                       expectedGreen, sizeof(expectedGreen)) == 0 &&
                memcmp((const void*)0x57EABB,
                       expectedRed, sizeof(expectedRed)) == 0;

            if (valid) {
                // Remove native blue controls-table fill.
                // Preserve argument pushes and stack cleanup.
                plugin::patch::Nop(0x57F877, 5);

                // Selected row: RGB(215, 146, 24).
                // Preserve alpha 255 and native rectangle geometry.
                plugin::patch::SetInt(0x57EAAE, 24);
                plugin::patch::SetInt(0x57EAB3, 146);
                plugin::patch::SetInt(0x57EABC, 215);

                // SKYUI_SA_CONTROLS_FULL_ROW_V5
                //
                // Native selected-row rectangle is drawn at 0x57EAD7.
                // Keep the native row geometry/Y calculation, but
                // expand the left edge into the action-name column.
                //
                // 0x57EA88:
                //     push 260.0f
                //
                // Replace only its immediate operand.
                if (*reinterpret_cast<const uint8_t*>(0x57EA88) == 0x68) {
                    plugin::patch::SetFloat(0x57EA89, 20.0f);
                }

                // Intercept the native selected-row rectangle.
                                // SKYUI_SA_CONTROLS_OUTLINE_V12
// SKYUI_SA_CONTROLS_FONT_CONSOLIDATED_V13
// SKYUI_SA_CONTROLS_LABEL_REDRAW_V6

                struct ControlsActionLabelV6 {
                    float x;
                    float y;
                    const char* text;
                };

                static ControlsActionLabelV6 controlsLabelsV6[64] = {};
                static unsigned int controlsLabelCountV6 = 0;

                const uint8_t expectedActionPrintV6[] = {
                    0xE8, 0x2A, 0xAC, 0x19, 0x00
                };

                auto captureControlsActionLabelV6 = [](
                    float x, float y, const char* text
                ) {
                    // SKYUI_HIDE_NATIVE_CONTROLS_BACK_V1
                    // Suppress the visual BACK action label, not its native
                    // selection/input handler. Other action labels are untouched.
                    if (FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_KEYBOARD_CONTROLS && text) {
                        std::string actionName(text);
                        const size_t first = actionName.find_first_not_of(" \t\r\n");
                        if (first != std::string::npos) {
                            const size_t last = actionName.find_last_not_of(" \t\r\n");
                            actionName = actionName.substr(first, last - first + 1);
                            for (char& ch : actionName) {
                                if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - ('a' - 'A'));
                            }
                            if (actionName == "BACK") return;
                        }
                    }
                    if (text && controlsLabelCountV6 < 64) {
                        auto& label = controlsLabelsV6[controlsLabelCountV6++];
                        label.x = x;
                        label.y = y;
                        label.text = text;
                    }

                    // V10: outline normal action-name text as well.
                    CFont::SetEdge(2);
                    CFont::SetDropColor(CRGBA(0, 0, 0, 255));
                    CFont::PrintString(x, y, text);
                    // SKYUI_SA_CONTROLS_OUTLINE_V11: retain edge for this controls drawing pass.
                };

                auto drawControlsSelectedRow = [](
                    CRect const& rect,
                    CRGBA const& col
                ) {
                    // SKYUI_V27_UNIFORM_ROW_PADDING
                    // Apply symmetrical vertical inset to the highlight.
                    // Native row spacing, labels, icons and hit-testing
                    // remain unchanged.
                    CRect paddedRect = rect;

                    // SKYUI_V27_EXPANDED_HIGHLIGHT
                    // Expand equally above and below the native row.
                    const float verticalPadding = ScaleY(3.0f);

                    paddedRect.top -= verticalPadding;
                    paddedRect.bottom += verticalPadding;

                    if (paddedRect.bottom <= paddedRect.top) {
                        paddedRect = rect;
                    }

                    CSprite2d::DrawRect(
                        paddedRect,
                        CRGBA(215, 146, 24, 255)
                    );

                    const float centerY =
                        (rect.top + rect.bottom) * 0.5f;

                    int selectedIndex = -1;
                    float bestDistance = 100000.0f;

                    for (unsigned int i = 0; i < controlsLabelCountV6; ++i) {
                        float distance = controlsLabelsV6[i].y - centerY;
                        if (distance < 0.0f)
                            distance = -distance;

                        if (distance < bestDistance) {
                            bestDistance = distance;
                            selectedIndex = static_cast<int>(i);
                        }
                    }

                    if (selectedIndex >= 0 && bestDistance <= 18.0f) {
                        const auto& label = controlsLabelsV6[selectedIndex];

                        // SKYUI_SA_CONTROLS_FONT_V7
                        // Native GTA SA action-name font style:
                        // 0x57FA40: push 2
                        // 0x57FA42: call 0x719490
                        // SKYUI_SA_CONTROLS_SCALE_V8
                        // Match native action-label scaling at
                        // GTA SA 0x57FA1B-0x57FA3B.
                        CFont::SetScale(
                            ScaleX(0.4f),
                            ScaleY(0.6f)
                        );
                        CFont::SetFontStyle(2);

                        // SKYUI_SA_CONTROLS_OUTLINE_V9
                        // Black edge around selected action label.
                        CFont::SetEdge(2);
                        CFont::SetDropColor(CRGBA(0, 0, 0, 255));
                        CFont::SetDropShadowPosition(0);

                        CFont::PrintString(
                            label.x,
                            label.y,
                            label.text
                        );
                    }

                    controlsLabelCountV6 = 0;
                };

                if (memcmp(
                        (const void*)0x57FAD1,
                        expectedActionPrintV6,
                        sizeof(expectedActionPrintV6)) == 0) {

                    plugin::patch::RedirectCall(
                        0x57FAD1,
                        LAMBDA(void, __cdecl,
                               captureControlsActionLabelV6,
                               float, float, const char*)
                    );
                }

                                plugin::patch::RedirectCall(
                    0x57EAD7,
                    LAMBDA(
                        void,
                        __cdecl,
                        drawControlsSelectedRow,
                        CRect const&,
                        CRGBA const&
                    )
                );
            }
        }

        auto drawTripSkipSprite = [](CSprite2d* sprite, uint32_t, CRect const& rect, CRGBA const& col) SKY_FASTCALL_LAMBDA {
            SkyRenderStateGuard renderState;
            if (!hudSprites.GetTex("SkipHigh") || !hudSprites.GetTex("SkipIcon")) {
                sprite->Draw(rect, col);
                return;
            }
            const float x = rect.left;
            const float y = rect.top;

            const float w = (rect.right - rect.left) / 2;
            const float h = (rect.bottom - rect.top) / 2;


            hudSprites.Draw("SkipHigh", CRect(x, y, x + w, y + h), col); // Left top
            hudSprites.Draw("SkipHigh", CRect(x + w + w, y, x + w, y + h), col); // Right top

            hudSprites.Draw("SkipHigh", CRect(x, y + h + h, x + w, y + h), col); // Left bottom
            hudSprites.Draw("SkipHigh", CRect(x + w + w, y + h + h, x + w, y + h), col); // Right bottom

            if (FLASH_ITEM(1000, 500))
                hudSprites.Draw("SkipIcon", x + (w * 1.15f), y + (h * 0.775f), w * 0.425f, h * 0.425f, col);
        };
        // Preserve other HUD mods that already own the trip-skip call.
        if (skyMenuOptions.ps2TripSkip && *reinterpret_cast<const uint8_t*>(0x58A1F3) == 0xE8 &&
            0x58A1F8 + *reinterpret_cast<const int32_t*>(0x58A1F4) == 0x728350)
            plugin::patch::RedirectCall(0x58A1F3, LAMBDA(void, __fastcall, drawTripSkipSprite, CSprite2d * sprite, uint32_t, CRect const& rect, CRGBA const& col));
#endif


#if defined(GTA3) && defined(LC01)
        static bool spriteLoaded = false;
        onLoadAllMenuTextures += [](CMenuManager* _this) {
            if (spriteLoaded)
                return;

            int32_t slot = CTxdStore::FindTxdSlot("menu");
            if (slot != -1) {
                CTxdStore::SetCurrentTxd(slot);
                SkinSelSprite().SetTexture("skinSel");
                CTxdStore::PopCurrentTxd();
            }

            spriteLoaded = true;
        };

        onUnloadMenuTextures.before += [](CMenuManager* _this) {
            if (!spriteLoaded)
                return;


            int32_t slot = CTxdStore::FindTxdSlot("menu");
            if (slot != -1) {
                SkinSelSprite().Delete();
            }

            spriteLoaded = false;
        };
#endif

#if defined(GTA3) && defined(FRAME_LIMITER)
        static double previousTime = 0.0;
        static double startTime = -1000.0;
        static int32_t frameCounter = 0;

        onProcessGameState7.before += []() {
            if (startTime == -1000.0)
                startTime = timer.GetTimeInMilliseconds<double>();

            previousTime = timer.GetTimeInMilliseconds<double>();
        };

        onProcessGameState7.after += []() {
            if (!FrontEndMenuManager.m_bPrefsFrameLimiter)
                return;

            double currentTime = timer.GetTimeInMilliseconds<double>();
            double deltaTime = currentTime - previousTime;

            previousTime = currentTime;

            const double targetFrameDuration = 1000.0f / RsGlobal.maxFPS;
            double remainingTime = targetFrameDuration - deltaTime;

            while (remainingTime > 0.0) {
                currentTime = timer.GetTimeInMilliseconds<double>();
                deltaTime = currentTime - previousTime;
                remainingTime = targetFrameDuration - deltaTime;
            }

            frameCounter++;

            if (timer.GetTimeInMilliseconds<double>() - startTime >= 1000.0f) {
                double averageFrameTime = (timer.GetTimeInMilliseconds<double>() - startTime) / frameCounter;
                startTime = timer.GetTimeInMilliseconds<double>();
                frameCounter = 0;
            }
        };
#endif
#if defined(GTA3) && defined(GAMEPAD_SKIP_INTRO)
        // Keep TEST DL,DL and its conditional branch in the relocated trampoline.
        // Setting DL lets the native state transition run once, with native flags.
        auto skipIntro = [](plugin::patch::RegPack& regs) {
            if (GetEscGamePadOnly() || GetEnter()) regs.edx |= 1;
        };
        InstallPreservingHook(0x582BE6, {0x84, 0xD2, 0x0F, 0x84, 0x4F, 0x03, 0x00, 0x00}, skipIntro);
        InstallPreservingHook(0x582D77, {0x84, 0xD2, 0x0F, 0x84, 0xBE, 0x01, 0x00, 0x00}, skipIntro);
#endif

#if defined(GTA3) && defined(LC01)
        //auto cameraShowRasterHook = [](RwCamera* camera, void* pDev, RwUInt32 flags) {
        //    RwCameraShowRaster(camera, pDev, CMenuManager::m_bPrefsFrameLimiter || CLoadingScreen::m_bActive);
        //};
        //plugin::patch::RedirectCall(0x580CCC, LAMBDA(void, __cdecl, cameraShowRasterHook, RwCamera*, void*, RwUInt32));

        plugin::Events::initRwEvent += []() {
            CLoadingScreen::sampleManager = std::make_unique<plugin::BassSampleManager>();
            CLoadingScreen::sampleManager->settings.masterVolume = [] { return SampleManager.m_nEffectsVolume; };

            for (int32_t i = 0; i < CLoadingScreen::NUM_LOAD_SAMPLES; i++) {
                std::string str = std::format("AUDIO\\LOADING\\LOAD_{:02}.wav", i + 1);
                CLoadingScreen::sampleManager->LoadSample(GAME_PATH((char*)str.c_str()));
            }
        };

        plugin::Events::shutdownRwEvent += []() {
            CLoadingScreen::sampleManager.reset();
        };

        auto drawLoadingScreen = [](const char* str1, const char* str2, const char* splash) {
            CLoadingScreen::NewChunkLoaded();
        };

        static plugin::CdeclEvent <plugin::AddressList<0x4390B1, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickNone, void()> onProcessScript;
        onProcessScript += []() {
            CLoadingScreen::NewChunkLoaded();
        };

        //plugin::patch::RedirectJump(0x48D770, LAMBDA(void, __cdecl, drawLoadingScreen, const char*, const char*, const char*));
        // SaveLoader crash workaround
        plugin::patch::RedirectCall({
            0x47627A,
            0x48BB70,
            0x48BF0C,
            0x48BF43,
            0x48BF84,
            0x48C069,
            0x48C0B0,
            0x48C0F6,
            0x48C194,
            0x48C1BC,
            0x48C1D5,
            0x48C1F8,
            0x48C216,
            0x48C263,
            0x48C281,
            0x48C2DC,
            0x48C2F5,
            0x48C327,
            0x48C34F,
            //0x48E7E9,
            //0x582D9E,
            //0x582DD1,
            0x592C50,
            }, LAMBDA(void, __cdecl, drawLoadingScreen, const char*, const char*, const char*));

        //auto startLoadingTune = [](const char* str1, const char* str2, const char* splash) {
        //    CLoadingScreen::StartLoadingTune();
        //};
        //plugin::patch::RedirectCall(0x48E7E9, LAMBDA(void, __cdecl, startLoadingTune, const char*, const char*, const char*));

        // gGameState 1
        struct gGameState1Hook {
            void operator()(plugin::patch::RegPack& regs) {
                if (!CLoadingScreen::SKIP_EAX_NVIDIA) {
                    CLoadingScreen::LoadSplashes(true, false);
                    CLoadingScreen::Init(1);
                    CLoadingScreen::DoPCTitleFadeIn();
                    CLoadingScreen::DoPCTitleFadeOut();
                    CLoadingScreen::Shutdown();
                    CLoadingScreen::LoadSplashes(true, true);
                    CLoadingScreen::Init(true);
                    CLoadingScreen::DoPCTitleFadeIn();
                    CLoadingScreen::DoPCTitleFadeOut();
                    CLoadingScreen::Shutdown();
                }
                gGameState = 1;
            }
        };
        plugin::patch::StaticHook<gGameState1Hook>(0x582A75, 0x582A75 + 10);

        // gGamestate 5
        struct gGameState5Hook {
            void operator()(plugin::patch::RegPack& regs) {
                CLoadingScreen::Init(false);
                CLoadingScreen::DoPCTitleFadeIn();
            }
        };
        plugin::patch::StaticHook<gGameState5Hook>(0x582D9E, 0x582D9E + 5);

        // gGameState 6
        struct gGameState6Hook {
            void operator()(plugin::patch::RegPack& regs) {
                CLoadingScreen::DoPCTitleFadeOut();
            }
        };
        plugin::patch::StaticHook<gGameState6Hook>(0x582DD1, 0x582DD1 + 5);

        struct shutDownRenderWareHook {
            void operator()(plugin::patch::RegPack& regs) {
                CLoadingScreen::Shutdown();
            }
        };
        plugin::patch::StaticHook<shutDownRenderWareHook>(0x48BCB7, 0x48BCB7 + 5);

        auto fadeHook = [](CSprite2d*, void*, CRect const& rect, CRGBA const& c1, CRGBA const& c2, CRGBA const& c3, CRGBA const& c4) {
            CSprite2d::DrawRect(rect, CRGBA(0, 0, 0, c1.a));
        };
        plugin::patch::RedirectCall(0x48D426, LAMBDA(void, __fastcall, fadeHook, CSprite2d*, void*, CRect const&, CRGBA const&, CRGBA const&, CRGBA const&, CRGBA const&));

        static plugin::CdeclEvent <plugin::AddressList<0x4076DB, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickNone, void(int32_t)> onRetryLoadFile;
        onRetryLoadFile += []() {
            CLoadingScreen::Continue();
        };

        plugin::patch::Set(0x48D78F + 1, "splash1");
        plugin::patch::Set(0x48D796 + 1, "splash1");
        plugin::patch::Set(0x48E7E0 + 1, "splash1");

        // menu background
        auto changeBackgroundHack = []() {
            CMenuManager* _this = &FrontEndMenuManager;
            uint8_t prev = MENUSPRITE_FINDGAME;
            uint8_t curr = MENUSPRITE_FINDGAME;

            switch (_this->m_nPreviousMenuPage) {
            case MENUPAGE_SKIN_SELECT:
                prev = MENUSPRITE_PLAYERSET;
                break;
            };

            switch (_this->m_nCurrentMenuPage) {
            case MENUPAGE_SKIN_SELECT:
                curr = MENUSPRITE_PLAYERSET;
                break;
            };

            // prev
            plugin::patch::SetUChar(0x47A61D + 1, prev);

            // curr
            plugin::patch::SetUChar(0x47A740 + 1, curr);
        };
        plugin::patch::RedirectCall(0x47A5D1, LAMBDA(void, __cdecl, changeBackgroundHack));
#endif

 }


} skyUI;

// Stable C entry points for the cross build; exports.def preserves the MSVC API names.
#if defined(__MINGW32__)
extern "C" uint32_t sky_GetAlpha(uint32_t a) { return SkyUI::GetAlpha(a); }
extern "C" float sky_GetMenuOffsetX() { return SkyUI::GetMenuOffsetX(); }
extern "C" bool sky_GetGTA3LCS() { return SkyUI::GetGTA3LCS(); }
extern "C" uint8_t sky_GetCurrentInput() { return SkyUI::GetCurrentInput(); }
extern "C" int32_t sky_GetTimeToWaitBeforeStateChange() { return SkyUI::GetTimeToWaitBeforeStateChange(); }
extern "C" uint8_t sky_GetCheckHoverForStandardInput(CMenuManager* menu) { return SkyUI::GetCheckHoverForStandardInput(menu); }
extern "C" void sky_ProcessMenuOptionsCB(SkyUI::MenuOptionCB cb) { return SkyUI::ProcessMenuOptionsCB(cb); }
extern "C" void sky_ProcessMenuOptionsStringsCB(SkyUI::MenuOptionStringsCB cb) { return SkyUI::ProcessMenuOptionsStringsCB(cb); }
extern "C" void sky_AddEntryToMenuScreen(uint32_t s, uint32_t e, uint32_t a, const char* n, uint32_t t, uint32_t o) { return SkyUI::AddEntryToMenuScreen(s, e, a, n, t, o); }
extern "C" void sky_SaveOrLoadSettingsCB(void (*cb)(bool)) { return SkyUI::SaveOrLoadSettingsCB(cb); }
extern "C" void sky_SaveSettings() { return SkyUI::SaveSettings(); }
#endif
