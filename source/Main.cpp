// removed: plugin.h already provides safetyhook; the C:/GTA-Modding copy redefined it
// SKYUI_V242_PRIMARY_ATTACK_KEYBOARD_FIX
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
#ifdef GTASA
#include "CControllerConfigManager.h"
#endif
#include <cstdlib>

#include "plugin.h"
#ifdef GTASA
#include "SkyUILayout.h"
#endif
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
#include <fstream>
#include <Xinput.h>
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
        MENUACTION_SKYUI_CONTROLLER_TYPE, // SKYUI_V276_CONTROLLER_TYPE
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
#ifdef GTASA
    // SKYUI_V231_START_RESUME_BRIDGE: rearm only after releasing the
    // physical button within an already-open, idle SkyUI pause frontend.
    static inline bool startResumeArmed = false;
    static inline bool StartResumeBridgeEnabled() { return true; }
#endif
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

    static inline bool NativeDeleteTestEnabled() { return true; }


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
    // SKYUI_V260_MODLOADER_DYNAMIC_TABS
    static inline CRect modLoaderTabHitboxes[9];
    static inline int32_t modLoaderVisibleTabIds[9] = {};
    static inline int32_t modLoaderVisibleTabCount = 0;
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

    // SKYUI_PERF_CLEANUP: true while the player holds the camera (weapon 43). All camera-specific
    // work is skipped otherwise.
    static inline bool SkyCameraHeld() {
        CPlayerPed* player = FindPlayerPed();
        if (!player) return false;
        const int slot = static_cast<int>(player->m_nSelectedWepSlot);
        return slot >= 0 && slot < 13 && player->m_aWeapons[slot].m_eWeaponType == 43;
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
// SKYUI_V315_SAVE_PHOTO_HELPER_SPREAD
// [SAVE_PHOTO_LAYOUT] helper_spread_x: pushes the YES helper left and the NO helper
// right by the same amount (negative pulls them together). Added on top of yes/no_offset_x.
static inline float savePhotoHelperSpreadX = 0.0f;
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
    savePhotoHelperSpreadX = read("SAVE_PHOTO_LAYOUT", "helper_spread_x", 0.0f);
    skyMapDragEnabled = read("MAP_DRAG", "drag_enabled", 1.0f) != 0.0f;
    skyMapDragScale   = read("MAP_DRAG", "drag_scale", 1.0f);
    skyMapZoomEnabled = read("MAP_ZOOM", "enabled", 1.0f) != 0.0f;
    // SKYUI_MAP_ZOOM_WIDE_RANGE
    // The shared reader above rejects anything outside +-500 and silently falls back
    // to the default, so zoom_in_max above 500 was always reset to 300. Zoom gets its
    // own reader with a wider (but still sane) range.
    auto readZoom = [ini](const char* key, float fallback, float lo, float hi) -> float {
        char buf[64] = {};
        GetPrivateProfileStringA("MAP_ZOOM", key, "", buf, sizeof(buf), ini);
        if (!buf[0]) return fallback;
        char* end = nullptr;
        const float parsed = std::strtof(buf, &end);
        if (end == buf || !(parsed == parsed)) return fallback;
        while (*end == ' ' || *end == '\t') ++end;
        if (*end != '\0') return fallback;
        return (std::min)(hi, (std::max)(lo, parsed));
    };
    skyMapZoomMax = readZoom("zoom_in_max", 300.0f, 50.0f, 2000.0f);
    skyMapZoomMin = readZoom("zoom_out_min", 80.0f, 1.0f, 1000.0f);
    if (skyMapZoomMax <= skyMapZoomMin) { skyMapZoomMax = 300.0f; skyMapZoomMin = 80.0f; }
    skyMapZoomOwnInput = readZoom("own_input", 1.0f, 0.0f, 1.0f) != 0.0f;
    skyMapZoomStep     = readZoom("zoom_step", 20.0f, 1.0f, 100.0f);
    skyMapZoomToCursor = readZoom("zoom_to_cursor", 1.0f, 0.0f, 1.0f) != 0.0f;
    skyMapZoomDebug    = readZoom("debug_log", 0.0f, 0.0f, 1.0f) != 0.0f;
    skyMapZoomWatch    = readZoom("watch_writes", 0.0f, 0.0f, 1.0f) != 0.0f;
    skyMapZoomWatchReads = readZoom("watch_reads", 0.0f, 0.0f, 1.0f) != 0.0f; // SKYUI_MAP_ZOOM_WATCH_READS
    skyMapZoomDumpCode = readZoom("dump_code", 0.0f, 0.0f, 1.0f) != 0.0f; // SKYUI_MAP_ZOOM_RADAR_PROBE
    skyMapZoomUnhookWsf = static_cast<int>(readZoom("unhook_wsf_map", 2.0f, 0.0f, 2.0f) + 0.5f); // SKYUI_MAP_ZOOM_UNHOOK_WSF
    skyMapLockPosition = readZoom("lock_position", 1.0f, 0.0f, 1.0f) != 0.0f;
    skyMapZoomSmooth      = readZoom("zoom_smooth", 1.0f, 0.0f, 1.0f) != 0.0f;
    skyMapZoomSmoothSpeed = readZoom("zoom_smooth_speed", 14.0f, 1.0f, 60.0f);
    skyMapZoomPadSpeed = readZoom("zoom_pad_speed", 6.0f, 0.0f, 40.0f); // SKYUI_MAP_ZOOM_PAD
    skyMapPadScrollSpeed = readZoom("pad_scroll_speed", 2.0f, 0.1f, 20.0f); // SKYUI_MAP_PAD_SCROLL
    skyMapPadScrollRefZoom = readZoom("pad_scroll_ref_zoom", 700.0f, 0.0f, 5000.0f);
    skyMapPadScrollGlide = readZoom("pad_scroll_glide", 10.0f, 0.0f, 60.0f);
    skyMapEdgeStop = readZoom("map_edge_stop", 1.0f, 0.0f, 1.0f) != 0.0f; // SKYUI_MAP_ZOOM_PAD_V5
    skyMapEdgeMargin = readZoom("map_edge_margin", 0.0f, -200.0f, 200.0f);
    skyMapGridSnap      = readZoom("grid_snap", 1.0f, 0.0f, 1.0f) != 0.0f;
    skyMapGridThickness = readZoom("grid_thickness", 0.0f, 0.0f, 10.0f);
    skyMapGridFollowCursor = readZoom("grid_follow_cursor", 1.0f, 0.0f, 1.0f) != 0.0f;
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
    // SKYUI_V239_CAMERA_ACTION_LATCH
    static inline bool cameraSecondaryLatched = false;
    static inline DWORD cameraSecondaryLatchTick = 0;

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
    // SKYUI_V284_EMBEDDED_PHOTO_GALLERY_TRANSLATIONS
    // English fallback; languages: 1 French, 2 German, 3 Italian, 4 Spanish.
    // SKYUI_V285_GALLERY_TAB_HEADER: native font, embedded translated title.
    static inline const plugin::char_t* SkyV284PhotoText(const char* english) {
        if (!english) return "";
        int language = FrontEndMenuManager.m_nPrefsLanguage;
        if (language < 1 || language > 4) return english;
        struct Translation { const char* english; const char* localized[4]; };
        static const Translation entries[] = {
            {"Gallery", {"Galerie", "Galerie", "Galleria", "Galeria"}},
            {"Delete Photo", {"Supprimer la photo", "Foto loeschen", "Elimina foto", "Eliminar foto"}},
            {"Photo removed successfully. Select OK to continue.", {"Photo supprimee. Selectionnez OK pour continuer.", "Foto entfernt. OK zum Fortfahren waehlen.", "Foto eliminata. Seleziona OK per continuare.", "Foto eliminada. Selecciona ACEPTAR para continuar."}},
            {"Save Successful. Select OK to continue.", {"Enregistrement reussi. Selectionnez OK pour continuer.", "Speichern erfolgreich. OK zum Fortfahren waehlen.", "Salvataggio riuscito. Seleziona OK per continuare.", "Guardado correcto. Selecciona ACEPTAR para continuar."}},
            {"OK", {"OK", "OK", "OK", "ACEPTAR"}},
            {"ONE PHOTO", {"UNE PHOTO", "EIN FOTO", "UNA FOTO", "UNA FOTO"}},
            {"ALL PHOTOS", {"TOUTES LES PHOTOS", "ALLE FOTOS", "TUTTE LE FOTO", "TODAS LAS FOTOS"}},
            {"Do you wish to delete one photograph or all photographs from your Gallery?", {"Voulez-vous supprimer une photo ou toutes les photos de votre galerie ?", "Ein Foto oder alle Fotos aus der Galerie loeschen?", "Vuoi eliminare una foto o tutte le foto dalla galleria?", "Quieres eliminar una foto o todas las fotos de la galeria?"}},
            {"Are you sure you wish to delete all photographs?", {"Voulez-vous vraiment supprimer toutes les photos ?", "Wirklich alle Fotos loeschen?", "Vuoi davvero eliminare tutte le foto?", "Seguro que quieres eliminar todas las fotos?"}},
            {"Are you sure you wish to delete this photograph?", {"Voulez-vous vraiment supprimer cette photo ?", "Dieses Foto wirklich loeschen?", "Vuoi davvero eliminare questa foto?", "Seguro que quieres eliminar esta foto?"}},
            {"Do you wish to save this photograph?", {"Voulez-vous enregistrer cette photo ?", "Moechtest du dieses Foto speichern?", "Vuoi salvare questa foto?", "Quieres guardar esta foto?"}},
            {"Are you sure you want to delete this photo?", {"Voulez-vous vraiment supprimer cette photo ?", "Dieses Foto wirklich loeschen?", "Vuoi davvero eliminare questa foto?", "Seguro que quieres eliminar esta foto?"}},
            {"YES", {"OUI", "JA", "SI", "SI"}},
            {"NO", {"NON", "NEIN", "NO", "NO"}},
            {"SELECT", {"SELECTIONNER", "AUSWAEHLEN", "SELEZIONA", "SELECCIONAR"}},
            {"DELETE", {"SUPPRIMER", "LOESCHEN", "ELIMINA", "ELIMINAR"}},
            {"MOVE", {"DEPLACER", "BEWEGEN", "SPOSTA", "MOVER"}},
            {"SKIP BACK", {"PHOTO PRECEDENTE", "ZURUECKSPRINGEN", "SALTA INDIETRO", "SALTAR ATRAS"}},
            {"SKIP FORWARD", {"PHOTO SUIVANTE", "VORWAERTSSPRINGEN", "SALTA AVANTI", "SALTAR ADELANTE"}},
            {"SCROLL", {"DEFILER", "SCROLLEN", "SCORRI", "DESPLAZAR"}},
            {"Photograph saved", {"Photo enregistree", "Foto gespeichert", "Foto salvata", "Foto guardada"}},
            {"Could not save photograph", {"Impossible d'enregistrer la photo", "Foto konnte nicht gespeichert werden", "Impossibile salvare la foto", "No se pudo guardar la foto"}},
            {"Could not delete photograph", {"Impossible de supprimer la photo", "Foto konnte nicht geloescht werden", "Impossibile eliminare la foto", "No se pudo eliminar la foto"}},
            {"Photograph deleted", {"Photo supprimee", "Foto geloescht", "Foto eliminata", "Foto eliminada"}},
            {"Photograph no longer exists", {"La photo n'existe plus", "Foto ist nicht mehr vorhanden", "La foto non esiste piu", "La foto ya no existe"}},
            {"This photograph could not be loaded", {"Impossible de charger cette photo", "Foto konnte nicht geladen werden", "Impossibile caricare la foto", "No se pudo cargar esta foto"}},
            {"Could not verify captured photograph", {"Impossible de verifier la photo", "Aufgenommenes Foto konnte nicht geprueft werden", "Impossibile verificare la foto scattata", "No se pudo verificar la foto capturada"}},
        };
        for (const auto& entry : entries) {
            if (strcmp(english, entry.english) == 0)
                return entry.localized[language - 1];
        }
        return english;
    }

    static inline int skyNativeDeleteScope = 0; // 0 one photo, 1 all photographs
    static inline const plugin::char_t* NativeDeletePageText(const char* key) {
        if (!key) return nullptr;
        if (skyNativePhotoRemovedPageId >= 0 &&
            FrontEndMenuManager.m_nCurrentMenuPage == skyNativePhotoRemovedPageId) {
            if (strcmp(key, "FEP_QUI") == 0) return SkyV284PhotoText("Gallery");
            if (strcmp(key, "FEQ_SRE") == 0)
                return SkyV284PhotoText("Photo removed successfully. Select OK to continue.");
            if (strcmp(key, "SK_ROK") == 0) return SkyV284PhotoText("OK");
            return nullptr;
        }
        if (skyNativeCameraSuccessPageId >= 0 &&
            FrontEndMenuManager.m_nCurrentMenuPage == skyNativeCameraSuccessPageId) {
            if (strcmp(key, "FEP_QUI") == 0) return SkyV284PhotoText("Gallery");
            if (strcmp(key, "FEQ_SRE") == 0)
                return SkyV284PhotoText(SkyV284PhotoText("Save Successful. Select OK to continue."));
            if (strcmp(key, "SK_COK") == 0) return SkyV284PhotoText("OK");
            return nullptr;
        }
        if (skyNativeDeleteTestPageId < 0) return nullptr;
        const int page = FrontEndMenuManager.m_nCurrentMenuPage;
        if (page != skyNativeDeleteTestPageId &&
            page != skyNativeDeleteChoicePageId) return nullptr;
        if (strcmp(key, "FEP_QUI") == 0) return SkyV284PhotoText("Delete Photo");
        if (strcmp(key, "SK_DONE") == 0) return SkyV284PhotoText("ONE PHOTO");
        if (strcmp(key, "SK_DALL") == 0) return SkyV284PhotoText("ALL PHOTOS");
        if (strcmp(key, "FEQ_SRE") == 0) {
            if (page == skyNativeDeleteChoicePageId)
                return SkyV284PhotoText("Do you wish to delete one photograph or all photographs from your Gallery?");
            return skyNativeDeleteScope == 1
                ? SkyV284PhotoText("Are you sure you wish to delete all photographs?")
                : SkyV284PhotoText("Are you sure you wish to delete this photograph?");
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
    // SKYUI_V288_PS_SELECT_SWITCH: optional PlayStation SELECT artwork.
    static inline CSprite2d skyPs3SelectAltSprite = {};
    // V278: controller illustrations inside fronten_SkyUI.txd.
    static inline CSprite2d skyPs3ControllerSprite = {};
    static inline CSprite2d skyXboxControllerSprite = {};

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
    static inline bool galleryShowSaveHelper = false; // SKYUI_GALLERY_HIDE_TOP_ROW: INI [GALLERY_TOP_ROW] show_save_helper
    static inline bool galleryShowStatus = false;     // SKYUI_GALLERY_HIDE_TOP_ROW: INI [GALLERY_TOP_ROW] show_status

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
        galleryShowSaveHelper = GetPrivateProfileIntA("GALLERY_TOP_ROW", "show_save_helper", 0, ini) != 0; // SKYUI_GALLERY_HIDE_TOP_ROW
        galleryShowStatus = GetPrivateProfileIntA("GALLERY_TOP_ROW", "show_status", 0, ini) != 0;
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
    // V276 controller family: false=Xbox, true=PlayStation. Visual prompts only.

#endif

    struct tMenuTab {
        char str[8];
        float x, y;
        uint8_t targetPage;
    };


    // SKYUI_V250_OG_TAB: applied when settings are read at startup.
    static inline bool skyOgTab = false;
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

    // SKYUI_V225: Do not reinterpret START as BACK; native GTA/GInput owns START.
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

#ifdef GTASA
    // SKYUI_V317_MAP_DRAG
    // Hold the left mouse button on the expanded pause-menu map and drag to pan it,
    // like the menu-map project: while LMB is held the map follows the mouse.
    // INI [MAP_DRAG]: drag_enabled (1/0), drag_scale (pixels -> map units).
    static inline bool  skyMapDragEnabled = true;
    static inline float skyMapDragScale   = 1.0f;
    static inline bool  skyMapDragMoved   = false;


    static inline bool SkyMapDragActive(CMenuManager* menu) {
        return skyMapDragEnabled && menu &&
            menu->m_nCurrentMenuPage == MENUPAGE_MAP &&
            currentInput == INPUT_STANDARD &&
            menuState == STATE_IDLE;
    }

    // Called once per frame before the native menu draw.
    static inline void SkyUpdateMapDrag(CMenuManager* menu) {
        static bool dragging = false;
        static int lastX = 0, lastY = 0;
        static float travel = 0.0f;

        CPad* pad = CPad::GetPad(0);
        if (!pad || !SkyMapDragActive(menu) || !menu->m_bShowMouse ||
            !pad->NewMouseControllerState.lmb) {
            dragging = false;
            travel = 0.0f;
            skyMapDragMoved = false;
            return;
        }

        const int mx = menu->m_nMousePosX;
        const int my = menu->m_nMousePosY;
        if (!dragging) {
            dragging = true;
            lastX = mx;
            lastY = my;
            travel = 0.0f;
            return;
        }

        const int ddx = mx - lastX;
        const int ddy = my - lastY;
        lastX = mx;
        lastY = my;
        if (ddx == 0 && ddy == 0) return;

        travel += static_cast<float>((ddx < 0 ? -ddx : ddx) + (ddy < 0 ? -ddy : ddy));
        if (travel < 4.0f) return; // a plain click, not a drag

        skyMapDragMoved = true;
        menu->m_fMapBaseX += static_cast<float>(ddx) * skyMapDragScale;
        menu->m_fMapBaseY += static_cast<float>(ddy) * skyMapDragScale;

    }

    // While a drag is in progress (and on its release frame), hide the left mouse
    // button from the native map input so it cannot treat the drag as a click.
    struct SkyMapDragInputMask {
        CPad* pad = nullptr;
        bool active = false;
        bool savedNew = false;
        bool savedOld = false;
        explicit SkyMapDragInputMask(CMenuManager* menu) {
            pad = CPad::GetPad(0);
            if (!pad || !skyMapDragMoved || !SkyMapDragActive(menu)) return;
            const bool down = pad->NewMouseControllerState.lmb != 0;
            const bool released = !down && pad->OldMouseControllerState.lmb != 0;
            if (!down && !released) return;
            active = true;
            savedNew = pad->NewMouseControllerState.lmb != 0;
            savedOld = pad->OldMouseControllerState.lmb != 0;
            pad->NewMouseControllerState.lmb = 0;
            pad->OldMouseControllerState.lmb = 0;
        }
        ~SkyMapDragInputMask() {
            if (!active) return;
            pad->NewMouseControllerState.lmb = savedNew ? 1 : 0;
            pad->OldMouseControllerState.lmb = savedOld ? 1 : 0;
        }
    };

    // SKYUI_NATIVE_WHEEL_MASK
    // The game's map input (UserInput -> 0x5773D0) reads NewMouseControllerState.wheelUp /
    // wheelDown (0xB7341B / 0xB7341C) as a level and steps the zoom itself, in the same
    // frame and before SkyUI's own zoom runs. While SkyUI owns the map zoom, hide ONLY
    // those two wheel bytes from the native map input and restore them straight after.
    // Page Up / Page Down, mouse buttons, position and everything else are untouched, and
    // every other reader (SkyUI's own zoom at draw time, menu arrows) sees the real state.
    // Plain map only: when the blip / legend panel is open the wheel is left alone.
    struct SkyNativeWheelMask {
        CPad* pad = nullptr;
        bool active = false;
        bool nu = false, nd = false, ou = false, od = false;
        explicit SkyNativeWheelMask(CMenuManager* menu) {
            pad = CPad::GetPad(0);
            if (!pad || !menu || !skyMapZoomEnabled || !skyMapZoomOwnInput ||
                menu->m_nCurrentMenuPage != MENUPAGE_MAP ||
                currentInput != INPUT_STANDARD || menuState != STATE_IDLE ||
                menu->n_nMenuSystemPanelId != -99) return;
            active = true;
            nu = pad->NewMouseControllerState.wheelUp != 0;
            nd = pad->NewMouseControllerState.wheelDown != 0;
            ou = pad->OldMouseControllerState.wheelUp != 0;
            od = pad->OldMouseControllerState.wheelDown != 0;
            pad->NewMouseControllerState.wheelUp = 0;
            pad->NewMouseControllerState.wheelDown = 0;
            pad->OldMouseControllerState.wheelUp = 0;
            pad->OldMouseControllerState.wheelDown = 0;
        }
        ~SkyNativeWheelMask() {
            if (!active) return;
            pad->NewMouseControllerState.wheelUp = nu ? 1 : 0;
            pad->NewMouseControllerState.wheelDown = nd ? 1 : 0;
            pad->OldMouseControllerState.wheelUp = ou ? 1 : 0;
            pad->OldMouseControllerState.wheelDown = od ? 1 : 0;
        }
    };
#endif

#ifdef GTASA
    // SKYUI_V322_MAP_ZOOM_RANGE
    // Extended pause-menu map zoom range: the same six patches MapFix.asi applies
    // (GTA SA 1.0 US). INI [MAP_ZOOM]: enabled, zoom_in_max, zoom_out_min.
    static inline bool  skyMapZoomEnabled = true;
    // SKYUI_MAP_GRID_LINE_SNAP
    // The game's grid lines are thin rectangles at fractional pixel positions, so their
    // width and position shimmer while the map moves. INI [MAP_ZOOM]: grid_snap (1 = smooth
    // anti-aliased lines, 0 = game's own), grid_thickness (pixels, 0 = game's thickness).
    static inline bool  skyMapGridSnap      = true;
    static inline float skyMapGridThickness = 0.0f;
    // SKYUI_TAB_LAYOUT: INI [TAB_LAYOUT]: extra scale / position / letter spacing for the menu tabs,
    // for all tabs together and per tab (GTA SA tab order: game, brief, map, stats, controller, audio, gallery, display, graphics).
    struct SkyTabCfg { float scaleX = 1.0f; float scaleY = 1.0f; float offX = 0.0f; float offY = 0.0f; float spacing = 0.0f; };
    static inline SkyTabCfg skyTabAll = {};
    static inline SkyTabCfg skyTabEach[9] = {};
    static inline float skyTabRowGapExtra = 0.0f;
    static inline bool  skyMapGridFollowCursor = true; // SKYUI_MAP_GRID_FOLLOW_CURSOR: INI [MAP_ZOOM] grid_follow_cursor
    static inline float skyMapZoomMax     = 300.0f;
    static inline float skyMapZoomMin     = 80.0f;
    static inline float skyMapZoomScale   = 0.0025f; // read by four map code sites, so it must outlive the patch
    // SKYUI_MAP_ZOOM_OWN_INPUT
    // The game re-clamps the map zoom to its own limit as soon as the wheel is used,
    // so patched limits only showed on first open. SkyUI therefore handles wheel zoom
    // on the map page itself and writes the zoom every frame.
    // INI [MAP_ZOOM]: own_input (1/0), zoom_step (percent per wheel notch).
    static inline bool  skyMapZoomOwnInput = true;  // SkyUI zooms: no recentring fight, exact cursor anchor
    static inline float skyMapZoomStep     = 20.0f;
    static inline bool  skyZoomOwned       = false;
    static inline float skyZoomValue       = 0.0f;
    // SKYUI_MAP_ZOOM_TO_CURSOR
    // INI zoom_to_cursor = 1 (default): zoom around the mouse pointer. 0: zoom around the
    // centre of the screen.
    static inline bool  skyMapZoomToCursor = true;
    // Mouse pixels -> map base units. Measured from the game's own zoom anchor
    // (x: 853.33 units across the screen width, y: 448 units over its height);
    // refined at runtime from clean samples.
    static inline float skyZoomKx          = 0.0f;
    static inline float skyZoomKy          = 0.0f;
    // After a zoom change the game clamps the map position to its own bounds and
    // yanks the map sideways. Ignore that for a short window unless the player scrolls.
    static inline int   skyZoomRejectFrames = 0;
    // SKYUI_MAP_LOCK_POSITION: INI lock_position (1 = default). The game recentres the map
    // after zoom steps to keep its own limits; with a wider zoom range those limits bind
    // constantly and fight the cursor anchor. Locked: the map stays exactly where the zoom
    // (or you, scrolling / dragging) put it. 0 = let the game recentre (vanilla).
    static inline bool  skyMapLockPosition = true;
    // Smooth zoom: a wheel notch sets a target and the zoom eases toward it each frame.
    // INI: zoom_smooth (1/0), zoom_smooth_speed (higher = snappier, per second).
    static inline bool  skyMapZoomSmooth      = true;
    static inline float skyMapZoomSmoothSpeed = 14.0f;
    static inline float skyMapZoomPadSpeed = 6.0f; // SKYUI_MAP_ZOOM_PAD: INI zoom_pad_speed (notches/s at full trigger, 0 = off)
    static inline float skyPadZoomIn = 0.0f;  // SKYUI_MAP_ZOOM_PAD
    static inline float skyPadZoomOut = 0.0f; // SKYUI_MAP_ZOOM_PAD
    static inline bool  skyZoomPadAnchor = false; // SKYUI_MAP_ZOOM_PAD
    static inline float skyPadScrollPendX = 0.0f;       // SKYUI_MAP_ZOOM_PAD_V4: scroll still to be applied
    static inline float skyPadScrollPendY = 0.0f;
    static inline float skyMapPadScrollGlide = 10.0f;   // INI pad_scroll_glide (per second, 0 = old jumpy behaviour)
    static inline int   skyMapLastDevice = 0;           // 0 unknown, 1 pad, 2 mouse (last one used)
    static inline bool  skyMapEdgeStop = true;    // SKYUI_MAP_ZOOM_PAD_V5: INI map_edge_stop (1 = scrolling stops at the map edge)
    static inline float skyMapEdgeMargin = 0.0f;  // INI map_edge_margin (map units; + scrolls a little past the edge)
    static inline int   skyScrollSignX = 0;       // direction of the scroll being held (the game's pull-back is ignored)
    static inline int   skyScrollSignY = 0;
    static inline float skyMapPadScrollSpeed = 2.0f;     // SKYUI_MAP_PAD_SCROLL: INI pad_scroll_speed (1 = game default)
    static inline float skyMapPadScrollRefZoom = 700.0f; // SKYUI_MAP_PAD_SCROLL: INI pad_scroll_ref_zoom (0 = no zoom scaling)
    static inline float skyZoomTarget         = 0.0f;
    static inline float skyZoomAx             = 0.0f; // anchor of the zoom in progress (map units)
    static inline float skyZoomAy             = 0.0f;
    static inline bool  skyZoomAnchorSet      = false;
    static inline bool  skyZoomPrevValid   = false;
    static inline float skyZoomPrevBaseX   = 0.0f;
    static inline float skyZoomPrevBaseY   = 0.0f;
    // SKYUI_MAP_ZOOM_DEBUG_LOG: INI debug_log = 1 writes <ini>.mapzoom.log (max 400 lines).
    static inline bool  skyMapZoomDebug    = false;
    static inline int   skyZoomDbgLines    = 0;
    static inline int   skyZoomDbgTail     = 0;
    static inline int   skyZoomDbgFrame    = 0;
    // SKYUI_MAP_ZOOM_PROBE
    // The game's wheel handler moves the map around the cursor (exactly what we want) but
    // then clamps/recentres the map position, which fights the zoom. To read the exact
    // cursor anchor without that clamp, on wheel frames the game runs its step on a safe
    // probe state (mid zoom, map centred, far from its limits); its shift gives the anchor,
    // then the real zoom/position are restored untouched.
    static inline bool  skyProbeActive      = false;
    static inline bool  skyProbeResultValid = false;
    static inline int   skyProbeDir         = 0;
    static inline float skyProbeZoomUsed    = 0.0f;
    static inline float skyProbeSavedZoom   = 0.0f;
    static inline float skyProbeSavedBaseX  = 0.0f;
    static inline float skyProbeSavedBaseY  = 0.0f;
    static inline float skyProbeAx          = 0.0f;
    static inline float skyProbeAy          = 0.0f;
    // Native-zoom limiter state (own_input = 0): keeps the game's own zoom inside the
    // configured range instead of letting it run away past the limit.
    static inline bool  skyClampPrevValid  = false;
    static inline float skyClampPrevZoom   = 0.0f;
    static inline float skyClampPrevBaseX  = 0.0f;
    static inline float skyClampPrevBaseY  = 0.0f;
    // SKYUI_MAP_ZOOM_WATCH: INI watch_writes = 1 writes <ini>.zoomwatch.log listing every
    // game instruction that writes the map zoom / map position while the map is open.
    static inline bool   skyMapZoomWatch = false;
    static inline bool   skyMapZoomWatchReads = false; // SKYUI_MAP_ZOOM_WATCH_READS
    static inline bool   skyMapZoomDumpCode = false;  // SKYUI_MAP_ZOOM_RADAR_PROBE
    static inline int    skyMapZoomUnhookWsf = 2; // SKYUI_MAP_ZOOM_UNHOOK_WSF: INI unhook_wsf_map: 0 off, 1 whenever the map is open, 2 only while the mouse is the active device (default)
    static inline HANDLE skyWatchLogFile = INVALID_HANDLE_VALUE;
    static inline volatile LONG skyWatchLines = 0;
    struct SkyWatchArgs { HANDLE thread; uintptr_t a0, a1, a2; };
    static inline SkyWatchArgs skyWatchArgs = {};

    template <typename... A>
    static inline void SkyZoomLog(const char* fmt, A... a) {
        if (!skyMapZoomDebug || skyZoomDbgLines >= 400) return;
        char buf[512] = {};
        std::snprintf(buf, sizeof(buf), fmt, a...);
        std::ofstream f(skyMenuOptions.path + ".mapzoom.log", std::ios::app);
        if (!f) return;
        f << buf;
        ++skyZoomDbgLines;
    }

    static LONG CALLBACK SkyZoomWatchHandler(PEXCEPTION_POINTERS ep) {
        if (!ep || ep->ExceptionRecord->ExceptionCode != EXCEPTION_SINGLE_STEP)
            return EXCEPTION_CONTINUE_SEARCH;
        CONTEXT* c = ep->ContextRecord;
        const DWORD hit = c->Dr6 & 0xFu;
        if (!hit) return EXCEPTION_CONTINUE_SEARCH;
        c->Dr6 = 0;
        if (skyWatchLogFile != INVALID_HANDLE_VALUE &&
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP) {
            const uintptr_t eip = c->Eip;
            const int which = (hit & 1u) ? 0 : ((hit & 2u) ? 1 : 2);
            const char* what = which == 0 ? "zoom" : (which == 1 ? "baseX" : "baseY");
            // SKYUI_MAP_ZOOM_WATCH_READS: with watch_reads = 1 the watch also fires on READS.
            // Every distinct accessing instruction is logged once (not every hit), with 32 bytes
            // of code before it and 16 after, so the surrounding instructions can be decoded.
            bool log = false;
            if (skyMapZoomWatchReads) {
                static uintptr_t seenEip[256] = {};
                static uint8_t seenWhich[256] = {};
                static int seenCount = 0;
                bool dup = false;
                for (int i = 0; i < seenCount; ++i)
                    if (seenEip[i] == eip && seenWhich[i] == which) { dup = true; break; }
                if (!dup && seenCount < 256) {
                    seenEip[seenCount] = eip;
                    seenWhich[seenCount] = static_cast<uint8_t>(which);
                    ++seenCount;
                    log = true;
                }
            } else if (skyWatchLines < 800) {
                InterlockedIncrement(&skyWatchLines);
                log = true;
            }
            if (log) {
                static const char digits[] = "0123456789ABCDEF";
                char hex[160] = {};
                const uint8_t* b = reinterpret_cast<const uint8_t*>(eip) - 32;
                for (int i = 0; i < 48; ++i) {
                    hex[i * 3] = digits[b[i] >> 4];
                    hex[i * 3 + 1] = digits[b[i] & 15];
                    hex[i * 3 + 2] = (i == 31) ? '|' : ' ';
                }
                char line[512];
                const int n = std::snprintf(line, sizeof(line),
                    "F%d %s access, next eip=%08X (%s) | zoom=%.3f base=%.2f,%.2f | bytes=%s\r\n",
                    skyZoomDbgFrame, what, static_cast<unsigned>(eip),
                    (eip >= 0x401000 && eip < 0x860000) ? "GAME" : "SkyUI/other",
                    FrontEndMenuManager.m_fMapZoom, FrontEndMenuManager.m_fMapBaseX,
                    FrontEndMenuManager.m_fMapBaseY, hex);
                DWORD written = 0;
                if (n > 0) WriteFile(skyWatchLogFile, line, static_cast<DWORD>(n), &written, nullptr);
            }
        }
        return EXCEPTION_CONTINUE_EXECUTION;
    }

    static DWORD WINAPI SkyZoomWatchThread(LPVOID) {
        SuspendThread(skyWatchArgs.thread);
        CONTEXT c = {};
        c.ContextFlags = CONTEXT_DEBUG_REGISTERS;
        if (GetThreadContext(skyWatchArgs.thread, &c)) {
            c.Dr0 = static_cast<DWORD>(skyWatchArgs.a0);
            c.Dr1 = static_cast<DWORD>(skyWatchArgs.a1);
            c.Dr2 = static_cast<DWORD>(skyWatchArgs.a2);
            const DWORD rw = skyMapZoomWatchReads ? 3u : 1u; // 3 = break on read or write
            // Local-enable DR0..DR2, 4 bytes each.
            c.Dr7 = (1u << 0) | (1u << 2) | (1u << 4) |
                    (rw << 16) | (3u << 18) |
                    (rw << 20) | (3u << 22) |
                    (rw << 24) | (3u << 26);
            SetThreadContext(skyWatchArgs.thread, &c);
        }
        ResumeThread(skyWatchArgs.thread);
        CloseHandle(skyWatchArgs.thread);
        return 0;
    }

    static inline void SkyInstallZoomWatch() {
        static bool installed = false;
        if (installed || (!skyMapZoomWatch && !skyMapZoomWatchReads)) return;
        installed = true;
        const std::string logPath = skyMenuOptions.path + ".zoomwatch.log";
        skyWatchLogFile = CreateFileA(logPath.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                                      CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (skyWatchLogFile == INVALID_HANDLE_VALUE) return;
        AddVectoredExceptionHandler(1, SkyZoomWatchHandler);
        HANDLE th = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_SET_CONTEXT,
                               FALSE, GetCurrentThreadId());
        if (!th) return;
        skyWatchArgs = { th,
            reinterpret_cast<uintptr_t>(&FrontEndMenuManager.m_fMapZoom),
            reinterpret_cast<uintptr_t>(&FrontEndMenuManager.m_fMapBaseX),
            reinterpret_cast<uintptr_t>(&FrontEndMenuManager.m_fMapBaseY) };
        HANDLE t = CreateThread(nullptr, 0, SkyZoomWatchThread, nullptr, 0, nullptr);
        if (t) CloseHandle(t); else CloseHandle(th);
    }

    static inline void InstallMapZoomRange() {
        if (!skyMapZoomEnabled) return;
        // Each of these four instructions must still carry an absolute pointer into the
        // exe's own data. Anything else means another mod already owns the site (for
        // example MapFix.asi), so leave the whole range alone.
        static const uintptr_t sites[] = { 0x57831C, 0x577E6C, 0x57864C, 0x5784B1 };
        for (uintptr_t site : sites) {
            const uint32_t operand = *reinterpret_cast<const uint32_t*>(site);
            if (operand < 0x00400000u || operand > 0x00E00000u) return;
        }
        plugin::patch::SetFloat(0x57453D, skyMapZoomMax);
        plugin::patch::SetFloat(0x858F48, skyMapZoomMin);
        for (uintptr_t site : sites)
            plugin::patch::SetPointer(site, &skyMapZoomScale);
    }
#endif

    static inline bool SkyMapNavInputActive() {
        CPad* pad = CPad::GetPad(0);
        if (!pad) return false;
        const auto& k = pad->NewKeyState;
        const auto& st = pad->NewState;
        return k.left || k.right || k.up || k.down ||
            st.DPadLeft || st.DPadRight || st.DPadUp || st.DPadDown ||
            std::abs(static_cast<int>(st.LeftStickX)) > 20 ||
            std::abs(static_cast<int>(st.LeftStickY)) > 20 ||
            pad->NewMouseControllerState.lmb;
    }

    static inline void SkyUpdateMapZoom(CMenuManager* menu) {
        if (!skyMapZoomEnabled || !skyMapZoomOwnInput || !menu ||
            menu->m_nCurrentMenuPage != MENUPAGE_MAP ||
            (currentInput != INPUT_STANDARD && currentInput != INPUT_TAB) || menuState != STATE_IDLE) {
            skyZoomOwned = false;
            skyZoomPrevValid = false;
            skyZoomRejectFrames = 0;
            skyZoomAnchorSet = false; skyPadScrollPendX = skyPadScrollPendY = 0.0f;
            return;
        }

        // Frame time (seconds), clamped so a hitch can't cause a jump.
        static LARGE_INTEGER freq = {}, last = {};
        if (!freq.QuadPart) QueryPerformanceFrequency(&freq);
        LARGE_INTEGER now; QueryPerformanceCounter(&now);
        float dt = last.QuadPart ? static_cast<float>(now.QuadPart - last.QuadPart) / static_cast<float>(freq.QuadPart) : 0.016f;
        last = now;
        dt = (std::min)(0.1f, (std::max)(0.0005f, dt));

        if (!skyZoomOwned) {
            // Adopt whatever zoom the map opened with.
            skyZoomValue = skyZoomTarget = menu->m_fMapZoom;
            skyZoomOwned = true;
            skyZoomAnchorSet = false;
        }
        if (skyZoomKx <= 0.0f && SCREEN_WIDTH > 0.0f && SCREEN_HEIGHT > 0.0f) {
            skyZoomKx = 853.333f / SCREEN_WIDTH;
            skyZoomKy = 448.0f / SCREEN_HEIGHT;
        }
        const float oldZoom = skyZoomValue;
        const float natZoom = menu->m_fMapZoom;
        const float natBaseX = menu->m_fMapBaseX;
        const float natBaseY = menu->m_fMapBaseY;
        const float mouseX = static_cast<float>(menu->m_nMousePosX);
        const float mouseY = static_cast<float>(menu->m_nMousePosY);
        ++skyZoomDbgFrame;

        const bool wheelUp = GetWheelUp();
        const bool wheelDown = GetWheelDown();
        const bool wheel = wheelUp || wheelDown;
        const bool nativeMoved = skyZoomPrevValid && oldZoom > 0.0f &&
            std::fabs(natZoom - oldZoom) > 1e-3f;
        const bool nav = SkyMapNavInputActive();

        if (wheel) {
            // Anchor: the game zooms around the cursor, and on the first frame of a notch
            // its map shift gives that anchor exactly (base' = A - (A - base) * ratio).
            // Later frames of the notch, and any frame where the game clamps the position,
            // give unusable values, so a sample is accepted only when it agrees with the
            // cursor model; otherwise the model is used.
            float ax = (skyMapZoomToCursor ? mouseX : SCREEN_WIDTH * 0.5f) * skyZoomKx;
            float ay = (skyMapZoomToCursor ? mouseY : SCREEN_HEIGHT * 0.5f) * skyZoomKy;
            if (skyMapZoomToCursor && nativeMoved) {
                const float rn = natZoom / oldZoom;
                if (std::fabs(rn - 1.0f) > 1e-4f) {
                    const float inv = 1.0f / (1.0f - rn);
                    const float dx = (natBaseX - rn * skyZoomPrevBaseX) * inv;
                    const float dy = (natBaseY - rn * skyZoomPrevBaseY) * inv;
                    const float ex = std::fabs(dx - ax), ey = std::fabs(dy - ay);
                    if (ex < 0.06f * 853.0f) { if (ex < 0.03f * 853.0f && mouseX > 50.0f) skyZoomKx += 0.5f * (dx / mouseX - skyZoomKx); ax = dx; }
                    if (ey < 0.06f * 448.0f) { if (ey < 0.03f * 448.0f && mouseY > 50.0f) skyZoomKy += 0.5f * (dy / mouseY - skyZoomKy); ay = dy; }
                }
            }
            if (skyMapZoomToCursor && skyProbeResultValid) {
                // Exact anchor straight from the game's own wheel handler.
                ax = skyProbeAx;
                ay = skyProbeAy;
                if (mouseX > 50.0f) skyZoomKx += 0.5f * (ax / mouseX - skyZoomKx);
                if (mouseY > 50.0f) skyZoomKy += 0.5f * (ay / mouseY - skyZoomKy);
            }
            skyZoomAx = ax;
            skyZoomAy = ay;
            skyZoomAnchorSet = true;

            skyZoomPadAnchor = false; // SKYUI_MAP_ZOOM_PAD
            const float f = 1.0f + skyMapZoomStep * 0.01f;
            skyZoomTarget = wheelUp ? skyZoomTarget * f : skyZoomTarget / f;
            if (!(skyZoomTarget == skyZoomTarget)) skyZoomTarget = skyMapZoomMax;
            skyZoomTarget = (std::min)(skyMapZoomMax, (std::max)(skyMapZoomMin, skyZoomTarget));
        }
        // SKYUI_MAP_ZOOM_PAD: hold L2 = zoom in, R2 = zoom out; partial trigger = slower.
        // No pointer with a controller, so the zoom anchors on the screen centre.
        if (skyPadZoomIn > 0.0f || skyPadZoomOut > 0.0f) {
            const float dir = skyPadZoomIn > 0.0f ? skyPadZoomIn : -skyPadZoomOut;
            if (!wheel) {
                skyZoomAx = SCREEN_WIDTH * 0.5f * skyZoomKx;
                skyZoomAy = SCREEN_HEIGHT * 0.5f * skyZoomKy;
                skyZoomAnchorSet = true;
                skyZoomPadAnchor = true;
            }
            const float rate = std::log(1.0f + skyMapZoomStep * 0.01f) * skyMapZoomPadSpeed;
            skyZoomTarget *= std::exp(dir * rate * dt);
            if (!(skyZoomTarget == skyZoomTarget)) skyZoomTarget = skyMapZoomMax;
            skyZoomTarget = (std::min)(skyMapZoomMax, (std::max)(skyMapZoomMin, skyZoomTarget));
        }
        // Ease toward the target (frame-rate independent), or jump there.
        if (skyZoomValue != skyZoomTarget) {
            if (skyMapZoomSmooth) {
                skyZoomValue += (skyZoomTarget - skyZoomValue) * (1.0f - std::exp(-skyMapZoomSmoothSpeed * dt));
                if (std::fabs(skyZoomTarget - skyZoomValue) < skyZoomTarget * 5e-4f) skyZoomValue = skyZoomTarget;
            } else {
                skyZoomValue = skyZoomTarget;
            }
        }
        menu->m_fMapZoom = skyZoomValue;

        const bool animating = skyZoomValue != oldZoom;
        // While the player scrolls, the game's own move is the reference; otherwise ours.
        const float refX = nav ? natBaseX : skyZoomPrevBaseX;
        const float refY = nav ? natBaseY : skyZoomPrevBaseY;
        bool rejected = false;
        if (skyZoomPrevValid) {
            if (animating && skyZoomAnchorSet && oldZoom > 0.0f) {
                const float ratio = skyZoomValue / oldZoom;
                menu->m_fMapBaseX = skyZoomAx - (skyZoomAx - refX) * ratio;
                menu->m_fMapBaseY = skyZoomAy - (skyZoomAy - refY) * ratio;
            } else if (nativeMoved || (!nav && (skyMapLockPosition || skyZoomRejectFrames > 0))) {
                // Discard the game's own wheel shift and its position clamp.
                menu->m_fMapBaseX = skyZoomPrevBaseX;
                menu->m_fMapBaseY = skyZoomPrevBaseY;
                rejected = true;
            } else if (nav && !CPad::GetPad(0)->NewMouseControllerState.lmb) {
                // SKYUI_MAP_PAD_SCROLL: the game's scroll speed does not grow with zoom, so at high zoom
                // it crawls. Scale the game's own movement (stick / d-pad / arrows); mouse drag is excluded.
                const float padScroll = skyMapPadScrollSpeed * (std::max)(1.0f,
                    skyMapPadScrollRefZoom > 0.0f ? skyZoomValue / skyMapPadScrollRefZoom : 1.0f);
                // SKYUI_MAP_ZOOM_PAD_V5: at a map edge the game clamps the map back inside its bounds. That clamp
                // arrives here as a step AGAINST the direction being held; it used to be scaled up and drag the
                // map back. Only steps in the held direction are used.
                {
                    const CPad* sp = CPad::GetPad(0);
                    const int dirX = (sp->NewState.DPadRight || sp->NewState.LeftStickX > 24) ? 1 : ((sp->NewState.DPadLeft || sp->NewState.LeftStickX < -24) ? -1 : 0);
                    const int dirY = (sp->NewState.DPadDown || sp->NewState.LeftStickY > 24) ? 1 : ((sp->NewState.DPadUp || sp->NewState.LeftStickY < -24) ? -1 : 0);
                    static int lastDirX = 0, lastDirY = 0;
                    if (dirX != lastDirX) { skyScrollSignX = 0; lastDirX = dirX; }
                    if (dirY != lastDirY) { skyScrollSignY = 0; lastDirY = dirY; }
                }
                float stepX = natBaseX - skyZoomPrevBaseX;
                float stepY = natBaseY - skyZoomPrevBaseY;
                auto keepDirection = [](float& step, int& sign) {
                    if (step == 0.0f) return;
                    const int s = step > 0.0f ? 1 : -1;
                    if (sign == 0) sign = s;
                    else if (s != sign) step = 0.0f;
                };
                keepDirection(stepX, skyScrollSignX);
                keepDirection(stepY, skyScrollSignY);
                skyPadScrollPendX += stepX * padScroll;
                skyPadScrollPendY += stepY * padScroll;
                menu->m_fMapBaseX = skyZoomPrevBaseX;
                menu->m_fMapBaseY = skyZoomPrevBaseY;
            }
            // SKYUI_MAP_ZOOM_PAD_V4: glide the collected scroll in (keeps going briefly after you let go)
            if (!nav) skyScrollSignX = skyScrollSignY = 0;
            if (std::fabs(skyPadScrollPendX) > 0.001f || std::fabs(skyPadScrollPendY) > 0.001f) {
                const float glideK = skyMapPadScrollGlide > 0.0f ? 1.0f - std::exp(-skyMapPadScrollGlide * dt) : 1.0f;
                float gx = skyPadScrollPendX * glideK;
                float gy = skyPadScrollPendY * glideK;
                bool cutX = false, cutY = false;
                if (skyMapEdgeStop) {
                    // SKYUI_MAP_ZOOM_PAD_V5: the map reaches ~0.933 (x) / ~0.970 (y) of the zoom value either side
                    // of its centre (measured on screen); the screen is 853.333 x 448 map units. Stop scrolling when a
                    // map edge reaches the screen edge; a map smaller than the screen stays centred. A position that
                    // is already past an edge (after zooming) may only move back inward.
                    const float hx = 0.9329f * skyZoomValue;
                    const float hy = 0.9700f * skyZoomValue;
                    const float em = skyMapEdgeMargin;
                    const float loX = (2.0f * hx <= 853.333f) ? 426.667f : 853.333f - hx - em;
                    const float hiX = (2.0f * hx <= 853.333f) ? 426.667f : hx + em;
                    const float loY = (2.0f * hy <= 448.0f) ? 224.0f : 448.0f - hy - em;
                    const float hiY = (2.0f * hy <= 448.0f) ? 224.0f : hy + em;
                    auto limitAxis = [](float cur, float move, float lo, float hi) -> float {
                        const float next = cur + move;
                        if (next > hi) return cur > hi ? (std::min)(move, 0.0f) : hi - cur;
                        if (next < lo) return cur < lo ? (std::max)(move, 0.0f) : lo - cur;
                        return move;
                    };
                    const float ax = limitAxis(menu->m_fMapBaseX, gx, loX, hiX);
                    const float ay = limitAxis(menu->m_fMapBaseY, gy, loY, hiY);
                    cutX = (ax != gx);
                    cutY = (ay != gy);
                    gx = ax;
                    gy = ay;
                }
                menu->m_fMapBaseX += gx;
                menu->m_fMapBaseY += gy;
                skyPadScrollPendX = cutX ? 0.0f : skyPadScrollPendX - gx;
                skyPadScrollPendY = cutY ? 0.0f : skyPadScrollPendY - gy;
            }
            if (wheel || nativeMoved || animating) skyZoomRejectFrames = 24;
            else if (nav) skyZoomRejectFrames = 0;
            else if (skyZoomRejectFrames > 0) --skyZoomRejectFrames;
        }
        if (wheel || nativeMoved || skyZoomDbgTail > 0) {
            SkyZoomLog("F%d %s mouse=%d,%d | game: zoom=%.3f base=%.2f,%.2f | prevBase=%.2f,%.2f oldZoom=%.3f | anchor=%.2f,%.2f k=%.4f,%.4f | ours: zoom=%.3f target=%.3f base=%.2f,%.2f rej=%d nav=%d\n",
                skyZoomDbgFrame, wheelUp ? "WHEEL_UP" : (wheelDown ? "WHEEL_DOWN" : (nativeMoved ? "(game-moved)" : "(after)")),
                menu->m_nMousePosX, menu->m_nMousePosY,
                natZoom, natBaseX, natBaseY, skyZoomPrevBaseX, skyZoomPrevBaseY, oldZoom,
                skyZoomAx, skyZoomAy, skyZoomKx, skyZoomKy,
                skyZoomValue, skyZoomTarget, menu->m_fMapBaseX, menu->m_fMapBaseY, rejected ? 1 : 0, nav ? 1 : 0);
            skyZoomDbgTail = (wheel || nativeMoved) ? 3 : skyZoomDbgTail - 1;
        }
    }

    // Screen centre of the map's coordinate space (853.33 x 448 units).
    static constexpr float SKY_PROBE_CX = 426.667f;
    static constexpr float SKY_PROBE_CY = 224.0f;

    // SKYUI_MAP_ZOOM_PAD: run before the game's Process. Captures the trigger levels for SkyUI's own
    // zoom (L2 = in, R2 = out, same in both control layouts) and hides L2/R2 from the game's map
    // input, which would otherwise zoom and shift the map on its own.
    static inline void SkyPadZoomBeforeProcess(CMenuManager* menu) {
        // SKYUI_PERF_CLEANUP: runs every frame, gameplay included; outside the pause menu it costs
        // nothing (no pad reads, no system calls).
        skyPadZoomIn = skyPadZoomOut = 0.0f;
        if (!menu || !menu->m_bMenuActive) return;
        CPad* pad = CPad::GetPad(0);
        if (!pad) return;
        {   // which device was used last (own tracking; GInput's flag is only the fallback before any input)
            const auto& ps = pad->NewState;
            const auto& ms = pad->NewMouseControllerState;
            bool mouseAct = ms.lmb || ms.wheelUp || ms.wheelDown;
            static POINT lastCursor = {};
            static bool haveCursor = false;
            POINT cp = {};
            if (GetCursorPos(&cp)) {
                if (haveCursor && (std::abs(cp.x - lastCursor.x) > 1 || std::abs(cp.y - lastCursor.y) > 1)) mouseAct = true;
                lastCursor = cp;
                haveCursor = true;
            }
            const bool padAct = ps.DPadUp || ps.DPadDown || ps.DPadLeft || ps.DPadRight ||
                ps.LeftShoulder1 || ps.LeftShoulder2 || ps.RightShoulder1 || ps.RightShoulder2 ||
                ps.ButtonCross || ps.ButtonCircle || ps.ButtonSquare || ps.ButtonTriangle ||
                ps.Start || ps.Select ||
                std::abs(static_cast<int>(ps.LeftStickX)) > 24 || std::abs(static_cast<int>(ps.LeftStickY)) > 24;
            if (mouseAct) skyMapLastDevice = 2;
            else if (padAct) skyMapLastDevice = 1;
        }
        if (menu->m_nCurrentMenuPage != MENUPAGE_MAP) return;
        if (skyMapZoomPadSpeed <= 0.0f || !skyMapZoomEnabled || !skyMapZoomOwnInput) return;
        // SkyUI owns the map zoom: L2/R2 are always hidden from the game's own map zoom (it would also
        // nudge the map pointer). They zoom the map only when the page is ready (tab focus or inside).
        if ((currentInput == INPUT_STANDARD || currentInput == INPUT_TAB) && menuState == STATE_IDLE) {
            constexpr int kThreshold = 24;
            const int l2 = pad->NewState.LeftShoulder2;
            const int r2 = pad->NewState.RightShoulder2;
            if (l2 >= kThreshold && r2 < kThreshold) skyPadZoomIn = l2 / 255.0f;
            else if (r2 >= kThreshold && l2 < kThreshold) skyPadZoomOut = r2 / 255.0f;
        }
        pad->NewState.LeftShoulder2 = 0;
        pad->NewState.RightShoulder2 = 0;
    }

    // SKYUI_MAP_ZOOM_PAD_V4: true while the controller is the device in use. Own tracking (any pad
    // input vs any mouse movement/click/wheel); GInput's flag is only the fallback before any input.
    static inline bool SkyMapPadInUse() {
        return skyMapLastDevice == 1 || (skyMapLastDevice == 0 && HasPadInHands());
    }

    // SKYUI_MAP_ZOOM_UNHOOK_WSF (per frame): the Widescreen Fix hooks four places in the map code and
    // clamps m_fMapBaseX/Y there, which overrides SkyUI's cursor-anchored position. While the mouse
    // drives the map those hooks are replaced by the stock bytes. The moment the controller takes
    // over, or the map closes, the Widescreen Fix's own bytes are put back exactly as they were, so
    // its pointer/transform maths and the in-game radar stay intact.
    static inline void SkyApplyWsfMapHooks(bool wantUnhook) {
        struct Site { uintptr_t addr; uint8_t len; uint8_t stock[10]; };
        static const Site sites[] = {
            { 0x575246, 9,  { 0xD9, 0x47, 0x64, 0x8B, 0x2D, 0x48, 0x70, 0xC1, 0x00 } },
            { 0x573D24, 10, { 0xD9, 0x43, 0x64, 0x55, 0xD8, 0x0D, 0xA0, 0xF0, 0x85, 0x00 } },
            { 0x58337B, 6,  { 0xD9, 0x05, 0xB0, 0x67, 0xBA, 0x00 } },
            { 0x5834A1, 6,  { 0xD9, 0x05, 0xAC, 0x67, 0xBA, 0x00 } },
        };
        static uint8_t saved[4][10] = {};
        static bool haveSaved[4] = {};
        static int state = -1;                    // -1 undecided, 0 hooked, 1 unhooked
        const int want = wantUnhook ? 1 : 0;
        if (state == want) return;
        state = want;
        for (int i = 0; i < 4; ++i) {
            const Site& s = sites[i];
            uint8_t* p = reinterpret_cast<uint8_t*>(s.addr);
            const uint8_t* src = nullptr;
            const char* what = nullptr;
            if (want == 1) {
                if (std::memcmp(p, s.stock, s.len) == 0) what = "already stock";
                else if (p[0] == 0xE9) {
                    std::memcpy(saved[i], p, s.len);
                    haveSaved[i] = true;
                    src = s.stock;
                    what = "stock bytes written";
                } else what = "left alone (not a jump)";
            } else if (haveSaved[i]) {
                src = saved[i];
                what = "widescreen-fix bytes restored";
            } else {
                continue;
            }
            if (src) {
                DWORD old = 0;
                if (VirtualProtect(p, s.len, PAGE_EXECUTE_READWRITE, &old)) {
                    std::memcpy(p, src, s.len);
                    VirtualProtect(p, s.len, old, &old);
                    FlushInstructionCache(GetCurrentProcess(), p, s.len);
                } else {
                    what = "VirtualProtect failed";
                }
            }
            SkyZoomLog("wsf-hook %08X: %s\n", static_cast<unsigned>(s.addr), what);
        }
    }

    // Call before the game's CMenuManager::Process.
    static inline void SkyProbeBeforeProcess(CMenuManager* menu) {
        skyProbeActive = false;
        skyProbeResultValid = false;
        if (!skyMapZoomEnabled || !skyMapZoomOwnInput || !menu || !skyZoomOwned || !skyZoomPrevValid ||
            menu->m_nCurrentMenuPage != MENUPAGE_MAP ||
            currentInput != INPUT_STANDARD || menuState != STATE_IDLE)
            return;
        CPad* pad = CPad::GetPad(0);
        if (!pad) return;
        const bool up = pad->NewMouseControllerState.wheelUp != 0;
        const bool down = pad->NewMouseControllerState.wheelDown != 0;
        if (!up && !down) return;

        skyProbeSavedZoom = menu->m_fMapZoom;
        skyProbeSavedBaseX = menu->m_fMapBaseX;
        skyProbeSavedBaseY = menu->m_fMapBaseY;
        skyProbeZoomUsed = (std::min)(skyMapZoomMax, (std::max)(skyMapZoomMin, 600.0f));
        skyProbeDir = up ? 1 : -1;
        menu->m_fMapZoom = skyProbeZoomUsed;
        menu->m_fMapBaseX = SKY_PROBE_CX;
        menu->m_fMapBaseY = SKY_PROBE_CY;
        skyProbeActive = true;
    }

    // Call right after the game's CMenuManager::Process.
    static inline void SkyProbeAfterProcess(CMenuManager* menu) {
        if (!skyProbeActive || !menu) return;
        skyProbeActive = false;
        const float zg = menu->m_fMapZoom;
        const float bx = menu->m_fMapBaseX;
        const float by = menu->m_fMapBaseY;
        const float zp = skyProbeZoomUsed;
        // Always put the real state back, whatever the game did to the probe state.
        menu->m_fMapZoom = skyProbeSavedZoom;
        menu->m_fMapBaseX = skyProbeSavedBaseX;
        menu->m_fMapBaseY = skyProbeSavedBaseY;

        if (menu->m_nCurrentMenuPage != MENUPAGE_MAP || !(zg == zg) || zp <= 0.0f) return;
        const float rn = zg / zp;
        const bool signOk = skyProbeDir > 0 ? rn > 1.0f : rn < 1.0f;
        if (!signOk || std::fabs(rn - 1.0f) > 0.3f || std::fabs(rn - 1.0f) < 1e-4f) return;
        const float inv = 1.0f / (1.0f - rn);
        const float ax = (bx - rn * SKY_PROBE_CX) * inv;
        const float ay = (by - rn * SKY_PROBE_CY) * inv;
        // Must land on the visible map area, otherwise the probe was clamped: ignore it.
        if (!(ax == ax) || !(ay == ay) || ax < -50.0f || ax > 903.0f || ay < -50.0f || ay > 498.0f) return;
        skyProbeAx = ax;
        skyProbeAy = ay;
        skyProbeResultValid = true;
    }

    // SKYUI_MAP_ZOOM_NATIVE_LIMIT
    // With own_input = 0 the game does the wheel zoom itself (cursor anchor, steps,
    // position limits). Its extended range has no reliable top/bottom stop, so a step
    // can overshoot and the zoom, map position and grid lines blow up. After each game
    // step, if the zoom left [zoom_out_min, zoom_in_max], redo that same step so it
    // lands exactly on the limit, using the anchor implied by the game's own shift.
    static inline void SkyClampNativeZoom(CMenuManager* menu) {
        if (!skyMapZoomEnabled || skyMapZoomOwnInput || !menu ||
            menu->m_nCurrentMenuPage != MENUPAGE_MAP ||
            currentInput != INPUT_STANDARD || menuState != STATE_IDLE) {
            skyClampPrevValid = false;
            return;
        }
        float z = menu->m_fMapZoom;
        if (!(z == z) || z <= 0.0f)   // never let a bad value reach the renderer
            z = skyClampPrevValid ? skyClampPrevZoom : skyMapZoomMax;
        const float zc = (std::min)(skyMapZoomMax, (std::max)(skyMapZoomMin, z));
        if (zc != menu->m_fMapZoom) {
            if (skyClampPrevValid && skyClampPrevZoom > 0.0f) {
                const float rn = z / skyClampPrevZoom;
                const float ratio = zc / skyClampPrevZoom;
                if (std::fabs(rn - 1.0f) > 1e-4f) {
                    const float inv = 1.0f / (1.0f - rn);
                    const float ax = (menu->m_fMapBaseX - rn * skyClampPrevBaseX) * inv;
                    const float ay = (menu->m_fMapBaseY - rn * skyClampPrevBaseY) * inv;
                    menu->m_fMapBaseX = ax - (ax - skyClampPrevBaseX) * ratio;
                    menu->m_fMapBaseY = ay - (ay - skyClampPrevBaseY) * ratio;
                } else {
                    menu->m_fMapBaseX = skyClampPrevBaseX;
                    menu->m_fMapBaseY = skyClampPrevBaseY;
                }
            }
            menu->m_fMapZoom = zc;
        }
        skyClampPrevZoom = menu->m_fMapZoom;
        skyClampPrevBaseX = menu->m_fMapBaseX;
        skyClampPrevBaseY = menu->m_fMapBaseY;
        skyClampPrevValid = true;
    }

    // SKYUI_MAP_ZOOM_UNHOOK_WSF: INI unhook_wsf_map = 1. The Widescreen Fix hooks four places in the
    // map code and clamps m_fMapBaseX/Y there (map centred when narrower than the screen), which
    // overrides our cursor-anchored position on screen. Once, at the first map frame, put the stock
    // bytes back at those hook sites. A site is only restored if it currently starts with a JMP,
    // and every result goes to the zoom log.
    static inline void SkyUnhookWsfMapClamp() {
        static bool done = false;
        if (done || !skyMapZoomUnhookWsf) return;
        done = true;
        struct Site { uintptr_t addr; uint8_t len; uint8_t stock[10]; };
        static const Site sites[] = {
            { 0x575246, 9,  { 0xD9, 0x47, 0x64, 0x8B, 0x2D, 0x48, 0x70, 0xC1, 0x00 } },
            { 0x573D24, 10, { 0xD9, 0x43, 0x64, 0x55, 0xD8, 0x0D, 0xA0, 0xF0, 0x85, 0x00 } },
            { 0x58337B, 6,  { 0xD9, 0x05, 0xB0, 0x67, 0xBA, 0x00 } },
            { 0x5834A1, 6,  { 0xD9, 0x05, 0xAC, 0x67, 0xBA, 0x00 } },
        };
        for (const Site& s : sites) {
            uint8_t* p = reinterpret_cast<uint8_t*>(s.addr);
            const char* result = "left alone (not a jump)";
            if (std::memcmp(p, s.stock, s.len) == 0) {
                result = "already stock";
            } else if (p[0] == 0xE9) {
                DWORD old = 0;
                if (VirtualProtect(p, s.len, PAGE_EXECUTE_READWRITE, &old)) {
                    std::memcpy(p, s.stock, s.len);
                    VirtualProtect(p, s.len, old, &old);
                    FlushInstructionCache(GetCurrentProcess(), p, s.len);
                    result = "restored to stock";
                } else {
                    result = "VirtualProtect failed";
                }
            }
            SkyZoomLog("unhook %08X: %s\n", static_cast<unsigned>(s.addr), result);
        }
    }

    // SKYUI_MAP_ZOOM_RADAR_PROBE: INI dump_code = 1 writes <ini>.mapcode.bin once: the live bytes
    // of the game's map routines (with every other mod's patches), for offline disassembly.
    // File layout, repeated per range: uint32 start, uint32 size, then the bytes.
    static inline void SkyDumpMapCode() {
        static bool done = false;
        if (done || !skyMapZoomDumpCode) return;
        done = true;
        struct Range { uint32_t start, size; };
        static const Range ranges[] = {
            { 0x575100, 0x1000 },   // map print routine
            { 0x57B750, 0x500 },    // menu draw (saves/restores zoom + position around it)
            { 0x573D00, 0x300 },
            { 0x5773D0, 0x400 },
            { 0x583300, 0x600 }     // radar transform helpers
        };
        std::ofstream f(skyMenuOptions.path + ".mapcode.bin", std::ios::binary);
        if (!f) return;
        for (const Range& r : ranges) {
            f.write(reinterpret_cast<const char*>(&r), sizeof(r));
            f.write(reinterpret_cast<const char*>(static_cast<uintptr_t>(r.start)), r.size);
        }
    }

    // Called right after the native map draw: remember where the map ended up.
    static inline void SkyRecordMapBase(CMenuManager* menu) {
        if (!skyZoomOwned || !menu) return;
        SkyDumpMapCode(); // SKYUI_MAP_ZOOM_RADAR_PROBE
        // (Widescreen Fix map hooks are switched per frame in SkyApplyWsfMapHooks)
        if (skyZoomDbgTail > 0)
            SkyZoomLog("F%d post-draw: zoom=%.3f base=%.2f,%.2f | radar scale=%.3f origin=%.2f,%.2f\n", skyZoomDbgFrame,
                menu->m_fMapZoom, menu->m_fMapBaseX, menu->m_fMapBaseY,
                *reinterpret_cast<const float*>(0xBA67AC), *reinterpret_cast<const float*>(0xBA67B0),
                *reinterpret_cast<const float*>(0xBA67B4));
        skyZoomPrevBaseX = menu->m_fMapBaseX;
        skyZoomPrevBaseY = menu->m_fMapBaseY;
        skyZoomPrevValid = true;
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
        // SKYUI_V254_ADVANCED_BACK_TO_DISPLAY
        // OG mode only: Advanced Settings belongs to Display, not the tab bar.
        if (skyOgTab && currentInput == INPUT_STANDARD &&
            _this->m_nCurrentMenuPage == MENUPAGE_DISPLAY_ADVANCED) {
            _this->SwitchToNewScreen(MENUPAGE_DISPLAY_SETTINGS);
            _this->m_nCurrentMenuEntry = 0;
            _this->m_nHoverOption = 0;
            currentTab = TAB_DIS;
            currentInput = INPUT_STANDARD;
            previousMenuPage = MENUPAGE_DISPLAY_SETTINGS;
            previousMenuEntry = -1;
            justEnteredTab = true;
            if (playSound) {
                AudioEngine.ReportFrontendAudioEvent(FE_SOUND_BACK, 0.0f, 1.0f);
            }
            ClearInput();
            return;
        }
#endif
#ifdef GTASA
        // SKYUI_GALLERY_FULLVIEW2_V207_BACK
        // Full View 2 -> Full View 1; the next BACK goes to thumbnails.
        if (_this->m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            currentInput == INPUT_STANDARD && galleryFullView2 &&
            !cameraPreviewActive) {
            galleryFullView2 = false;
            galleryFullView = true;
            if (playSound)
                AudioEngine.ReportFrontendAudioEvent(FE_SOUND_BACK, 0.0f, 1.0f);
            ClearInput();
            return;
        }
#endif
        // SKYUI_GALLERY_NOGRID_BACK_V215
        // No-grid Full View 1 has no thumbnail level to return to.
        // Let the normal EscTab() path switch to SkyUI's tab menu.
        if (_this->m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            currentInput == INPUT_STANDARD && galleryFullView &&
            !galleryFullView2 && !skyMenuOptions.tileGallery &&
            !cameraPreviewActive) {
            galleryFullView = false;
            galleryFullView2 = false;
            // Fall through to the normal tab-menu exit; do not return here.
        }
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
            if (playSound)
                AudioEngine.ReportFrontendAudioEvent(FE_SOUND_BACK, 0.0f, 1.0f);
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

#ifdef GTASA
    // SKYUI_V232_START_ALL_ORDINARY_MENUS
    // Shared START handling for TAB and STANDARD input modes.
    // Never synthesize ESC or modify CPad state.
    static inline bool TryStartResume(CMenuManager* _this) {
        const CPad* pad = CPad::GetPad(0);
        const bool down = pad && pad->NewState.Start;

        const bool ready =
            menuActive &&
            _this->m_bMenuActive &&
            !_this->m_bGameNotLoaded &&
            !_this->m_bSaveMenuActive &&
            !saveMenuActive &&
            !SettingsActive() &&
            menuState == STATE_IDLE &&
            !_this->m_bStartUpFrontEndRequested &&
            !_this->m_bShutDownFrontEndRequested &&
            
            
            !saveTabInputBlockedFrame &&
            
            /* V233: ordinary Gallery views permitted */
            skyGInputPad &&
            SkyGInputIsConnected(skyGInputPad);

        if (!down && !startResumeArmed &&
            _this->m_bMenuActive &&
            !_this->m_bGameNotLoaded &&
            menuState == STATE_IDLE) {
            startResumeArmed = true;
        }

        const bool edge = down && !pad->OldState.Start;

        if (!startResumeArmed || !edge || !ready)
            return false;

        if (!StartResumeBridgeEnabled()) {
            return false;
        }

        startResumeArmed = false;
        ChangeState(STATE_CLOSING);
        return true;
    }
#endif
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
            lastTab = skyOgTab ? TAB_DIS : TAB_GRA;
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
                skyOgTab
                    ? static_cast<int32_t>(
                        std::min<size_t>(visibleTabs.size(), 4))
                    : ((visibleTabs.size() <= 5) ? 3 : 5);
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

        // SKYUI_V274_F7_ONLY: no Display mouse hotspot or controller Select shortcut.
        // FKeys[6] is F7 (zero-based F-key indexing).
        const bool ownToggle =
            pad->NewKeyState.FKeys[6] && !pad->OldKeyState.FKeys[6];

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
        if (key == "SK_GDEL") return SkyV284PhotoText("DELETE");
        if (key == "SK_GUD") return SkyV284PhotoText("MOVE");
        // SKYUI_CAMERA_PREVIEW_SPRITES_V1
        if (key == "SK_GSKB") return SkyV284PhotoText("SKIP BACK");
        if (key == "SK_GSKF") return SkyV284PhotoText("SKIP FORWARD");
        if (key == "SK_GSCR") return SkyV284PhotoText("SCROLL");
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
        // SKYUI_V233_CUSTOM_START_LIFECYCLE
        // Complete pending START shutdown before external page early returns.
        if (menuState == STATE_CLOSING) {
            skyNativeDeleteYesPressed = false;
            skyNativeDeleteScope = 0;
            galleryDeleteTargetPath.clear();

            cameraPreviewActive = false;
            cameraPreviewSaveSuccessActive = false;
            cameraPreviewPending = false;
            cameraPreviewStartupRequested = false;
            cameraPreviewOpenedFrontend = false;
            cameraPreviewPendingPath.clear();
            cameraSaveConfirmPath.clear();

            GalleryShutdown();
            scanGalleryPhotos = true;

            ChangeState(STATE_NONE);
            EscMenuCompletely(_this);
            return;
        }

        if (TryStartResume(_this)) {
            // Cancel any pending native deletion authorization immediately.
            skyNativeDeleteYesPressed = false;
            skyNativeDeleteScope = 0;
            galleryDeleteTargetPath.clear();
            return;
        }
#endif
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

            // SKYUI_V261_MODLOADER_ENTRY_SOUND
            AudioEngine.ReportFrontendAudioEvent(
                FE_SOUND_ENTER,
                0.0f,
                1.0f
            );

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
        // SKYUI_V319_HELPER_SLOT_REFRESH
        // The helper slots are filled at the start of Process(), but Back/Select can change
        // the page or gallery view later in the same frame, so the draw saw the OLD slots
        // with the NEW layout for one frame (the wrong helper flashing at the lower right).
        // The setup below is now a lambda that is re-run if that state changed.
        static uint32_t skyHelperSigAtSlots = 0;
        auto skyHelperSig = [&]() -> uint32_t {
            return (static_cast<uint32_t>(_this->m_nCurrentMenuPage) & 0xFFu) |
                   (static_cast<uint32_t>(currentInput) << 8) |
                   (galleryFullView ? (1u << 12) : 0u) |
                   (galleryFullView2 ? (1u << 13) : 0u) |
                   (galleryDeleteConfirmActive ? (1u << 14) : 0u) |
                   (cameraPreviewActive ? (1u << 15) : 0u) |
                   (numGalleryPhotos > 1 ? (1u << 16) : 0u);
        };
        auto skyApplyHelperSlots = [&](bool runGallery) {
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
                    if (runGallery) ProcessGallery(_this);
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
                    if (runGallery) ProcessGallery(_this);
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
                        skyMenuOptions.galleryHelperEnabled && galleryShowSaveHelper &&
                        (!skyMenuOptions.tileGallery || galleryFullView)
                            ? "FE_HLPW" : std::string());
                }
                if (runGallery) ProcessGallery(_this);
            }
            else if (numGalleryPhotos <= 0) {
                SetHelpText(0, std::string());
            }
            break;
        }
        };
        skyApplyHelperSlots(true);
        skyHelperSigAtSlots = skyHelperSig();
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
#ifdef GTASA
        // SKYUI_V319_HELPER_SLOT_REFRESH
        if (skyHelperSig() != skyHelperSigAtSlots) {
            skyApplyHelperSlots(false);
            skyHelperSigAtSlots = skyHelperSig();
        }
