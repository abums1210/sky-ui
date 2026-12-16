#pragma once
#include "BuildConfig.h"
#ifdef GTASA
#include "CControllerConfigManager.h"
#include "NativePages.h"
#include "Gallery.h"
#include "Map.h"
#endif
#include <cstdlib>

#include "plugin.h"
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
#ifdef GTASA
#include "CHudColours.h"
#endif
#include "LoadingScreen.h"

#include "GXTConfig.h"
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
#elif defined(GTAVC)
#include "cDMAudio.h"
#include "CPlayerSkin.h"
#include "CScene.h"
#include "dxsdk/d3d8.h"
#elif defined(GTASA)
#include "CAudioEngine.h"
#include "d3d9.h"
#include "CHud.h"
#include "CRadar.h"
#include "CMessages.h"
#endif

#include "Utility.h"
#include "ImgLoader.h"
#include "ModuleList.hpp"

#include <shlobj.h>
#pragma comment(lib, "shell32.lib")

#include "GInputNative.h"
#include "SkyUISettings.h"
#include "MenuNavigation.h"
#include "CallbackRegistry.h"
#include "Input.h"
#include "HelpPrompts.h"
#include "MenuNav.h"
#include "Renderer.h"
#include <filesystem>
#ifdef GTASA
#include <cstdio>
#include <Xinput.h>
#endif

#pragma warning(disable : 4251 4081)

#define CONSOLE_MENU_SCALE_X (0.5f)
#define CONSOLE_MENU_SCALE_Y (1.0f)
#if SKYUI_IS_LCS
#define MENU_OFFSET_Y (12.0f)
#else
#define MENU_OFFSET_Y (0.0f)
#endif
#define TABS_SPACING (20.0f)

#ifdef GTASA
#define PAD_IV_CONTROLS_MODE (1)
#else
#define PAD_IV_CONTROLS_MODE (4)
#endif

struct SkyModLoaderKeyTranslation {
    const char* nativeKey;
    const char* translatedKey;
};

struct SkyControlsActionLabelV6 {
    float x;
    float y;
    const char* text;
};

#if SKYUI_IS_LCS
struct SkyGameState1Hook {
    void operator()(plugin::patch::RegPack& regs);
};

struct SkyGameState5Hook {
    void operator()(plugin::patch::RegPack& regs);
};

struct SkyGameState6Hook {
    void operator()(plugin::patch::RegPack& regs);
};

struct SkyShutDownRenderWareHook {
    void operator()(plugin::patch::RegPack& regs);
};
#endif

class SKYUI_EXPORT_CLASS SkyUI {
public:
    // --- Types & Enums ---
    typedef uint8_t(*MenuOptionCB)(uint32_t action, int8_t arrows, bool* back, bool enter);
    typedef plugin::char_t* (*MenuOptionStringsCB)(uint32_t action);

    struct tMenuTab {
        char str[8];
        float x, y;
        uint8_t targetPage;
    };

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

#if defined(GTA3) && SKYUI_GTA3_MAP
    enum {
        MENUPAGE_MAP = MENUPAGE_NO_MEMORY_CARD,
    };
#endif

    enum {
#if defined(GTASA)
        MENUPAGE_CONTROLLER_PS2 = MENUPAGE_JOYPAD_SETTINGS,
#elif defined(GTA3)
        MENUPAGE_CONTROLLER_PS2 = MENUPAGE_CONTROLLER_SETTINGS,
#elif defined(GTAVC)
        MENUPAGE_CONTROLLER_PS2 = MENUPAGE_OPTIONS,
#endif
    };

#ifdef GTASA
    enum {
        MENUPAGE_GALLERY = MENUPAGE_MAIN_MENU,
        MENUPAGE_MODLOADER = 44,
    };
#endif

    enum {
#if defined(GTA3) && !SKYUI_IS_LCS
#if SKYUI_GTA3_MAP
        TAB_MAP,
#endif
        TAB_STA,
        TAB_SAV,
        TAB_BRI,
        TAB_CON,
        TAB_AUD,
        TAB_DIS,
        TAB_LAN,
#elif defined(GTAVC) || SKYUI_IS_LCS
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
#elif defined(GTAVC)
        FE_SOUND_ESC = 169,
        FE_SOUND_ENTER = 196,
        FE_SOUND_SWITCH = 195,
        FE_SOUND_BACK = 197,
#elif defined(GTASA)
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
        MENUACTION_SKYUI_CONTROLLER_TYPE,
#endif
    };

#ifdef GTAVC
    enum eCustomMenuScreen {
        MENUPAGE_DISPLAY_ADVANCED,
    };
#endif