#endif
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
            case MENUACTION_SKYUI_CONTROLLER_TYPE:
                str = controllerPlayStationButtons ? "PLAYSTATION" : "XBOX";
                break;
#endif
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
#ifdef GTASA
            case MENUACTION_SKYUI_CONTROLLER_TYPE:
                controllerPlayStationButtons = !controllerPlayStationButtons;
                SaveSettings();
                SetFocus();
                return 1;
#endif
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

#ifdef GTASA
    // SKYUI_V269_UNIFIED_FRAME_PHASE1
    // Central 16:9 layout reference: preserves native map projection.
    // SKYUI_V270_BOUNDED_CHROME
    // SKYUI_V271_ADAPTIVE_4X3_FRAME
    // SKYUI_V275_INITIAL_OG_SINGLE_ROW_Y421
    // SKYUI_V272_VERTICAL_MAP_ANCHORS
    // SKYUI_V273_BIG_MAP_TRUE_CENTER
    // 16:9 reference, 4:3 responsive minimum. Native game rendering unchanged.
    struct SkyV267Frame { float left, top, width, height; };
    static inline SkyV267Frame GetSkyV267Frame() {
        const float sw = static_cast<float>(SCREEN_WIDTH);
        const float sh = static_cast<float>(SCREEN_HEIGHT);
        if (sw <= 0.0f || sh <= 0.0f)
            return { 0.0f, 0.0f, sw, sh };

        constexpr float minAspect = 4.0f / 3.0f;
        constexpr float maxAspect = 16.0f / 9.0f;
        const float actualAspect = sw / sh;
        const float layoutAspect = std::max(minAspect, std::min(maxAspect, actualAspect));

        // Inscribe the bounded layout into the actual window; never crop it.
        const float frameW = std::min(sw, sh * layoutAspect);
        const float frameH = frameW / layoutAspect;
        return {
            (sw - frameW) * 0.5f,
            (sh - frameH) * 0.5f,
            frameW,
            frameH
        };
    }
static inline float SkyV267X(float x) {
        const auto f = GetSkyV267Frame();
        return f.left + (x / 640.0f) * f.width;
    }
    static inline float SkyV267Y(float y) {
        const auto f = GetSkyV267Frame();
        return f.top + (y / 448.0f) * f.height;
    }
    static inline float SkyV267Right(float margin) {
        return SkyV267X(640.0f - margin);
    }
    static inline float SkyV270SizeX(float amount) {
        return amount * GetSkyV267Frame().width / 640.0f;
    }
    static inline float SkyV270SizeY(float amount) {
        return amount * GetSkyV267Frame().height / 448.0f;
    }
    // SKYUI_ULTRAWIDE_HELPER_FIX
    // Same as ScaleX(), but capped to the 16:9 layout frame. Identical to ScaleX()
    // at 16:9 and narrower; on ultrawide it stops X growing while Y does not, so
    // helper text/gaps keep their proportions instead of stretching.
    static inline float SkyHelperScaleX(float amount) {
        const float sw = static_cast<float>(SCREEN_WIDTH);
        if (sw <= 0.0f) return ScaleX(amount);
        return ScaleX(amount) * GetSkyV267Frame().width / sw;
    }
#endif
    static inline void DrawHeader(CMenuManager* _this) {
        if (SettingsActive())
            return;
#ifdef GTASA
        // V293: hide the gallery title on Full View 2 only.
        if (_this && _this->m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            galleryFullView && galleryFullView2 && !cameraPreviewActive)
            return;
#endif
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
        CFont::PrintString(ScaleX(26.0f + GetMenuOffsetX()), ScaleY(18.0f), UpperCase(SkyV284PhotoText(textLoader.Get(tabs.at(currentTab).str))));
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
            CFont::PrintString(SCREEN_WIDTH - ScaleX(44.0f + GetMenuOffsetX()), ScaleY(DEFAULT_SCREEN_HEIGHT - 74.0f), UpperCase(SkyV284PhotoText(textLoader.Get(tabs.at(currentTab).str))));
        }
        else {
            CFont::SetScale(ScaleX(0.8f), ScaleY(1.2f));
            CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 44.0f + GetMenuOffsetX()), ScaleY(DEFAULT_SCREEN_HEIGHT - 74.0f), UpperCase(SkyV284PhotoText(textLoader.Get(tabs.at(currentTab).str))));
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
            CFont::SetScale(ScaleY(skyMenuOptions.headerLayout.scaleX * SkyUILayout::Config().headerScaleX),
                            ScaleY(skyMenuOptions.headerLayout.scaleY * SkyUILayout::Config().headerScaleY));
            const float headerX =