    // --- Static State ---
    static inline constexpr SkyModLoaderKeyTranslation kModLoaderKeyTranslations[] = {
        { "ML_F0EL", "SK_MLEL" },
        { "ML_F0LF", "SK_MLLF" },
        { "ML_F0LS", "SK_MLLS" },
        { "ML_F0RR", "SK_MLRR" },
        { "ML_F0RA", "SK_MLRA" },
        { "ML_F0MM", "SK_MLMM" }
    };

    static inline plugin::Timer timer = {};
    static inline bool initialised = false;
    static inline uint8_t currentInput = INPUT_TAB;
    static inline uint8_t currentTab = TAB_SAV;
    static inline uint32_t menuAlpha = 0;
    static inline float menuOffsetX = 0.0f;
    static inline int8_t menuState = STATE_NONE;
    static inline uint32_t previousTimeInMilliseconds = 0;
    static inline int32_t timeToWaitBeforeStateChange = 0;
    static inline bool menuActive = false;
    static inline bool saveMenuActive = false;
    static inline bool justEnteredTab = false;
    static inline uint32_t currentEntryOnLoopHackyHacky = 0;
    static inline int32_t previousMenuEntry = -1;
    static inline int32_t previousMenuPage = -1;
    static inline int32_t previousLanguage = -1;
    static inline bool modLoader = false;
    static inline bool skyOgTab = false;

    static inline float statsScrollY = 0.0f;
    static inline bool prefsDisplayOnFootInCar = false;
    static inline int8_t prefsConfigSetup = 0;
    static inline bool prefsVibration = false;
    static inline int32_t timeToVibrate = 0;
    static inline uint8_t configLayout = 0;

    static inline SkyUISettings menuSettings{ skyMenuOptions };
    static inline int settingsOwnerPage = -1;
    static inline SkyMenuNavigation settingsNavigation;

    static inline CallbackRegistry<MenuOptionCB> menuOptionCallbacks = {};
    static inline CallbackRegistry<MenuOptionStringsCB> menuOptionStringCallbacks = {};
    static inline std::unordered_map<uint32_t, uint32_t> menuOptionOrientationsMap = {};
    static inline CallbackRegistry<void(*)(bool)> saveOrLoadCallbacks = {};

#if SKYUI_GTA3_MAP
    static inline bool menuMap = false;
#endif

#if SKYUI_IS_LCS || defined(GTAVC)
    static inline bool playerSkinInitialised = false;
    static inline float previousFOV = 42.0f;
#endif

#ifdef GTAVC
    static inline CMenuPoly selectedItemPoly = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    static inline CMenuPoly tempItemPoly = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    static inline bool updateItemPoly = true;
    static inline CMenuPoly currBackgroundPoly = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    static inline CMenuPoly tempBackgroundPoly = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    static inline bool updateBackPoly = true;
    static inline std::unordered_map<uint32_t, CMenuScreen> previousScreens = {};
    static inline CMenuScreen aNewScreens[] = {
        { "FEH_DIS", MENUPAGE_DISPLAY_SETTINGS, 9,
            MENUACTION_SCREENRES, "FED_RES", 0, MENUPAGE_DISPLAY_SETTINGS, 84, 103, 1,
            MENUACTION_SWITCH_DISPLAY_ADVANCED, "FEH_FIR", 0, MENUPAGE_DISPLAY_SETTINGS, 320, 160, 0,
        },
    };
#endif

#ifdef GTASA
    static inline bool startResumeArmed = false;
    static inline bool pendingLanguageReinit = false;
    static inline std::array<CRect, NUM_TABS> saveTabHitboxes = {};
    static inline std::array<bool, NUM_TABS> saveTabHitboxesValid = {};
    static inline int32_t saveTabPendingNavigation = -1;
    static inline int32_t saveTabCapturedMouse = -1;
    static inline bool saveTabInputBlockedFrame = false;
    static inline bool saveTabDebugPageSeen = false;
    static inline bool saveTabNativePointerMasked = false;
    static inline CVector2D saveTabMouse = { 0.0f, 0.0f };
    static inline CVector2D saveTabOldMouse = { 0.0f, 0.0f };
    static inline CVector2D saveTabTempMouse = { 0.0f, 0.0f };
    static inline bool saveTabShowMouse = false;
    static inline short saveTabNewLmb = 0;
    static inline short saveTabOldLmb = 0;
    static inline bool modLoaderReturnPending = false;
    static inline int32_t modLoaderPendingTab = -1;
    static inline CRect modLoaderTabHitboxes[9];
    static inline int32_t modLoaderVisibleTabIds[9] = {};
    static inline int32_t modLoaderVisibleTabCount = 0;
    static inline bool modLoaderTabHitboxesValid = false;
#endif