#ifdef GTASA
                SkyV267X(skyMenuOptions.headerLayout.positionX + SkyUILayout::Config().headerX);
#else
                ScaleX(skyMenuOptions.headerLayout.positionX);
#endif
            const float headerY =
#ifdef GTASA
                SkyV267Y(skyMenuOptions.headerLayout.positionY + SkyUILayout::Config().headerY);
#else
                ScaleY(skyMenuOptions.headerLayout.positionY);
#endif
            // SKYUI_GALLERY_V57_HEADER: only the redefine page gets its own heading.
            // Gallery stays Gallery; Delete Photo remains inside its confirmation.
            const plugin::char_t* headerText =
                (IsNativeDeletePage(_this) || IsNativeCameraSuccessPage(_this) || IsNativePhotoRemovedPage(_this))
                    ? NativeDeletePageText("FEP_QUI")
                    : (_this->m_nCurrentMenuPage == MENUPAGE_REDEFINE_CONTROLS
                        ? "Redefine Controls"
                        : SkyV284PhotoText(textLoader.Get(aScreens[_this->m_nCurrentMenuPage].m_ScreenName)));

            // SKYUI_V25_HEADER_RENDER
            const auto& cfg = skyMenuOptions.headerLayout;
            const float thickness = cfg.outlineThickness;
            const float spacing = ScaleX(cfg.letterSpacing + SkyUILayout::Config().headerLetterSpacing);

            auto printHeader = [&](float x, float y) {
                if (spacing == 0.0f && cfg.wordSpacing * SkyUILayout::Config().headerWordSpacing == 1.0f) {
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
                    x += ScaleY(12.0f * cfg.wordSpacing * SkyUILayout::Config().headerWordSpacing);
                    if (p[1] != 0)
                        x += ScaleX(cfg.letterSpacing + SkyUILayout::Config().headerLetterSpacing);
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
            x + 2.0f + SkyHelperScaleX(layout.spriteOffsetX),
            y + ScaleY(layout.spriteOffsetY),
            width,
            height,
            CRGBA(255, 255, 255, GetAlpha(255)));
    }
    // SKYUI_V312_GLOBAL_HELPER_TEXT_GAP
    // ONE source of truth for the visible gap between a helper button sprite and
    // its string. Every renderer that draws a button next to text must use these:
    //   DrawPcHelpPrompt, DrawControllerHelpPrompt,
    //   DrawCameraSaveConfirm (YES/NO), DrawCameraSaveSuccess (SELECT).
    // Do not read spriteTextGap anywhere else.
    // Value = main-menu BACK helper's configured spriteTextGap.
    static inline float SkyHelperVisibleTextGap() {
        return SkyHelperScaleX(skyMenuOptions.PromptLayout(false).spriteTextGap);
    }
    // For sprites drawn through DrawSkyHelperSprite(), which shifts the sprite by
    // +2px and layout.spriteOffsetX. The string start carries the same shift, so
    // the visible gap is identical for every layout (normal, Big Map, ModLoader).
    static inline float SkyHelperTextStartGap(const SkyMenuOptions::HelperPromptLayout& layout) {
        return SkyHelperVisibleTextGap() + 2.0f + SkyHelperScaleX(layout.spriteOffsetX);
    }
    // SKYUI_V313_HELPER_LABEL_LEAD_PAD
    // GTA's native helper captions (BACK, SELECT, navigation MOVE ...) keep a leading
    // space once their ~control~ codes are stripped, so they sit one space further from
    // the button than SkyUI-owned captions (DELETE, MOVE, SKIP BACK, SCROLL, SAVE CAMERA
    // PHOTOS ...). Give captions that lack that space the same pad so every helper
    // matches. Call after the label's font style/scale is set (space is measured there).
    // If the pattern is still off, tune the number of spaces below.
    static constexpr float SKY_HELPER_LABEL_LEAD_SPACES = 1.0f;
    // Used only if the engine reports no width for a lone space (virtual 640x448 units).
    static constexpr float SKY_HELPER_LABEL_SPACE_FALLBACK = 4.0f;
    static inline float SkyHelperLabelLeadPad(const char* label) {
        if (!label || *label == ' ') return 0.0f;
        float space = CFont::GetStringWidth(" ", true);
        if (space < 0.5f) space = ScaleX(SKY_HELPER_LABEL_SPACE_FALLBACK);
        return space * SKY_HELPER_LABEL_LEAD_SPACES;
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
        bool orientRight, bool centerGroup = false, float helperScale = 1.0f, float textScaleX = 1.0f, float textScaleY = 1.0f) {
        // SKYUI_V302_GALLERY_TILE_SAVE_GUARD
        // Keep photo-save helper on full views; suppress in tile grid.
        if (key == "FE_HLPW" &&
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            skyMenuOptions.tileGallery && !galleryFullView) return false;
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
            label = SkyV284PhotoText("MOVE");
        }
        else if (key == "SK_GSKB") {
            sprites = cameraSkipBackSprites;
            spriteCount = 1;
            label = SkyV284PhotoText("SKIP BACK");
        }
        else if (key == "SK_GSKF") {
            sprites = cameraSkipForwardSprites;
            spriteCount = 1;
            label = SkyV284PhotoText("SKIP FORWARD");
        }
        else if (key == "SK_GSCR") {
            sprites = horizontalSprites;
            spriteCount = 2;
            label = SkyV284PhotoText("SCROLL");
        }
        else if (key == "SK_GDEL") {
            sprites = galleryDeleteKey;
            spriteCount = 1;
            label = SkyV284PhotoText("DELETE");
        }
        else if (key == "SK_GUD") {
            sprites = verticalMoveSprites;
            spriteCount = 2;
            label = SkyV284PhotoText("MOVE");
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
            (FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP && currentInput == INPUT_STANDARD)
                ? skyMenuOptions.bigMapHelperLayout
                : skyMenuOptions.PromptLayout(key == "SK_MODL");
        const bool mapUiProportional =
            (FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP && currentInput == INPUT_STANDARD); // SKYUI_V257_MAP_UI_PROPORTIONS
        const float iconWidth = SkyV270SizeY(SKY_HELPER_SPRITE_SIZE) * layout.spriteScaleX * helperScale;
        const float iconHeight = SkyV270SizeY(SKY_HELPER_SPRITE_SIZE) * layout.spriteScaleY * helperScale;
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

        const float iconGap = (mapUiProportional ? ScaleY(layout.spriteGap +
            ((mapScrollHelp || pcFourDirectionHelp) ? 2.0f : 0.0f)) : SkyHelperScaleX(layout.spriteGap + ((mapScrollHelp || pcFourDirectionHelp) ? 2.0f : 0.0f)));
        // SKYUI_GALLERY_MOVE_TEXT_GAP_V55: visual gap between navigation icons and MOVE.
        const bool galleryMoveHelp =
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            (key == "FE_HLPF" || key == "SK_GUD" ||
             key == "SK_GDEL" ||
             key == "FE_HLPG" || key == "FE_HLPI");
                // SKYUI_V311_GLOBAL_BACK_REFERENCE_GAP
        // Same global gap as every other helper (see SkyHelperTextStartGap).
        float textGap = SkyHelperTextStartGap(layout);
        CFont::SetScaleForCurrentlanguage(
            (mapUiProportional ? SkyV270SizeY((layout.textScaleX * skyMenuOptions.helpScale * helperScale * textScaleX)) : SkyHelperScaleX((layout.textScaleX * skyMenuOptions.helpScale * helperScale * textScaleX))),
            SkyV270SizeY((layout.textScaleY * skyMenuOptions.helpScale * helperScale * textScaleY)));
        const bool galleryTopSaveLabel =
            key == "FE_HLPW" &&
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY;
        if (galleryTopSaveLabel) {
            CFont::SetFontStyle(FONT_MENU);
            CFont::SetScaleForCurrentlanguage(
                ScaleX(galleryTopTextScaleX * helperScale * textScaleX), ScaleY(galleryTopTextScaleY * helperScale * textScaleY));
        }


        CFont::SetColor(galleryTopSaveLabel
            ? CRGBA(galleryTopTextR, galleryTopTextG, galleryTopTextB, GetAlpha(255))
            : CRGBA(150, 150, 150, GetAlpha(255)));
        textGap += SkyHelperLabelLeadPad(label);
        const float labelWidth = CFont::GetStringWidth(label, true);

        const float iconsWidth =
            (iconWidth * spriteCount) +
            (iconGap * (spriteCount > 0 ? spriteCount - 1 : 0));

        const float totalWidth =
            iconsWidth + textGap + labelWidth;

        float drawX = centerGroup ? anchorX - totalWidth * 0.5f : (orientRight ? anchorX - totalWidth : anchorX);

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
        bool orientRight, bool centerGroup = false, float helperScale = 1.0f, float textScaleX = 1.0f, float textScaleY = 1.0f) {
        // SKYUI_V302_GALLERY_TILE_SAVE_GUARD
        // Keep photo-save helper on full views; suppress in tile grid.
        if (key == "FE_HLPW" &&
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            skyMenuOptions.tileGallery && !galleryFullView) return false;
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
            standaloneHelperSprite = (controllerPlayStationButtons && skyPs3SelectAltSprite.m_pTexture)
                ? &skyPs3SelectAltSprite : &skyPs3SelectSprite; // V288: PS3/Xbox SELECT
            spriteCount = 1;
            label = SkyV284PhotoText("DELETE");
        }
        else if (key == "SK_GUD") {
            helperSprites = verticalMoveSprites;
            spriteCount = 2;
            label = SkyV284PhotoText("MOVE");
        }
        else if (key == "SK_GSKB") {
            helperSprites = cameraSkipBackSprites;
            spriteCount = 1;
            label = SkyV284PhotoText("SKIP BACK");
        }
        else if (key == "SK_GSKF") {
            helperSprites = cameraSkipForwardSprites;
            spriteCount = 1;
            label = SkyV284PhotoText("SKIP FORWARD");
        }
        else if (key == "SK_GSCR") {
            static const int32_t galleryScrollSprite[] = { CTRBTN_DLR };
            helperSprites = galleryScrollSprite;
            spriteCount = 1;
            label = SkyV284PhotoText("SCROLL");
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

            standaloneHelperSprite = (controllerPlayStationButtons && skyPs3SelectAltSprite.m_pTexture)
                ? &skyPs3SelectAltSprite : &skyPs3SelectSprite; // V288: PS3/Xbox SELECT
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
            (FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP && currentInput == INPUT_STANDARD)
                ? skyMenuOptions.bigMapHelperLayout
                : skyMenuOptions.PromptLayout(key == "SK_MODL");
        const bool mapUiProportional =
            (FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP && currentInput == INPUT_STANDARD); // SKYUI_V257_MAP_UI_PROPORTIONS
        const float iconWidth = SkyV270SizeY(SKY_HELPER_SPRITE_SIZE) * promptLayout.spriteScaleX * helperScale;
        const float iconHeight = SkyV270SizeY(SKY_HELPER_SPRITE_SIZE) * promptLayout.spriteScaleY * helperScale;
        // SKYUI_MAP_SCROLL_GAPS_V591: only the Map SCROLL helper gets extra spacing.
        // The helper's totalWidth already accounts for both updated gaps.
        const bool mapScrollHelp =
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP &&
            (key == "FE_HLPO" || key == "FE_HLPF");
        const float iconGap = (mapUiProportional ? ScaleY(promptLayout.spriteGap +
            (mapScrollHelp ? 2.0f : 0.0f)) : SkyHelperScaleX(promptLayout.spriteGap + (mapScrollHelp ? 2.0f : 0.0f)));
        // Match the PC MOVE helper gap for both Xbox and PlayStation layouts.
        const bool galleryMoveHelp =
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY &&
            (key == "FE_HLPF" || key == "SK_GUD" ||
             key == "SK_GDEL" ||
             key == "FE_HLPG" || key == "FE_HLPI");
                // SKYUI_V311_GLOBAL_BACK_REFERENCE_GAP
        // Same global gap as every other helper (see SkyHelperTextStartGap).
        float textGap = SkyHelperTextStartGap(promptLayout);
        CFont::SetScaleForCurrentlanguage(
            (mapUiProportional ? SkyV270SizeY((promptLayout.textScaleX * skyMenuOptions.helpScale * helperScale * textScaleX)) : SkyHelperScaleX((promptLayout.textScaleX * skyMenuOptions.helpScale * helperScale * textScaleX))),
            SkyV270SizeY((promptLayout.textScaleY * skyMenuOptions.helpScale * helperScale * textScaleY)));
        const bool galleryTopSaveLabel =
            key == "FE_HLPW" &&
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_GALLERY;
        if (galleryTopSaveLabel) {
            CFont::SetFontStyle(FONT_MENU);
            CFont::SetScaleForCurrentlanguage(
                ScaleX(galleryTopTextScaleX * helperScale * textScaleX), ScaleY(galleryTopTextScaleY * helperScale * textScaleY));
        }

        textGap += SkyHelperLabelLeadPad(label);
        const float labelWidth =
            CFont::GetStringWidth(label, true);

        const float iconsWidth =
            iconWidth * static_cast<float>(spriteCount) +
            iconGap * static_cast<float>(spriteCount - 1);

        const float totalWidth =
            iconsWidth +
            textGap +
            labelWidth;

        float drawX = centerGroup ? anchorX - totalWidth * 0.5f : (orientRight ? anchorX - totalWidth : anchorX);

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
        CFont::SetScale(ScaleY(0.35f * skyMenuOptions.helpScale), ScaleY(0.95f * skyMenuOptions.helpScale));
        CFont::SetScaleForCurrentlanguage(ScaleY(0.35f * skyMenuOptions.helpScale), ScaleY(0.95f * skyMenuOptions.helpScale));

        CFont::SetDropColor(CRGBA(0, 0, 0, GetAlpha(255)));
        CFont::SetColor(CRGBA(150, 150, 150, GetAlpha(255)));
        CFont::SetFontStyle(FONT_MENU);

        // PS2 reference: help flanks the centered tabs, rather than sitting below them.
        float startx = SkyV267X(32.0f);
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
                const float leftX = SkyV267X(skyMenuOptions.bigMapLeftX);
                const float centerX = SkyV267X(320.0f);
                const float rightX =
                    SkyV267Right(skyMenuOptions.bigMapRightMargin);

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

                x += column == 1 ? 0.0f : SkyV270SizeX(columnOffsetX);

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
                    ? SkyV267Right(skyMenuOptions.helperRightMargin) : SkyV267X(skyMenuOptions.helperLeftX);
                 // SKYUI_V306D_GLOBAL_ROW_SPACING
 const float globalRowGap =
     SkyUILayout::Pages()[SkyUILayout::MainMenuTabs].lineGap;

 y = ScaleY(
     skyMenuOptions.helperStartY +
     (spacing + globalRowGap) * helpRows[i]
 );
                // SKYUI_MODLOADER_PROMPT_RIGHT_V1
                // Move icon and label together.
                // Restrict this adjustment to GAME > MOD CONFIG.
                if (skyMenuOptions.modloaderPromptRight &&
                    _this->m_nCurrentMenuPage == MENUPAGE_NEW_GAME &&
                    it == "SK_MODL") {

                    orientRight = true;
                    x = SkyV267Right(skyMenuOptions.helperRightMargin);
                }
            }
            // SKYUI_V296_HELPER_SCALE_LINE_GAP: page-local scale and row spacing.
            float skyV296HelperScale = 1.0f;
            float skyV297TextScaleX = 1.0f;
            float skyV297TextScaleY = 1.0f;
            // SKYUI_V290_LAYOUT: symmetric outward/inward adjustment around screen center.
            // Positive spread: left moves left, right moves right; middle stays centered.
            {
                int layoutPage = SkyUILayout::IdentifyPage(
                    _this->m_nCurrentMenuPage == MENUPAGE_MODLOADER,
                    cameraPreviewActive,
                    _this->m_nCurrentMenuPage == MENUPAGE_GALLERY,
                    galleryFullView, galleryFullView2,
                    galleryDeleteConfirmActive, IsNativeDeletePage(_this));
                // SKYUI_V295_MAIN_MENU_HELPERS: independent main-tab prompt profile.
                // Only applies in the tab navigation state, not fullscreen map or
                // the six dedicated helper profiles. Input behavior is untouched.
                const bool dedicatedLayout = _this->m_nCurrentMenuPage == MENUPAGE_MODLOADER ||
                    cameraPreviewActive || _this->m_nCurrentMenuPage == MENUPAGE_GALLERY || IsNativeDeletePage(_this);
                const bool mainTabLayout = !dedicatedLayout && currentInput == INPUT_TAB;
                const bool activeLayout = dedicatedLayout || mainTabLayout;
                if (mainTabLayout) layoutPage = SkyUILayout::MainMenuTabs;
                const auto& cfg = SkyUILayout::Pages()[layoutPage];
                // V305: Only positions are shared. Keep the current page's
                // helper set, scale, text scale, and line gap unchanged.
                const auto& globalPositions = SkyUILayout::Pages()[SkyUILayout::MainMenuTabs];
                const bool independentThreeColumns =
                    (_this->m_nCurrentMenuPage == MENUPAGE_MAP && currentInput == INPUT_STANDARD) ||
                    (_this->m_nCurrentMenuPage == MENUPAGE_GALLERY && galleryFullView2 && currentInput == INPUT_STANDARD);
                if (activeLayout) {
                    skyV296HelperScale = cfg.scale;
                    skyV297TextScaleX = cfg.textScaleX;
                    skyV297TextScaleY = cfg.textScaleY;
                    // Preserve existing special Full View 2 row grouping.
                    const int row = (galleryFullView2 && _this->m_nCurrentMenuPage == MENUPAGE_GALLERY)
                        ? ((i == 1 || i == 3) ? 1 : 0)
                        : ((i == 2 || i == 3) ? 2 : ((i == 1 || i == 5) ? 1 : 0));
                    if (independentThreeColumns) {
    y += ScaleY(cfg.lineGap * static_cast<float>(row));
}
                }
                bool right = orientRight;
                bool middle = _this->m_nCurrentMenuPage == MENUPAGE_GALLERY && galleryFullView2 && (i == 2 || i == 3);
                if (!independentThreeColumns && it != "FE_HLPW") {
                    const float delta = middle ? 0.0f : (right ? globalPositions.spread : -globalPositions.spread);
                    x += SkyHelperScaleX(globalPositions.centerX + delta);
                    y += ScaleY(globalPositions.offsetY);
                }
            }
            // V298: three-column per-page INI controls (render-only).
            // Existing [HELPER_PROMPT] and built-in Gallery/Map anchors remain authoritative.
            if (_this->m_nCurrentMenuPage == MENUPAGE_MAP && currentInput == INPUT_STANDARD) {
                const int col = i < 2 ? 0 : (i < 4 ? 1 : 2);
                const auto& c = SkyUILayout::Config().bigMapColumns[col];
                x += SkyHelperScaleX(c.x); y += ScaleY(c.y + (i % 2) * c.lineGap);
                skyV297TextScaleX *= c.textScaleX;
                skyV297TextScaleY *= c.textScaleY;
            } else if (_this->m_nCurrentMenuPage == MENUPAGE_GALLERY && galleryFullView2 && currentInput == INPUT_STANDARD) {
                const int col = i < 2 ? 0 : (i < 4 ? 1 : 2);
                const auto& c = SkyUILayout::Config().fullView2Columns[col];
                x += ScaleX(c.x); y += ScaleY(c.y + (i % 2) * c.lineGap);
                skyV297TextScaleX *= c.textScaleX;
                skyV297TextScaleY *= c.textScaleY;
            }
            // Offset the complete sprite + string group together.
            const auto& promptLayout =
                (_this->m_nCurrentMenuPage == MENUPAGE_MAP && currentInput == INPUT_STANDARD)
                    ? skyMenuOptions.bigMapHelperLayout
                    : skyMenuOptions.PromptLayout(it == "SK_MODL");
            // V300c: independent main-menu L1 MOD CONFIG layout.
            // Preserve calibrated [MOD_CONFIG_PROMPT] base positions/scales.
            if (it == "SK_MODL" && _this->m_nCurrentMenuPage == MENUPAGE_NEW_GAME) {
                const auto& modConfig = SkyUILayout::Config().mainModConfig;
                x += SkyHelperScaleX(modConfig.centerX);
                y += ScaleY(modConfig.offsetY);
                skyV296HelperScale *= modConfig.scale;
                skyV297TextScaleX *= modConfig.textScaleX;
                skyV297TextScaleY *= modConfig.textScaleY;
            }
            // SKYUI_CONTROLS_HELPER_STAGE1_V1: group offsets, not other menus.
            if (_this->m_nCurrentMenuPage == MENUPAGE_KEYBOARD_CONTROLS &&
                currentInput == INPUT_STANDARD) {
                const bool rightColumn = i >= 3;
                x += SkyHelperScaleX(rightColumn ? skyMenuOptions.controlsHelperRightOffsetX
                                        : skyMenuOptions.controlsHelperLeftOffsetX);
                y += ScaleY(rightColumn ? skyMenuOptions.controlsHelperRightOffsetY
                                        : skyMenuOptions.controlsHelperLeftOffsetY);
                if (i == 1)
                    y += ScaleY(skyMenuOptions.controlsHelperRowSpacing - skyMenuOptions.helperRowSpacing);
            }
            if (!(_this->m_nCurrentMenuPage == MENUPAGE_MAP && currentInput == INPUT_STANDARD && (i == 2 || i == 3))) x += SkyV270SizeX(promptLayout.offsetX);
            y += SkyV270SizeY(promptLayout.offsetY);
            // SKYUI_V272: map X is already centered by its shared frame anchors.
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
                const bool skyV273Center = _this->m_nCurrentMenuPage == MENUPAGE_MAP && currentInput == INPUT_STANDARD && (i == 2 || i == 3);


                const bool promptDrawn =
                    controllerMode
                        ? (
                            ShouldDrawControllerHelpPrompt(it, true)
                                ? DrawControllerHelpPrompt(
                                    it,
                                    x,
                                    y,
                                    orientRight, skyV273Center, skyV296HelperScale,
                                    skyV297TextScaleX, skyV297TextScaleY)
                                : false
                        )
                        : DrawPcHelpPrompt(
                            it,
                            x,
                            y,
                            orientRight, skyV273Center, skyV296HelperScale,
                                    skyV297TextScaleX, skyV297TextScaleY);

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
                CFont::SetScaleForCurrentlanguage(ScaleY((promptLayout.textScaleX * skyMenuOptions.helpScale * skyV296HelperScale * skyV297TextScaleX)), ScaleY((promptLayout.textScaleY * skyMenuOptions.helpScale * skyV296HelperScale * skyV297TextScaleY)));
                const float columnWidth = ScaleX(110.0f);
                const float naturalWidth = CFont::GetStringWidth(str, true);
                if (_this->m_nCurrentMenuPage != MENUPAGE_MAP && naturalWidth > columnWidth) CFont::SetScaleForCurrentlanguage(
                        ScaleY((promptLayout.textScaleX * skyMenuOptions.helpScale * skyV296HelperScale * skyV297TextScaleX)) * columnWidth / naturalWidth, ScaleY((promptLayout.textScaleY * skyMenuOptions.helpScale * skyV296HelperScale * skyV297TextScaleY)));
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
            // SKYUI_V274_F7_ONLY: F7 is the only settings-panel shortcut.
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
        // V276: Reserve room above the diagram for the fourth settings row.
        float y = ScaleY(292.0f);
        float halfw = ScaleX(104.0f);
        float halfh = ScaleY(100.0f);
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
        // V278: Artwork follows Controller Pad choice immediately.
        CSprite2d& diagram = controllerPlayStationButtons
            ? skyPs3ControllerSprite : skyXboxControllerSprite;
        if (skyFrontendTxdAvailable && diagram.m_pTexture)
            diagram.Draw(CRect(x - halfw, y - halfh, x + halfw, y + halfh), col);
        else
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
#ifdef GTASA
        if (skyOgTab && tab == TAB_GRA) return false;
#endif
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

    static inline float GetSkyTabTrackedWidth(const plugin::char_t* str, float letterSpacing = 0.0f) {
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
            width += ScaleX(letterSpacing - SKY_TAB_TRACKING * skyMenuOptions.tabScale) *
                     static_cast<float>(glyphCount - 1);

        return width;
    }

    // SKYUI_TAB_LAYOUT
    static inline void SkyLoadTabLayout() {
        if (skyMenuOptions.path.empty()) return;
        const char* ini = skyMenuOptions.path.c_str();
        auto rd = [&](const std::string& key, float def, float lo, float hi) -> float {
            char buf[64] = {};
            GetPrivateProfileStringA("TAB_LAYOUT", key.c_str(), "", buf, sizeof(buf), ini);
            if (!buf[0]) return def;
            const float v = static_cast<float>(std::atof(buf));
            return (std::min)(hi, (std::max)(lo, v));
        };
        auto load = [&](SkyTabCfg& c, const std::string& prefix) {
            c.scaleX = rd(prefix + "scale_x", 1.0f, 0.1f, 5.0f);
            c.scaleY = rd(prefix + "scale_y", 1.0f, 0.1f, 5.0f);
            c.offX = rd(prefix + "offset_x", 0.0f, -640.0f, 640.0f);
            c.offY = rd(prefix + "offset_y", 0.0f, -448.0f, 448.0f);
            c.spacing = rd(prefix + "letter_spacing", 0.0f, -10.0f, 20.0f);
        };
        load(skyTabAll, "");
        skyTabRowGapExtra = rd("row_gap", 0.0f, -100.0f, 100.0f);
        static const char* names[9] = { "game", "brief", "map", "stats", "controller", "audio", "gallery", "display", "graphics" };
        for (int i = 0; i < 9; ++i) load(skyTabEach[i], std::string(names[i]) + "_");
    }

    // Effective settings of one tab: the all-tabs values combined with that tab's own.
    static inline SkyTabCfg SkyTabCfgFor(int32_t i) {
        SkyTabCfg c = skyTabAll;
        if (i >= 0 && i < 9) {
            const SkyTabCfg& e = skyTabEach[i];
            c.scaleX *= e.scaleX; c.scaleY *= e.scaleY;
            c.offX += e.offX; c.offY += e.offY; c.spacing += e.spacing;
        }
        return c;
    }

    // Width of a tab label with its own scale and letter spacing (restores the shared tab font scale).
    static inline float SkyTabWidthFor(int32_t i, const plugin::char_t* str) {
        const SkyTabCfg c = SkyTabCfgFor(i);
        const float bx = SkyV270SizeY(0.57f * skyMenuOptions.tabScale * SkyUILayout::TabScale() * SkyUILayout::NativeTabTextX());
        const float by = SkyV270SizeY(1.0f * skyMenuOptions.tabScale * SkyUILayout::TabScale() * SkyUILayout::NativeTabTextY());
        const bool scaled = (c.scaleX != 1.0f || c.scaleY != 1.0f);
        if (scaled) {
            CFont::SetScale(bx * c.scaleX, by * c.scaleY);
            CFont::SetScaleForCurrentlanguage(bx * c.scaleX, by * c.scaleY);
        }
        const float w = GetSkyTabTrackedWidth(str, SkyUILayout::TabLetterSpacing() + c.spacing);
        if (scaled) {
            CFont::SetScale(bx, by);
            CFont::SetScaleForCurrentlanguage(bx, by);
        }
        return w;
    }

    static inline void PrintSkyTabTracked(
        float x,
        float y,
        const plugin::char_t* str,
        float letterSpacing = 0.0f
    ) {
        if (!str)
            return;

        const float tracking =
            ScaleX(SKY_TAB_TRACKING * skyMenuOptions.tabScale - letterSpacing);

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
            const bool selectedTab = (currentTab == i) ||
                (skyOgTab && i == TAB_DIS &&
                 _this->m_nCurrentMenuPage == MENUPAGE_DISPLAY_ADVANCED);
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

            const float baseScaleX = SkyV270SizeY(0.57f * skyMenuOptions.tabScale * SkyUILayout::TabScale() * SkyUILayout::NativeTabTextX() * SkyTabCfgFor(i).scaleX); // SKYUI_V297 SKYUI_TAB_LAYOUT
            const float baseScaleY = SkyV270SizeY(1.0f * skyMenuOptions.tabScale * SkyUILayout::TabScale() * SkyUILayout::NativeTabTextY() * SkyTabCfgFor(i).scaleY);

            CFont::SetScale(
                baseScaleX * scaleFactorX,
                baseScaleY * scaleFactorY);

            CFont::SetScaleForCurrentlanguage(
                baseScaleX * scaleFactorX,
                baseScaleY * scaleFactorY);

            // Keep the tab centered inside its original hitbox.
            const float animatedX =
                x - strWidth * (scaleFactorX - 1.0f) * 0.5f;

            PrintSkyTabTracked(animatedX, y, str, SkyUILayout::TabLetterSpacing() + SkyTabCfgFor(i).spacing);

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

                // SKYUI_V268_UNIFIED_SCALE_PHASE1
        // Same aspect-preserving font proportions on ALL SA menu tabs.
        const float skyTabFontX = SkyV270SizeY(0.57f * skyMenuOptions.tabScale * SkyUILayout::TabScale() * SkyUILayout::NativeTabTextX());

        const float skyTabFontY =
            SkyV270SizeY(1.0f * skyMenuOptions.tabScale * SkyUILayout::TabScale() * SkyUILayout::NativeTabTextY());

        CFont::SetScale(skyTabFontX, skyTabFontY);
        CFont::SetScaleForCurrentlanguage(
            skyTabFontX, skyTabFontY);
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
            skyOgTab
                ? (saVisibleTabCount <= 4 ? saVisibleTabCount : 4)
                : ((saVisibleTabCount <= 5) ? 3 : 5); // SKYUI_V253_OG_PAUSE_ROWS

        auto GetSaRowWidth = [&](int32_t firstVisible, int32_t wantedCount) {
            float width = 0.0f;
            int32_t visibleIndex = 0;
            int32_t added = 0;

            for (uint32_t i = 0; i < tabs.size(); ++i) {
                if (!IsTabAvailable(_this, i))
                    continue;

                if (visibleIndex >= firstVisible && added < wantedCount) {
                    const plugin::char_t* str =
                        SkyV284PhotoText(textLoader.Get(tabs.at(i).str));

                    if (added > 0)
                        width += SkyV270SizeY(TABS_SPACING); // SKYUI_V268_UNIFORM_TAB_SPACING

                    width += SkyTabWidthFor(static_cast<int32_t>(i), str);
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
        float spacing = SkyV270SizeY(TABS_SPACING + SkyUILayout::TabGap()); // SKYUI_V290
        float y = ScaleY((skyOgTab && _this->m_bGameNotLoaded) ? 421.0f : 410.0f); // SKYUI_V255_INITIAL_TAB_Y
        y += ScaleY(SkyUILayout::TabY());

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
                y = ScaleY(432.0f + SkyUILayout::TabY() + SkyUILayout::TabRowGap() + skyTabRowGapExtra);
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
                SkyV284PhotoText(textLoader.Get(tabs.at(i).str));
#else
            const plugin::char_t* str =
                SkyV284PhotoText(textLoader.Get(tabs.at(i).str));
#endif
#if defined(GTA3) && !defined(LC01)
            CFont::SetScale(ScaleX(0.28f * skyMenuOptions.tabScale), ScaleY(0.54f * skyMenuOptions.tabScale));
            const float naturalWidth = CFont::GetStringWidth(str, false);
            const float availableWidth = ScaleX(58.0f);
            if (naturalWidth > availableWidth)
                CFont::SetScale(ScaleX(0.28f * skyMenuOptions.tabScale) * availableWidth / naturalWidth, ScaleY(0.54f * skyMenuOptions.tabScale));
#endif
#ifdef GTASA
            const float strWidth = SkyTabWidthFor(static_cast<int32_t>(i), str);
#else
            const float strWidth = CFont::GetStringWidth(str, false);
#endif
#ifdef GTASA
            DrawOneTab(_this, i, currentX + ScaleX(SkyUILayout::TabX() + SkyTabCfgFor(i).offX), y + ScaleY(SkyTabCfgFor(i).offY), str);
#else
            DrawOneTab(_this, i, currentX, y, str);
#endif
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
        strcpy(aScreens[MENUPAGE_DISPLAY_ADVANCED].m_ScreenName,
            skyOgTab ? "FEH_DIS" : "SK_GRA");
        if (skyOgTab) {
            aScreens[MENUPAGE_DISPLAY_ADVANCED].m_nPreviousPage = MENUPAGE_DISPLAY_SETTINGS;
        }
        aScreens[MENUPAGE_DISPLAY_ADVANCED].m_nParentEntry = 0;

        // SKYUI_V267_ASPECT_MENU_REMOVED
        // Keep the native Advanced Graphics entry order.

        strcpy(aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_EntryName, "SKLANG");
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nAction = MENUACTION_CHANGELANG;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nTargetMenu = MENUPAGE_NONE;
        // Language: normal left-hand Display list.
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nX = 0;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nY = 0;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nAlign = 1;

        // SKYUI_V250_OG_TAB: use the existing native Advanced Settings page.
        if (skyOgTab) {
            strcpy(aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_EntryName, "FEH_SEC"); // SKYUI_V251_OG_TAB_POLISH
            aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nAction = MENUACTION_CHANGEMENU;
            aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nTargetMenu = MENUPAGE_DISPLAY_ADVANCED;
            aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nX = 320;
            aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nY = 350;
            aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nAlign = 0;
            // SKYUI_V286_OG_ADVANCED_CENTER: centered only for OG_Tab=1.
        } else {
            aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_EntryName[0] = '\0';
            aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nAction = MENUACTION_NOTHING;
            aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nTargetMenu = MENUPAGE_NONE;
            aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nX = 0;
            aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nY = 0;
        }
        // Load Game uses the normal SkyUI BACK helper.
        // Disable the redundant native CANCEL menu entry.
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_EntryName[0] = '\0';
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nTargetMenu = MENUPAGE_NONE;
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nSaveSlot = 0;
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nAlign = 0;
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nX = 0;
        aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nY = 0;

        // SKYUI_V306C_HIDE_DELETE_CANCEL
        // BACK remains handled by SkyUI; do not remove the eight save slots.
        aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_EntryName[0] = '\0';
        aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_nTargetMenu = MENUPAGE_NONE;
        aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_nSaveSlot = 0;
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
#ifdef GTASA
        // V276: New fourth row, beneath Vibration.
        auto& controllerTypeEntry = aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[3];
        strcpy(controllerTypeEntry.m_EntryName, "FEC_RED");
        controllerTypeEntry.m_nAction = MENUACTION_SKYUI_CONTROLLER_TYPE;
        controllerTypeEntry.m_nTargetMenu = MENUPAGE_NONE;
        controllerTypeEntry.m_nSaveSlot = 11;
        controllerTypeEntry.pad = 0;
        controllerTypeEntry.m_nX = 40;
        controllerTypeEntry.m_nY = 162;
        controllerTypeEntry.m_nAlign = 1;

        // V278: Display Controller Pad first, followed by native settings.
        // Moving complete menu entries preserves their actions and hitboxes.
        const auto skyControllerPadEntry = aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[3];
        for (int i = 3; i > 0; --i)
            aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[i] =
                aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[i - 1];
        aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[0] = skyControllerPadEntry;
        for (int i = 0; i < 4; ++i) {
            auto& entry = aScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[i];
            entry.m_nX = 40;
            entry.m_nY = 90 + i * 24;
            entry.m_nAlign = 1;
        }
#endif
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
                skyPs3SelectAltSprite.SetTexture("ps3_select");
                // Names must match the internal TXD texture names.
                skyPs3ControllerSprite.SetTexture("ps3_controller");
                skyXboxControllerSprite.SetTexture("x360_controller");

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
#ifdef GTASA
        startResumeArmed = false;
#endif
        menuSettings.active = false; settingsNavigation.Reset();
        if (saveMenuActive)
            currentInput = INPUT_STANDARD;
        else
            currentInput = INPUT_TAB;

#if defined(GTAVC) || (defined(GTA3) && defined(LC01))
        if (!_this->m_bGameNotLoaded && !saveMenuActive)
            currentTab = TAB_MAP;
#elif GTASA
        // SKYUI_V219_RESTORE_MAP_TAB_ON_PAUSE_ENTRY
        // Native/GInput owns opening; SkyUI chooses the initial tab.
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

        if (run && _this->m_nCurrentMenuPage != GetTargetPage())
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
        galleryStatus = ec ? SkyV284PhotoText("Could not delete photograph") : removed ? SkyV284PhotoText("Photograph deleted") : SkyV284PhotoText("Photograph no longer exists");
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
        // SKYUI_GALLERY_AUDIO_V213: play one sound per accepted UI action.
        const auto gallerySound = [](int eventId) {
            AudioEngine.ReportFrontendAudioEvent(eventId, 0.0f, 1.0f);
        };
        // SKYUI_CAMERA_SAVE_CONFIRM_V19_INPUT
        if (cameraPreviewActive) {
            // SKYUI_CAMERA_SAVE_SUCCESS_V20_INPUT
            if (cameraPreviewSaveSuccessActive) {
                galleryConsumeNativeInputFrame = true;
                if (GetEnter()) {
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
                    galleryStatus = SkyV284PhotoText("Could not verify captured photograph");
                    return;
                }

                ec.clear();
                const bool removed =
                    std::filesystem::remove(target, ec);

                if (ec || !removed) {
                    galleryStatus = "Could not discard photograph";
                    return;
                }

                gallerySound(FE_SOUND_BACK); // SKYUI_V237_SAVE_PROMPT_ACTION_SOUNDS
            }
            else {
                gallerySound(FE_SOUND_ENTER); // SKYUI_V237_SAVE_PROMPT_ACTION_SOUNDS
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
                gallerySound(FE_SOUND_ENTER);
                _this->SwitchToNewScreen(skyNativeDeleteChoicePageId);
                _this->m_nCurrentMenuEntry = skyNativeDeleteNoRow;
                _this->m_nHoverOption = skyNativeDeleteNoRow;
                ClearInput();
                return;
            }
            gallerySound(FE_SOUND_ENTER);
            galleryDeleteConfirmActive = true;
            galleryDeleteChoiceYes = false;
            galleryDeleteTargetPath = galleryPhotos[currentGalleryPhoto].path;
            galleryConsumeNativeInputFrame = true;
            ClearInput();
            return;
        }

        // SKYUI_V233_BUMPERS_ONLY
// SKYUI_GALLERY_FULLVIEW2_V206_NAVIGATION
        if (galleryFullView2 && !cameraPreviewActive) {
            const int oldPhoto = currentGalleryPhoto;
            if (numGalleryPhotos > 1) {
                const bool skipBack =
                    (pad->NewKeyState.pgup && !pad->OldKeyState.pgup) ||
                    ((pad->NewState.LeftShoulder1 && !pad->OldState.LeftShoulder1) );
                const bool skipForward =
                    (pad->NewKeyState.pgdn && !pad->OldKeyState.pgdn) ||
                    ((pad->NewState.RightShoulder1 && !pad->OldState.RightShoulder1) );
                // SKYUI_GALLERY_SKIP_ENDPOINTS_V216: jump to boundary, never wrap.
                if (skipBack)
                    currentGalleryPhoto = 0;
                else if (skipForward)
                    currentGalleryPhoto = numGalleryPhotos - 1;
                else if (GetLeft())
                    currentGalleryPhoto = (currentGalleryPhoto + numGalleryPhotos - 1) % numGalleryPhotos;
                else if (GetRight())
                    currentGalleryPhoto = (currentGalleryPhoto + 1) % numGalleryPhotos;
            }
            if (currentGalleryPhoto != oldPhoto)
                gallerySound(FE_SOUND_SWITCH);
            return;
        }

        // SKYUI_CAMERA_PREVIEW_V14_NAVIGATION
        if (cameraPreviewActive) {
            galleryFullView = true;

            if (numGalleryPhotos > 1) {
                // SKYUI_GALLERY_SKIP_ENDPOINTS_V216: handle both control sets.
                const bool skipBack =
                    (pad->NewKeyState.pgup && !pad->OldKeyState.pgup) ||
                    (pad->NewState.LeftShoulder1 && !pad->OldState.LeftShoulder1) ;

                const bool skipForward =
                    (pad->NewKeyState.pgdn && !pad->OldKeyState.pgdn) ||
                    (pad->NewState.RightShoulder1 && !pad->OldState.RightShoulder1) ;

                if (skipBack) {
                    currentGalleryPhoto = 0;
                }
                else if (skipForward) {
                    currentGalleryPhoto = numGalleryPhotos - 1;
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

        // SKYUI_GALLERY_NO_GRID_FULLVIEW2_V214
        // Without tiles, the single-photo browser IS Full View 1.
        // Do not clear galleryFullView every frame: SELECT must be able
        // to advance to Full View 2, whose helpers/input run above.
        if (!skyMenuOptions.tileGallery) {
            galleryFullView = true;
            const int oldPhoto = currentGalleryPhoto;
            if (GetLeft())
                currentGalleryPhoto = (currentGalleryPhoto + numGalleryPhotos - 1) % numGalleryPhotos;
            else if (GetRight())
                currentGalleryPhoto = (currentGalleryPhoto + 1) % numGalleryPhotos;
            if (GetEnter()) {
                gallerySound(FE_SOUND_ENTER);
                galleryFullView2 = true;
                ClearInput();
                return;
            }
            if (currentGalleryPhoto != oldPhoto)
                gallerySound(FE_SOUND_SWITCH);
            return;
        }

        const int oldGalleryPhoto = currentGalleryPhoto;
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
                gallerySound(FE_SOUND_ENTER);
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
                gallerySound(FE_SOUND_ENTER);
                galleryFullView2 = true;
                ClearInput();
            }
        }
        if (currentGalleryPhoto != oldGalleryPhoto)
            gallerySound(FE_SOUND_SWITCH);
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
        if (!photo.texture) galleryStatus = SkyV284PhotoText("This photograph could not be loaded");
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
            SkyV284PhotoText("Are you sure you want to delete this photo?"));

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
        const float yesX = cx - ScaleX(265.0f + savePhotoHelperSpreadX) + ScaleX(savePhotoYesX);
        const float noX  = cx + ScaleX(225.0f + savePhotoHelperSpreadX) + ScaleX(savePhotoNoX);


        // Match the shared SkyUI helper renderer used by native confirmation pages.
        const auto& helperLayout = skyMenuOptions.PromptLayout(false);
        const float spriteW = ScaleY(SKY_HELPER_SPRITE_SIZE) * helperLayout.spriteScaleX;
        const float spriteH = ScaleY(SKY_HELPER_SPRITE_SIZE) * helperLayout.spriteScaleY;
        const float textOffset = spriteW + SkyHelperVisibleTextGap();
        // Match the vertical sprite baseline used by native SkyUI helpers.
        const float yesSpriteY = yesY + ScaleY(1.5f);
        const float noSpriteY = noY + ScaleY(1.5f);

        const CRGBA white(255, 255, 255, 255);
        const CRGBA questionColor(255, 255, 255, GetAlpha(255));
        const CRGBA actionColor(150, 150, 150, GetAlpha(255)); // SKYUI_V235_SAVE_PHOTO_HELPER_GREY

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
            SkyV284PhotoText("Do you wish to save this photograph?"));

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
            SkyV284PhotoText("YES"));

        CFont::PrintString(
            noX + textOffset,
            noY,
            SkyV284PhotoText("NO"));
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
        CFont::PrintString(ScaleX(38.0f), ScaleY(42.0f), SkyV284PhotoText("Gallery"));

        // Exactly the Delete Photo question's font, scale, outline and color.
        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.54f), ScaleY(0.92f));
        CFont::SetColor(inactiveColor);
        CFont::PrintString(ScaleX(38.0f), ScaleY(106.0f),
                           SkyV284PhotoText("Save Successful. Select OK to continue."));

        // Native selection arrow, not an A button sprite.
        const float rowY = ScaleY(284.0f);
        CFont::SetOrientation(ALIGN_CENTER);
        CFont::SetFontStyle(FONT_MENU);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.55f), ScaleY(1.05f));
        CFont::SetColor(activeColor);
        CFont::PrintString(cx, rowY, SkyV284PhotoText("OK"));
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
        CFont::PrintString(helperX + size + SkyHelperVisibleTextGap(), helperY, SkyV284PhotoText("SELECT"));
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
        // V293: Full View 2 shows the photograph, not the top status line.
        if (galleryShowStatus && !galleryStatus.empty() &&
            !(galleryFullView && galleryFullView2 && !cameraPreviewActive)) {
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
            const float photoCenterX = SCREEN_WIDTH * 0.5f + (galleryFullView2 ? ScaleX(SkyUILayout::FrameX()) : 0.0f);
            const float photoCenterY = ScaleY(252.0f + (galleryFullView2 ? SkyUILayout::FrameY() : 0.0f));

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

            const float frameScale = galleryFullView2 ? SkyUILayout::FrameScale() : 1.0f;
            const float frameWidth = imageWidth * scale * frameScale;
            const float frameHeight = imageHeight * scale * frameScale;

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

                // V292: independent photograph scale. The image remains centered.
                // Scale=1 fits the frame; values above 1 intentionally crop outside
                // the frame unless further clipping is implemented.
                const float imageScale = galleryFullView2 ? SkyUILayout::ImageScale() : 1.0f;
                const float innerW = std::max(1.0f, frameWidth - inset * 2.0f) * imageScale;
                const float innerH = std::max(1.0f, frameHeight - inset * 2.0f) * imageScale;
                CRect rect(
                    photoCenterX - innerW * 0.5f,
                    photoCenterY - innerH * 0.5f,
                    photoCenterX + innerW * 0.5f,
                    photoCenterY + innerH * 0.5f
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
#ifdef GTASA
        controllerPlayStationButtons = GetPrivateProfileIntA(
            "CONTROLLER", "ControllerType", controllerPlayStationButtons ? 1 : 0,
            skyMenuOptions.path.c_str()) == 1;
#endif

        // SKYUI_V250_OG_TAB: restart the game after changing this setting.
        skyOgTab = GetPrivateProfileIntA("Menu", "OG_Tab", 0,
            skyMenuOptions.path.c_str()) == 1;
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
#ifdef GTASA
        WritePrivateProfileStringA("CONTROLLER", "ControllerType",
            controllerPlayStationButtons ? "1" : "0", skyMenuOptions.path.c_str());
#endif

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
        CFont::SetScale(SkyV270SizeY(skyMenuOptions.modloaderHeaderLayout.scaleX * SkyUILayout::Config().headerScaleX),
                        SkyV270SizeY(skyMenuOptions.modloaderHeaderLayout.scaleY * SkyUILayout::Config().headerScaleY));

        // SKYUI_MODLOADER_HEADER_OUTLINE_V1
        // Match the normal SkyUI header outline and letter spacing.
        const auto& cfg = skyMenuOptions.modloaderHeaderLayout;

        const float headerX = SkyV267X(cfg.positionX + SkyUILayout::Config().headerX);
        const float headerY = SkyV267Y(cfg.positionY + SkyUILayout::Config().headerY);
        const float thickness = cfg.outlineThickness;
        const float headerLetterSpacing = ScaleX(cfg.letterSpacing + SkyUILayout::Config().headerLetterSpacing);

        const plugin::char_t* headerText = textLoader.Get("SK_MODC");

        auto printModLoaderHeader = [&](float x, float y) {
            if (headerLetterSpacing == 0.0f && cfg.wordSpacing * SkyUILayout::Config().headerWordSpacing == 1.0f) {
                CFont::PrintString(x, y, headerText);
                return;
            }

            for (const unsigned char* p =
                     reinterpret_cast<const unsigned char*>(headerText);
                 *p; ++p) {

                // SKYUI_GOTHIC_WORD_SPACING_V1
                // Advance explicitly for spaces in Gothic header tracking.
                if (*p == 0x20) {
                    x += ScaleY(12.0f * cfg.wordSpacing * SkyUILayout::Config().headerWordSpacing);
                    if (p[1] != 0)
                        x += ScaleX(cfg.letterSpacing + SkyUILayout::Config().headerLetterSpacing);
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
        // SKYUI_V260: keep initial frontend unchanged; mirror real tabs when loaded.
        modLoaderVisibleTabCount = 0;
        if (menu->m_bGameNotLoaded) {
            const int32_t initialTabs[] = {TAB_SAV, TAB_CON, TAB_AUD, TAB_DIS, TAB_GRA};
            const int32_t initialCount = skyOgTab ? 4 : 5;
            for (int32_t n = 0; n < initialCount; ++n)
                modLoaderVisibleTabIds[modLoaderVisibleTabCount++] = initialTabs[n];
        } else {
            for (uint32_t tab = 0; tab < tabs.size() && modLoaderVisibleTabCount < 9; ++tab) {
                if (IsTabAvailable(menu, tab))
                    modLoaderVisibleTabIds[modLoaderVisibleTabCount++] = static_cast<int32_t>(tab);
            }
        }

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
            SkyV270SizeY(0.57f * skyMenuOptions.tabScale * SkyUILayout::ModLoaderTabTextX()),
            SkyV270SizeY(1.0f * skyMenuOptions.tabScale * SkyUILayout::ModLoaderTabTextY())
        );

        float spacing = SkyV270SizeY(TABS_SPACING + SkyUILayout::ModTabGap());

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
                            modLoaderVisibleTabIds[first + i]
                        ), SkyUILayout::ModTabLetterSpacing()
                    );
                }

                return width;
            };

        const int32_t firstRowCount = menu->m_bGameNotLoaded
            ? (skyOgTab ? 4 : 3)
            : (skyOgTab ? 4 : 5);
        const int32_t secondRowCount = modLoaderVisibleTabCount - firstRowCount;

        const float firstRowWidth =
            GetModLoaderRowWidth(0, firstRowCount);

        const float secondRowWidth =
            GetModLoaderRowWidth(
                firstRowCount,
                secondRowCount
            );

        float x =
            (SCREEN_WIDTH - firstRowWidth) / 2.0f + ScaleX(SkyUILayout::ModTabX());

        float y = ScaleY(((skyOgTab && menu->m_bGameNotLoaded) ? 421.0f : 410.0f) + SkyUILayout::ModTabY());

        for (int32_t index = 0; index < modLoaderVisibleTabCount; ++index) {
            if (index == firstRowCount) {
                x =
                    (SCREEN_WIDTH - secondRowWidth) /
                    2.0f + ScaleX(SkyUILayout::ModTabX());

                y = ScaleY(432.0f + SkyUILayout::ModTabY() + SkyUILayout::ModTabRowGap());
            }

            const int32_t tab =
                modLoaderVisibleTabIds[index];

            const plugin::char_t* str =
                GetModLoaderTabText(tab);

            const float width =
                GetSkyTabTrackedWidth(str, SkyUILayout::ModTabLetterSpacing());

            CRGBA colour(
                215, 146, 24, GetAlpha()
            );

            CRect rect;
            rect.left   = x;
            rect.top = y + SkyV270SizeY(-3.0f);
            rect.right  = x + width;
            rect.bottom = rect.top + SkyV270SizeY(22.0f);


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
                SkyV270SizeY(0.57f * skyMenuOptions.tabScale * SkyUILayout::ModLoaderTabTextX());
            const float baseScaleY =
                SkyV270SizeY(1.0f * skyMenuOptions.tabScale * SkyUILayout::ModLoaderTabTextY());

            CFont::SetScale(
                baseScaleX * scaleFactorX,
                baseScaleY * scaleFactorY);

            const float animatedX =
                x - width * (scaleFactorX - 1.0f) * 0.5f;

            PrintSkyTabTracked(animatedX, y, str, SkyUILayout::ModTabLetterSpacing());

            CFont::SetScale(baseScaleX, baseScaleY);

            x += width + spacing;
        }
        modLoaderTabHitboxesValid = true;

        // ModLoader page 44 bypasses the normal KnownMenu helper lifecycle.
        ClearHelpText();
        // The one authoritative ModLoader helper set is drawn in this page chrome.
        SetHelpText(0, "FEDS_SE");
        SetHelpText(1, "FEDS_BA");
        SetHelpText(4, "FE_HLPG");
        DrawHelpText(menu);

        // SKYUI_V300A_MODLOADER_HELPERS: Select / Back are a separate ModLoader group.
        // The GAME tab MOD CONFIG prompt continues using MOD_CONFIG_PROMPT.
        const auto& modLoaderHelperLayout = SkyUILayout::Pages()[SkyUILayout::ModLoader];
        // SKYUI_V300B_SINGLE_MODLOADER_HELPER
        // Select/Back are rendered by the normal frontend path.
        // Retain the sole MOVE prompt drawn by DrawHelpText above.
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
        // SKYUI_V300D_MAP_AREA_LIVE: retain original Y, update our own pointer.
        // Offset is 1080p virtual pixels, with negative values moving upward.
        static float skyAreaDrawY = 0.0f;
        static float skyAreaBaseY = 0.0f;
        static bool skyAreaBaseKnown = false;
        const bool mapAreaPage = menu && menu->m_nCurrentMenuPage == MENUPAGE_MAP;
        if (mapAreaPage && SCREEN_HEIGHT > 0.0f) {
            const uint32_t currentRef = *reinterpret_cast<const uint32_t*>(0x575F4A);
            const uint32_t ourRef = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&skyAreaDrawY));
            if (currentRef == 0x865350 || currentRef == 0x858FCC) {
                skyAreaBaseY = *reinterpret_cast<const float*>(static_cast<uintptr_t>(currentRef));
                skyAreaBaseKnown = true;
            }
            if (skyAreaBaseKnown && (currentRef == 0x865350 || currentRef == 0x858FCC || currentRef == ourRef)) {
                skyAreaDrawY = skyAreaBaseY + SkyUILayout::Config().mapAreaOffsetY / 1080.0f;
                if (currentRef != ourRef)
                    plugin::patch::SetInt(0x575F4A, static_cast<int32_t>(ourRef));
            }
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
#ifdef GTASA
        SkyUpdateMapZoom(menu); // SKYUI_MAP_ZOOM_OWN_INPUT (before drag, so drag is not mistaken for a game shift)
        SkyClampNativeZoom(menu); // SKYUI_MAP_ZOOM_NATIVE_LIMIT