    static inline std::vector<tMenuTab> tabs = {
#if defined(GTA3) && !SKYUI_IS_LCS
#if SKYUI_GTA3_MAP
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
#elif defined(GTAVC) || SKYUI_IS_LCS
        { "FEH_MAP", 0.0f, 0.0f, MENUPAGE_MAP },
        { "FEH_BRI", 0.0f, 0.0f, MENUPAGE_BRIEFS },
        { "FEH_LOA", 0.0f, 0.0f, MENUPAGE_NEW_GAME },
        { "FEH_STA", 0.0f, 0.0f, MENUPAGE_STATS },
        { "FEH_CON", 0.0f, 0.0f, MENUPAGE_CONTROLLER_PC },
        { "FEH_AUD", 0.0f, 0.0f, MENUPAGE_SOUND_SETTINGS },
        { "FEH_DIS", 0.0f, 0.0f, MENUPAGE_DISPLAY_SETTINGS },
        { "FEH_PS",  0.0f, 0.0f, MENUPAGE_SKIN_SELECT },
#elif defined(GTASA)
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

    // --- Methods ---
#ifdef GTASA
    static bool StartResumeBridgeEnabled();
    static bool IsSkySavePicker(const CMenuManager* menu);
#endif
#if defined(GTAVC) || SKYUI_IS_LCS
    static CSprite2d& SkinSelSprite();
#endif
#ifdef GTAVC
    static void UpdateItemPoly(CMenuManager* _this, float x, float y, float halfw, float halfh);
    static void SwitchCurrentScreenHack(CMenuManager* _this, uint32_t curr, uint32_t dest);
    static void RestoreAllScreenHacks(CMenuManager* _this, bool switchPage);
    static bool IsCurrentScreenCustom(CMenuManager* _this);
    static void Translate(CMenuPoly& pos);
    static void Scale(CMenuPoly& pos, float value);
#endif

    static bool SettingsActive();
    static bool KnownMenu(const CMenuManager* menu);
    static void ClearInput();
    static uint32_t GetAlpha(uint32_t a = 255);
    static bool GetGTA3LCS();
    static uint8_t GetCurrentInput();
    static int32_t GetTimeToWaitBeforeStateChange();
    static float GetMenuOffsetX();
    static void ProcessMenuOptionsCB(MenuOptionCB cb);
    static void ProcessMenuOptionsStringsCB(MenuOptionStringsCB cb);
    static void AddEntryToMenuScreen(uint32_t screen, uint32_t entry, uint32_t action, const char* entryName, uint32_t targetScreen, uint32_t orientation);
    static void SaveOrLoadSettingsCB(void (*cb)(bool isLoading));
    static void ChangeState(int8_t state);
    static void EscMenuCompletely(CMenuManager* _this);
    static void PrintPlain(float x, float y, const std::string& text);
    static void PrintSettingsColumn(float x, float y, const std::string& text, float width);
    static const plugin::char_t* GetHelpPrompt(const std::string& key);
    static void Process(CMenuManager* _this);
    static const plugin::char_t* ProcessMenuOptionsStrings(CMenuManager* _this, int32_t i);
    static uint8_t ProcessMenuOptions(CMenuManager* _this, int8_t arrows, bool* back, bool enter);
    static CRect Translate(CRect& rect);
    static void DrawRadioIcon(CMenuManager* _this, int8_t id, float x, float y, float scale);
    static void DrawSlider(CMenuManager* _this, float x, float y, float progress, int type = 0);
    static void CheckForExternalScripts();
    static void Init();
    static void InitAfterRw();
    static void SetFocus();
    static void Shutdown();
    static void UpdateText(CMenuManager* _this);
    static void Clear(CMenuManager* _this, bool run = false);
    static void LoadSettings();
    static void SaveSettings();

    SkyUI();
};