#endif
        SkyUpdateMapDrag(menu); // SKYUI_V317_MAP_DRAG
        plugin::CallMethod<0x57B750, CMenuManager*>(menu);
#ifdef GTASA
        SkyRecordMapBase(menu); // SKYUI_MAP_ZOOM_TO_CURSOR
#endif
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

        deferSaCursor = false;
        SkyRenderStateGuard renderState;

                // SKYUI_V263_MAP_BORDER_OPENING_GUARD
        // SKYUI_CUSTOM_OVERVIEW_BORDER_V2_DRAW
        // Apply only to the pause-menu MAP preview.
        // Never draw this border on the expanded map.
        if (menu &&
            menuState == STATE_IDLE &&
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

    // Native menu text hook for the four verified DrawStandardMenu -> CFont::PrintString call sites.
    static void __cdecl SkyNativePrintHook(float x, float y, const plugin::char_t* str) {
        // SKYUI_V283_CONTROLLER_PAD_NATIVE_PRINT
        // Only replace GTA's native FEC_RED text while on Controller Setup.
        // Existing native CFont state (selected/highlight/scale) is preserved.
        if (str &&
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_CONTROLLER_PS2) {
            auto* screens = *reinterpret_cast<CMenuScreen**>(0x576B38);
            if (screens &&
                screens[MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nAction ==
                    MENUACTION_SKYUI_CONTROLLER_TYPE) {
                const plugin::char_t* originalLabel = TheText.Get("FEC_RED");
                if (originalLabel && std::strcmp(str, originalLabel) == 0) {
                    static const plugin::char_t* const translations[5] = {
                        "CONTROLLER PAD",         // English
                        "MANETTE",                // French
                        "CONTROLLER PAD",         // German
                        "PANNELLO DI CONTROLLO",  // Italian
                        "PANEL CONTROLADOR"       // Spanish
                    };
                    int lang = FrontEndMenuManager.m_nPrefsLanguage;
                    if (lang < 0 || lang >= 5) lang = 0;
                    str = translations[lang];
                }
            }
        }
        CFont::PrintString(x, y, str);
    }
    static void SkyInstallNativePrintHook() {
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
                plugin::patch::RedirectCall(sites[i], SkyNativePrintHook);
        }
    }
    static void InstallSaFrontend() {
        // IDB: DrawFrontEnd tail-jumps to DrawBackground, E9 27 F4 FF FF.
        const uint8_t expected[] = {0xE9, 0x27, 0xF4, 0xFF, 0xFF};
        if (memcmp(reinterpret_cast<const void*>(0x57C324), expected, sizeof(expected)) != 0) {
            return;
        }
        plugin::patch::RedirectJump(0x57C324, DrawSaFrontend);
        SkyInstallNativePrintHook();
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
#ifdef GTASA
        SkyLoadTabLayout(); // SKYUI_TAB_LAYOUT
#endif
        ReloadGalleryPositionSettings();
        if (!skyMenuOptions.enabled) return;
#ifdef GTASA
        InstallMapZoomRange(); // SKYUI_V322_MAP_ZOOM_RANGE
        SkyInstallZoomWatch(); // SKYUI_MAP_ZOOM_WATCH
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

                    if (!ec && size > 0) {
                        saved = true;
                        resolvedPath = candidate;
                    }
                };

                checkPhoto(requestedPath);

                if (!saved && !directory.empty() && !requestedPath.empty()) {
                    checkPhoto(directory / requestedPath.filename());
                }

                galleryStatus = saved
                    ? SkyV284PhotoText("Photograph saved")
                    : SkyV284PhotoText("Could not save photograph");

                scanGalleryPhotos = true;

                // Queue the successfully written photograph.
                // Frontend transition happens later, outside this callback.
                // SKYUI_V238_DYNAMIC_SECONDARY_CAMERA_V1
                // Resolve configured PC secondary-fire keyboard bindings.
                // GTA's bindings are read live; no key is hardcoded.
                const CPad* capturePad = CPad::GetPad(0);

                const auto& altAction =
                    ControlsManager.m_actions[PED_FIREWEAPON];

                auto isBoundKeyboardDown = [&](int slot) -> bool {
                    const unsigned int key =
                        altAction.keys[slot].keyCode;

                    // 0 and rsNULL represent unused assignments.
                    if (key == 0 ||
                        key == static_cast<unsigned int>(rsNULL))
                        return false;

                    return ControlsManager.GetIsKeyboardKeyDown(
                        static_cast<RsKeyCodes>(key));
                };

                const bool pcSecondary =
                    isBoundKeyboardDown(CONTROLLER_KEYBOARD1) ||
                    isBoundKeyboardDown(CONTROLLER_KEYBOARD2);

                // SKYUI_V238_CONTROLLER_LAYOUT_V2
                // Controller mappings are fixed per SkyUI/GInput layout.
                // PC secondary-fire remains dynamically bound by GTA.
                const bool controllerActive =
                    capturePad && HasPadInHands();

                const int controllerLayout =
                    controllerActive ? GetLiveControllerLayout() : 0;

                const bool controllerSecondary =
                    controllerActive &&
                    (
                        (controllerLayout == 1 &&
                         capturePad->NewState.LeftShoulder1 != 0) ||

                        (controllerLayout == 2 &&
                         capturePad->NewState.ButtonCircle != 0)
                    );

                                // SKYUI_V239_CAMERA_ACTION_LATCH_CONSUME
                const DWORD captureTick = GetTickCount();

                const bool recentSecondary =
                    cameraSecondaryLatched &&
                    static_cast<DWORD>(
                        captureTick - cameraSecondaryLatchTick) <= 400;

                const bool secondaryCameraShot =
                    recentSecondary ||
                    (controllerActive
                        ? controllerSecondary
                        : pcSecondary);

                cameraSecondaryLatched = false;

                if (saved && name && *name && secondaryCameraShot) {
                    cameraPreviewPendingPath = resolvedPath;
                    cameraPreviewPending = true;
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

        // SKYUI_V266_CONDITIONAL_FRAME_CALLS
        // This replaces V265's permanent NOP test. The eight CALLs
        // are intercepted individually, leaving 0x727B60 untouched.
        // Native frame/masks belong to the expanded map, not the tab preview.
        {
            using SkyMapFrameCall = void (__cdecl *)(const CRect*, uint32_t);
            static const SkyMapFrameCall skyMapFrameGate =
                +[](const CRect* rect, uint32_t packedColor) -> void {
                    const bool skyPreview =
                        FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP &&
                        currentInput != INPUT_STANDARD;
                    if (skyPreview) return;
                    reinterpret_cast<SkyMapFrameCall>(0x727B60)(rect, packedColor);
                };

            const uintptr_t frameCalls[] = {
                0x575BF6, 0x575C40, 0x575C84, 0x575CCE,
                0x575D1F, 0x575D6F, 0x575DC2, 0x575E12
            };

            // Guard every original CALL destination before patching any.
            bool callsValid = true;
            for (const auto address : frameCalls) {
                const auto* instr = reinterpret_cast<const uint8_t*>(address);
                if (instr[0] != 0xE8) {
                    callsValid = false;
                    break;
                }
                const int32_t relative =
                    *reinterpret_cast<const int32_t*>(address + 1);
                const uintptr_t target =
                    static_cast<uintptr_t>(static_cast<intptr_t>(address + 5) + relative);
                if (target != 0x727B60) {
                    callsValid = false;
                    break;
                }
            }

            if (callsValid) {
                const intptr_t gate =
                    reinterpret_cast<intptr_t>(skyMapFrameGate);
                for (const auto address : frameCalls) {
                    const int32_t relative = static_cast<int32_t>(
                        gate - static_cast<intptr_t>(address + 5));
                    plugin::patch::SetInt(address + 1, relative);
                }
            }
        }

        // SKYUI_MAP_GRID_LINE_SNAP
        // The game draws the map's grid lines with two CALLs to CSprite2d::DrawRect
        // (TweaksSA's DisableMapLines NOPs the same two). Instead of removing them,
        // draw them snapped to whole pixels with a constant thickness.
        if (skyMapGridSnap) {
            using SkyGridDrawCall = void (__cdecl *)(const CRect*, uint32_t);
            static const SkyGridDrawCall skyGridDraw =
                +[](const CRect* rect, uint32_t packedColor) -> void {
                    // SKYUI_MAP_GRID_LINE_AA
                    // The game's grid lines are thin rects at fractional positions, so the
                    // rasteriser changes their width/position from frame to frame (flicker).
                    // Redraw each line as 1-pixel-aligned strips whose alpha equals the
                    // fraction of that pixel the real line covers: exact sub-pixel position
                    // and thickness, stable and smooth while the map moves or zooms.
                    const SkyGridDrawCall orig = reinterpret_cast<SkyGridDrawCall>(0x727B60);
                    auto bad = [](float v) { return !(std::fabs(v) < 1.0e7f); };
                    if (bad(rect->left) || bad(rect->right) || bad(rect->top) || bad(rect->bottom))
                        return;
                    CRect r = *rect;
                    if (r.left > r.right) std::swap(r.left, r.right);
                    if (r.top > r.bottom) std::swap(r.top, r.bottom);
                    auto cl = [](float v) { return (std::min)(30000.0f, (std::max)(-30000.0f, v)); };
                    r.left = cl(r.left); r.right = cl(r.right);
                    r.top = cl(r.top);   r.bottom = cl(r.bottom);

                    const bool thinX = (r.right - r.left) < (r.bottom - r.top);
                    float a0 = thinX ? r.left : r.top;
                    float a1 = thinX ? r.right : r.bottom;
                    if (skyMapGridThickness > 0.0f) {
                        const float c = (a0 + a1) * 0.5f;
                        a0 = c - skyMapGridThickness * 0.5f;
                        a1 = c + skyMapGridThickness * 0.5f;
                    }
                    // SKYUI_MAP_GRID_FOLLOW_CURSOR
                    // These two rects are the crosshair lines through the map cursor. The game derives their
                    // position from the mouse via the radar transforms, which lag and flicker while the map
                    // zooms. While the mouse is the active device, draw them exactly at the pointer: one
                    // pixel-aligned rect per line. With a controller (or an invalid mouse position) the
                    // game's own drawing is left alone.
                    if (skyMapGridFollowCursor && !SkyMapPadInUse() &&
                        FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP &&
                        FrontEndMenuManager.m_nMousePosX >= 0 && FrontEndMenuManager.m_nMousePosX < SCREEN_WIDTH &&
                        FrontEndMenuManager.m_nMousePosY >= 0 && FrontEndMenuManager.m_nMousePosY < SCREEN_HEIGHT &&
                        !(FrontEndMenuManager.m_nMousePosX == 0 && FrontEndMenuManager.m_nMousePosY == 0)) {
                        const int w = (std::max)(1, static_cast<int>(a1 - a0 + 0.5f));
                        const int m = thinX ? FrontEndMenuManager.m_nMousePosX
                                            : FrontEndMenuManager.m_nMousePosY;
                        const float s = static_cast<float>(m - w / 2);
                        CRect q = r;
                        if (thinX) { q.left = s; q.right = s + w; }
                        else       { q.top = s;  q.bottom = s + w; }
                        orig(&q, packedColor);
                        return;
                    }
                    const int first = static_cast<int>(std::floor(a0));
                    const int last = static_cast<int>(std::ceil(a1)) - 1;
                    if (last < first || last - first > 16) {   // not a thin line: draw as is
                        orig(&r, packedColor);
                        return;
                    }
                    const uint32_t alpha = packedColor >> 24;
                    for (int i = first; i <= last; ++i) {
                        const float lo = (std::max)(a0, static_cast<float>(i));
                        const float hi = (std::min)(a1, static_cast<float>(i) + 1.0f);
                        const float coverage = hi - lo;
                        if (coverage <= 0.0f) continue;
                        const uint32_t a = static_cast<uint32_t>(alpha * coverage + 0.5f);
                        if (!a) continue;
                        CRect q = r;
                        if (thinX) { q.left = static_cast<float>(i); q.right = static_cast<float>(i) + 1.0f; }
                        else       { q.top = static_cast<float>(i);  q.bottom = static_cast<float>(i) + 1.0f; }
                        orig(&q, (packedColor & 0x00FFFFFFu) | (a << 24));
                    }
                };

            const uintptr_t gridCalls[] = { 0x588284, 0x5882DB };
            bool gridValid = true;
            for (const auto address : gridCalls) {
                const auto* instr = reinterpret_cast<const uint8_t*>(address);
                if (instr[0] != 0xE8) { gridValid = false; break; }
                const int32_t relative = *reinterpret_cast<const int32_t*>(address + 1);
                const uintptr_t target =
                    static_cast<uintptr_t>(static_cast<intptr_t>(address + 5) + relative);
                if (target != 0x727B60) { gridValid = false; break; }
            }
            if (gridValid) {
                const intptr_t hook = reinterpret_cast<intptr_t>(skyGridDraw);
                for (const auto address : gridCalls) {
                    const int32_t relative = static_cast<int32_t>(
                        hook - static_cast<intptr_t>(address + 5));
                    plugin::patch::SetInt(address + 1, relative);
                }
            }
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
                        // SKYUI_V249_GINPUT_LAYOUT2_CAMERA_SHUTTER
            // Custom SkyUI mapping, using the GInput-populated CPad state.
            // Original CPad::UpdatePads always runs first.
            {
                static safetyhook::InlineHook v249PadUpdateHook;
                static bool v249InstallAttempted = GetPrivateProfileIntA("DIAG", "skip_pad_hook", 0, skyMenuOptions.path.c_str()) != 0; // SKYUI_DIAG_SKIP_PAD_HOOK

                if (!v249InstallAttempted) {
                    v249InstallAttempted = true;

                    auto detour = +[]() -> void {
                        v249PadUpdateHook.call<void>();

                        if (FrontEndMenuManager.m_bMenuActive ||
                            FrontEndMenuManager.m_bSaveMenuActive ||
                            FrontEndMenuManager.m_bGameNotLoaded)
                            return;

                        CPlayerPed* player = FindPlayerPed();
                        if (!player)
                            return;

                        const int slot =
                            static_cast<int>(player->m_nSelectedWepSlot);

                        if (slot < 0 || slot >= 13)
                            return;

                        if (player->m_aWeapons[slot].m_eWeaponType != 43)
                            return;
                        if (!HasPadInHands() || GetLiveControllerLayout() != 2)
                            return;

                        CPad* pad = CPad::GetPad(0);
                        if (!pad)
                            return;

                        // Only synthesize the native shutter if the real
                        // R2/RT shutter is not already being pressed.
                        const bool circleDown =
                            pad->NewState.ButtonCircle != 0;

                        if (circleDown &&
                            pad->NewState.RightShoulder2 == 0) {

                            pad->NewState.RightShoulder2 = 255;

                            // Existing SkyUI camera classifier sees B as
                            // secondary and keeps its YES/NO workflow.
                        }
                    };

                    v249PadUpdateHook = safetyhook::create_inline(
                        reinterpret_cast<void*>(0x541DD0),
                        detour
                    );
                }
            }
// SKYUI_V239_CAMERA_ACTION_LATCH_SAMPLE
            {
                const DWORD now = GetTickCount();
                const CPad* pad = CPad::GetPad(0);

                const bool inGameplay =
                    !FrontEndMenuManager.m_bMenuActive &&
                    !FrontEndMenuManager.m_bSaveMenuActive &&
                    !FrontEndMenuManager.m_bGameNotLoaded;

                if (!inGameplay || !pad || !SkyCameraHeld()) {
                    cameraSecondaryLatched = false;
                } else {
                    const bool controllerActive = HasPadInHands();

                    const int layout =
                        controllerActive ? GetLiveControllerLayout() : 0;

                    
const auto& alt =
                        ControlsManager.m_actions[PED_FIREWEAPON];

                    auto boundKeyDown = [&](int slot) -> bool {
                        const unsigned int key =
                            alt.keys[slot].keyCode;

                        if (key == 0 ||
                            key == static_cast<unsigned int>(rsNULL))
                            return false;

                        return ControlsManager.GetIsKeyboardKeyDown(
                            static_cast<RsKeyCodes>(key));
                    };

                    const bool pcSecondary =
                        !controllerActive &&
                        (boundKeyDown(CONTROLLER_KEYBOARD1) ||
                         boundKeyDown(CONTROLLER_KEYBOARD2));

                    const bool controllerSecondary =
                        controllerActive &&
                        (
                            (layout == 1 &&
                             pad->NewState.LeftShoulder1 != 0) ||

                            (layout == 2 &&
                             pad->NewState.ButtonCircle != 0)
                        );

                    const bool primary =
                        controllerActive
                            ? (layout == 1
                                ? pad->NewState.ButtonCircle != 0
                                : pad->NewState.RightShoulder2 != 0)
                            : pad->NewMouseControllerState.lmb != 0;

                    if (controllerActive && controllerSecondary) {
                        // SKYUI_V243_CONTROLLER_ALTERNATE_PRIORITY
                        // Alternate camera input takes precedence over
                        // a simultaneously reported primary input.
                        cameraSecondaryLatched = true;
                        cameraSecondaryLatchTick = now;
                    } else if (primary) {
                        cameraSecondaryLatched = false;
                    } else if (pcSecondary) {
                        // Preserve V242 dynamic PC keyboard bindings.
                        cameraSecondaryLatched = true;
                        cameraSecondaryLatchTick = now;
                    } else if (cameraSecondaryLatched &&
                               static_cast<DWORD>(
                                   now - cameraSecondaryLatchTick) > 400) {
                        cameraSecondaryLatched = false;
                    }
                }
            }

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

            menu.RequestFrontEndStartUp();
#endif
        };
        onProcess.before += [](CMenuManager* _this) {
#ifdef GTASA
            SkyProbeBeforeProcess(_this); // SKYUI_MAP_ZOOM_PROBE
            SkyPadZoomBeforeProcess(_this); // SKYUI_MAP_ZOOM_PAD
            SkyApplyWsfMapHooks(_this->m_bMenuActive && _this->m_nCurrentMenuPage == MENUPAGE_MAP &&
                skyMapZoomEnabled && skyMapZoomOwnInput &&
                (skyMapZoomUnhookWsf == 1 || (skyMapZoomUnhookWsf == 2 && !SkyMapPadInUse()))); // SKYUI_MAP_ZOOM_UNHOOK_WSF
            // (removed: dead per-frame trace block)
#endif
            // SKYUI_V225: Pause and resume are exclusively native GTA/GInput behavior.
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
#endif

#ifdef GTASA
            // SKYUI_SAVE_BACK_SAME_FRAME_V7
            // The native save picker can close on Esc before v6's next-frame
            // request is handled. Switch input ownership in this frame.
            if (IsSkySavePicker(_this) &&
                (GetEsc() || GetEscGamePadOnly())) {
                saveTabPendingNavigation = TAB_SAV;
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
                        }
                        saveTabCapturedMouse = -1;
                    }
                } else if (mouseDown && (hoveredTab >= 0 || insideFooter)) {
                    saveTabCapturedMouse = hoveredTab >= 0 ? hoveredTab : -2;
                    saveTabInputBlockedFrame = true;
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
            SkyProbeAfterProcess(_this); // SKYUI_MAP_ZOOM_PROBE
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

            // SKYUI_V282_CONTROLLER_PAD_NATIVE_LABEL
            // Reuse a known native key on this page; override its text only here.
            if (key && strcmp(key, "FEC_RED") == 0 &&
                FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_CONTROLLER_PS2) {
                auto* controllerScreens =
                    *reinterpret_cast<CMenuScreen**>(0x576B38);
                if (controllerScreens &&
                    controllerScreens[MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nAction ==
                        MENUACTION_SKYUI_CONTROLLER_TYPE) {
                    static const char* const labels[] = {
                        "CONTROLLER PAD",       // English
                        "MANETTE",              // French
                        "CONTROLLER PAD",       // German
                        "PANNELLO DI CONTROLLO",// Italian
                        "PANEL CONTROLADOR"     // Spanish
                    };
                    int language = FrontEndMenuManager.m_nPrefsLanguage;
                    if (language < 0 || language > 4) language = 0;
                    return labels[language];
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
                 action == MENUACTION_CONTROLLER_VIBRATION ||
                 action == MENUACTION_SKYUI_CONTROLLER_TYPE);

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
            // SKYUI_V233: START shutdown owns this input frame.
            if (menuState == STATE_CLOSING) {
                return;
            }            // SKYUI_GALLERY_V211: prevent a native YES/NO/OK after global START.
            if (_this->m_bShutDownFrontEndRequested) {
                return;
            }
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
                    // SKYUI_V237_NATIVE_CONFIRM_SOUNDS: deleted-photo OK
                    AudioEngine.ReportFrontendAudioEvent(FE_SOUND_ENTER, 0.0f, 1.0f);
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
                    // SKYUI_V237_NATIVE_CONFIRM_SOUNDS: saved-photo OK
                    AudioEngine.ReportFrontendAudioEvent(FE_SOUND_ENTER, 0.0f, 1.0f);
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
                // SKYUI_V236_NATIVE_DELETE_CONTROLLER_BACK
                // GetEsc() already respects controller layout:
                // Layout 1 = Triangle/Y; Layout 2 = Circle/B.
                // Handle BACK before native GTA input.
                if (GetEsc()) {
                    // SKYUI_V237_NATIVE_CONFIRM_SOUNDS: native Delete BACK
                    AudioEngine.ReportFrontendAudioEvent(FE_SOUND_BACK, 0.0f, 1.0f);
                    const bool confirmationPage =
                        _this->m_nCurrentMenuPage == skyNativeDeleteTestPageId;

                    skyNativeDeleteYesPressed = false;
                    skyNativeDeleteScope = 0;
                    galleryDeleteTargetPath.clear();

                    if (confirmationPage) {
                        // Confirmation -> choose ONE/ALL.
                        _this->SwitchToNewScreen(skyNativeDeleteChoicePageId);
                    } else {
                        // Choose ONE/ALL -> Gallery.
                        _this->SwitchToNewScreen(MENUPAGE_GALLERY);
                        currentInput = INPUT_STANDARD;
                        scanGalleryPhotos = true;
                    }

                    ClearInput();
                    return;
                }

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
            // SKYUI_SAVE_TAB_INPUT_V5_NATIVE_USERINPUT_GUARD
            // onProcess.before already captured and suppressed press/release.
            // Do not forward the same input to the native save-slot handler.
            if (saveTabInputBlockedFrame && IsSkySavePicker(_this)) {
                return;
            }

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



                    for (int32_t i = 0; i < modLoaderVisibleTabCount; ++i) {
                        const CRect& rect = modLoaderTabHitboxes[i];

                        if (mx > rect.left && mx < rect.right &&
                            my > rect.top  && my < rect.bottom) {

                            modLoaderPendingTab = modLoaderVisibleTabIds[i];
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

                    case TAB_GRA:                        if (skyOgTab) return;
                        targetPage = MENUPAGE_DISPLAY_ADVANCED;
                        break;
                    default:
                        // SkyUI's existing target-page mapping handles
                        // BRIEF / MAP / STATS / GALLERY (and future tabs).
                        if (tab < 0 || static_cast<size_t>(tab) >= tabs.size()) return;
                        targetPage = tabs.at(tab).targetPage;
                        if (targetPage == MENUPAGE_NONE) return;
                        break;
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

                // SKYUI_V262_MODLOADER_BACK_SOUND
                AudioEngine.ReportFrontendAudioEvent(
                    FE_SOUND_BACK,
                    0.0f,
                    1.0f
                );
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
#ifdef GTASA
            // SKYUI_V234_PERMANENT_FEATURES - native START experiments retired.
            if (!KnownMenu(_this)) {
                _this->UserInput();
                return;
            }
            if (!SettingsActive() && currentInput == INPUT_STANDARD) {
                if (GetEsc() || GetEscGamePadOnly() || GetCheckHoverForStandardInput(_this)) {
                    SkyMapDragInputMask skyMapDragMask(_this); // SKYUI_V317_MAP_DRAG
                    SkyNativeWheelMask skyNativeWheelMask(_this); // SKYUI_NATIVE_WHEEL_MASK
                    _this->UserInput();
                }
            }
#else
            if (!KnownMenu(_this)) { _this->UserInput(); return; }
            if (!SettingsActive() && currentInput == INPUT_STANDARD) {
                if (GetEsc() || GetEscGamePadOnly() || GetCheckHoverForStandardInput(_this)) {
                    _this->UserInput();
                }
            }
#endif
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
