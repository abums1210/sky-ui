#include "SkyUI.h"
#include "Hooks.h"
#include "Skins.h"
#include "SA_Frontend.h"

#if SKYUI_IS_LCS
void SkyGameState1Hook::operator()(plugin::patch::RegPack& regs) {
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

void SkyGameState5Hook::operator()(plugin::patch::RegPack& regs) {
        CLoadingScreen::Init(false);
        CLoadingScreen::DoPCTitleFadeIn();
    }

void SkyGameState6Hook::operator()(plugin::patch::RegPack& regs) {
        CLoadingScreen::DoPCTitleFadeOut();
    }

void SkyShutDownRenderWareHook::operator()(plugin::patch::RegPack& regs) {
        CLoadingScreen::Shutdown();
    }
#endif

void SkyUI::ClearInput() {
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

uint32_t SkyUI::GetAlpha(uint32_t a) {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

#if defined(GTA3) && !SKYUI_IS_LCS
        return std::min(menuAlpha, a);
#else
        return a;
#endif
    }

bool SkyUI::GetGTA3LCS() {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

#if SKYUI_IS_LCS
        return true;
#else
        return false;
#endif
    }

uint8_t SkyUI::GetCurrentInput() {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

        return currentInput;
    }

int32_t SkyUI::GetTimeToWaitBeforeStateChange() {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

        return timeToWaitBeforeStateChange;
    }

float SkyUI::GetMenuOffsetX() {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

#if defined(GTA3) && !SKYUI_IS_LCS
        return menuOffsetX;
#else
        return 0.0f;
#endif
    }

void SkyUI::ProcessMenuOptionsCB(MenuOptionCB cb) {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

        menuOptionCallbacks.Add(cb);
    }

void SkyUI::ProcessMenuOptionsStringsCB(MenuOptionStringsCB cb) {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

        menuOptionStringCallbacks.Add(cb);
    }

void SkyUI::AddEntryToMenuScreen(uint32_t screen, uint32_t entry, uint32_t action, const char* entryName, uint32_t targetScreen, uint32_t orientation) {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

        MenuScreens::AddEntry(screen, entry, action, entryName, targetScreen, orientation);
    }

void SkyUI::SaveOrLoadSettingsCB(void (*cb)(bool isLoading)) {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif

        saveOrLoadCallbacks.Add(cb);
    }

void SkyUI::ChangeState(int8_t state) {
        menuState = state;
        timeToWaitBeforeStateChange = CTimer::m_snTimeInMillisecondsPauseMode
#if defined(GTA3) && !SKYUI_IS_LCS
            + 500
#endif
            ;
    }

void SkyUI::EscMenuCompletely(CMenuManager* _this) {
        _this->RequestFrontEndShutDown();
        _this->SwitchMenuOnAndOff();
        ClearInput();
        Clear(_this);
#if defined(GTA3) || defined(GTAVC)
        DMAudio.PlayFrontEndSound(FE_SOUND_ESC, 0);
#endif
    }

#ifdef GTASA
bool SkyUI::StartResumeBridgeEnabled() { return true; }

bool SkyUI::IsSkySavePicker(const CMenuManager* menu) {
        return menu && saveMenuActive && menu->m_bMenuActive &&
            menu->m_nCurrentMenuPage == MENUPAGE_CHOOSE_SAVE_SLOT;
    }

#endif
bool SkyUI::SettingsActive() { return menuSettings.active; }

bool SkyUI::KnownMenu(const CMenuManager* menu) {
        return menu && int(menu->m_nCurrentMenuPage) >= 0 && int(menu->m_nCurrentMenuPage) < NUM_MENU_PAGES &&
            int(menu->m_nCurrentMenuEntry) >= 0 && int(menu->m_nCurrentMenuEntry) < NUM_ENTRIES;
    }

#if defined(GTAVC) || SKYUI_IS_LCS
CSprite2d& SkyUI::SkinSelSprite() { static CSprite2d sprite; return sprite; }

#endif

CRect SkyUI::Translate(CRect& rect) {
        const float off = 0.0005f;

        rect.left += ScaleX(GetMenuOffsetX());
        rect.right += ScaleX(GetMenuOffsetX());

        rect.left += off;
        rect.top += off;
        rect.right -= off;
        rect.bottom -= off;

        return rect;
    }

#ifdef GTAVC
void SkyUI::Translate(CMenuPoly& pos) {
        pos.x1 += ScaleX(GetMenuOffsetX());
        pos.x2 += ScaleX(GetMenuOffsetX());
        pos.x3 += ScaleX(GetMenuOffsetX());
        pos.x4 += ScaleX(GetMenuOffsetX());
    }

void SkyUI::Scale(CMenuPoly& pos, float value) {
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
void SkyUI::CheckForExternalScripts() {
        HMODULE h = nullptr;
#if SKYUI_GTA3_MAP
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

void SkyUI::Init() {
#ifdef _DEBUG
        AllocConsole();
        freopen("conin$", "r", stdin);
        freopen("conout$", "w", stdout);
        freopen("conout$", "w", stderr);
        std::setvbuf(stdout, NULL, _IONBF, 0);
#endif
    }

void SkyUI::InitAfterRw() {
        if (initialised)
            return;

        CheckForExternalScripts();

        // Install SkyUI-private text resolution before frontend text refresh.
        UpdateText(&FrontEndMenuManager);
        GXTConfig::InstallHook();

        MenuScreens::Configure();

        ImgLoader::LoadAll();

#undef SKY_LOAD
#ifdef GTASA
        if (!Gallery::Directory().empty()) {
            std::error_code ec;
            std::filesystem::create_directories(Gallery::Directory(), ec);
            if (ec) Gallery::galleryStatus = "Could not create Gallery folder";
        }
#endif
        initialised = true;
    }

void SkyUI::SetFocus() {
        HWND wnd = RsGlobal.ps->window;
        if (wnd)
            PostMessage(wnd, WM_SETFOCUS, 0, 0);
    }

void SkyUI::Shutdown() {
        if (!initialised)
            return;

#ifdef GTASA
        Gallery::Shutdown();
#endif

        ImgLoader::UnloadAll();
        GXTConfig::Clear();
        menuSettings.active = false; settingsNavigation.Reset();
        initialised = false;
    }

void SkyUI::UpdateText(CMenuManager* _this) {
        GXTConfig::Load(_this ? _this->m_nPrefsLanguage : 0);
    }

void SkyUI::Clear(CMenuManager* _this, bool run) {
#ifdef GTASA
        startResumeArmed = false;
#endif
        GXTConfig::Clear();

        menuSettings.active = false; settingsNavigation.Reset();
        if (saveMenuActive)
            currentInput = INPUT_STANDARD;
        else
            currentInput = INPUT_TAB;

#if defined(GTAVC) || SKYUI_IS_LCS || defined(GTASA)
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

        if (run && _this->m_nCurrentMenuPage != MenuNav::GetTargetPage())
            MenuNav::SwitchMenuPage(_this, MenuNav::GetTargetPage(), true);

#ifdef GTASA
        _this->m_bStandardInput = (currentInput == INPUT_STANDARD);
        Gallery::scanGalleryPhotos = true;
#endif

#if SKYUI_IS_LCS || defined(GTAVC)
        Skins::currPlayerSkinPage = 0;
        Skins::currPlayerSkin = 0;
        Skins::playerSkinAnim = false;
#endif

        justEnteredTab = false;

        statsScrollY = 0.0f;

#ifdef GTAVC
        MenuScreens::RestoreAllScreenHacks(_this, true);
#endif
    }

void SkyUI::LoadSettings() {
        Settings::LoadControllerProfile(PAD_IV_CONTROLS_MODE);
        prefsConfigSetup = Settings::controller.configSetup;
        prefsVibration = Settings::controller.vibration;
#ifdef GTASA
        HelpPrompts::controllerPlayStationButtons = Settings::controller.playStationButtons;
#endif
        skyOgTab = Settings::tabLayout.originalTab;
        saveOrLoadCallbacks.Invoke(true);
    }

void SkyUI::SaveSettings() {
#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:" __FUNCTION__"=" __FUNCDNAME__)
#endif
        Settings::controller.configSetup = prefsConfigSetup;
        Settings::controller.vibration = prefsVibration;
#ifdef GTASA
        Settings::controller.playStationButtons = HelpPrompts::controllerPlayStationButtons;
#endif
        Settings::SaveControllerProfile();
        saveOrLoadCallbacks.Invoke(false);
    }

void SkyUI::Process(CMenuManager* _this) {
        bool enter = false, back = false;
        int32_t arrows = 0;
        uint8_t res = 0;
#ifdef GTASA
        bool modLoaderShortcut = false;
#endif
#ifdef GTAVC
        const wchar_t* str = nullptr;
        float strWidth = 0.0f, x = 0.0f, y = 0.0f, f = 0.0f;
#endif
#if defined(GTA3) && !SKYUI_IS_LCS
        float alpha = 0.0f;
#endif
#ifdef GTA3
        int32_t i = 0, numRows = 0;
        float size = 0.0f;
#endif

#ifdef GTASA
        // SKYUI_V233_CUSTOM_START_LIFECYCLE
        // Complete pending START shutdown before external page early returns.
        if (menuState == STATE_CLOSING) {
            NativePages::deleteYesPressed = false;
            NativePages::deleteScope = 0;

            Gallery::ResetCameraPreviewState();
            Gallery::Shutdown();
            Gallery::scanGalleryPhotos = true;

            ChangeState(STATE_NONE);
            EscMenuCompletely(_this);
            return;
        }

        if (MenuNav::TryStartResume(_this)) {
            // Cancel any pending native deletion authorization immediately.
            NativePages::deleteYesPressed = false;
            NativePages::deleteScope = 0;
            Gallery::galleryDeleteTargetPath.clear();
            return;
        }
#endif
#ifdef GTASA
        // ModLoader page 44 is external to SkyUI's aScreens[], so handle
        // its SkyUI helper state before the KnownMenu() guard.
        if (_this->m_nCurrentMenuPage == MENUPAGE_MODLOADER) {
            justEnteredTab = false;
            return;
        }
#endif
        // SKYUI_NATIVE_DELETE_PAGE_V593: native external page owns its own input.
#ifdef GTASA
        if (NativePages::IsCameraSuccessPage(_this) || NativePages::IsPhotoRemovedPage(_this)) {
            justEnteredTab = false;
            return;
        }
        if (NativePages::IsDeletePage(_this)) {
            // SKYUI_NATIVE_DELETE_V597: standard SkyUI SELECT/BACK/MOVE helpers.
            justEnteredTab = false;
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


#ifdef GTASA
        // Game page: F1 on PC or L1/LB on controller opens ModLoader directly.
        modLoaderShortcut =
            (CPad::NewKeyState.FKeys[0] && !CPad::OldKeyState.FKeys[0]) ||
            (
                Input::HasPadInHands() &&
                CPad::GetPad(0)->NewState.LeftShoulder1 &&
                !CPad::GetPad(0)->OldState.LeftShoulder1
            );

        if (modLoader &&
            _this->m_nCurrentMenuPage == MENUPAGE_NEW_GAME &&
            modLoaderShortcut) {

            NativePages::modLoaderConfigFallback.loaded = false;
            NativePages::LoadModLoaderConfigFallback();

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
            !Gallery::cameraPreviewActive &&
            !Gallery::cameraPreviewStartupRequested &&
            !Gallery::galleryDeleteConfirmActive &&
            ((CPad::NewKeyState.FKeys[4] && !CPad::OldKeyState.FKeys[4]) ||
             (Input::HasPadInHands() && CPad::GetPad(0)->NewState.ButtonSquare && !CPad::GetPad(0)->OldState.ButtonSquare))) {
            _this->m_bPrefsSavePhotos = !_this->m_bPrefsSavePhotos;
            _this->SaveSettings();
        }
#endif
        if (Input::ProcessControllerSettings(_this)) return;

#ifdef GTAVC
        if (currentInput == INPUT_STANDARD) {
            if (previousMenuEntry != _this->m_nCurrentMenuEntry) {
                updateItemPoly = true;
                previousMenuEntry = _this->m_nCurrentMenuEntry;
            }

            const CMenuScreen& s = aScreens[_this->m_nCurrentMenuPage];
            const CMenuScreen::CMenuEntry& e = s.m_aEntries[_this->m_nCurrentMenuEntry];

            str = GXTConfig::Get(e.m_EntryName);
            strWidth = CFont::GetStringWidth(str, true) / 2;
            if (_this->m_nPrefsLanguage != 0)
                strWidth += ScaleX(16.0f);

            x = ScaleXKeepCentered(e.m_nX);
            y = ScaleY((e.m_nY * DEFAULT_SCREEN_HEIGHT / 448.0f) + 12.0f);

            if (e.m_nAlign == 1) {
                strWidth = ScaleX((DEFAULT_SCREEN_WIDTH / 2) - 82.0f);
                x = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH / 2);
            }
            else if (e.m_nAlign == 2) {
                x -= strWidth;
            }

            Renderer::UpdateItemPoly(_this, x, y, ScaleX(8.0f) + strWidth, ScaleY(14.0f));
        }

        f = Settings::Blend(CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds);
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
#elif defined(GTASA)
        if (_this->m_nCurrentMenuPage == MENUPAGE_GALLERY && currentInput == INPUT_STANDARD) {
            Gallery::Process(_this);
        }
#endif

        if (timeToWaitBeforeStateChange != -1 && timeToWaitBeforeStateChange < static_cast<int32_t>(CTimer::m_snTimeInMillisecondsPauseMode)) {
            switch (menuState) {
            case STATE_NONE:
                break;
            case STATE_OPENING: {
#if defined(GTA3) && !SKYUI_IS_LCS
                if (menuOffsetX > 0.0f)
                    menuOffsetX = Settings::ui.reduceMotion ? 0.0f : std::max(0.0f, menuOffsetX - (CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds) * Settings::ui.animationSpeed);

                alpha = (1.0f - (menuOffsetX / (DEFAULT_SCREEN_WIDTH)));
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
#if defined(GTA3) && !SKYUI_IS_LCS
                if (menuOffsetX < DEFAULT_SCREEN_WIDTH)
                    menuOffsetX = Settings::ui.reduceMotion ? DEFAULT_SCREEN_WIDTH : std::min(DEFAULT_SCREEN_WIDTH, menuOffsetX + (CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds) * Settings::ui.animationSpeed);

                alpha = (1.0f - (menuOffsetX / (DEFAULT_SCREEN_WIDTH)));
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
                    MenuNav::UpdateMouse(_this);
                    MenuNav::UpdateTab(_this);
                    break;
                case INPUT_STANDARD:
                    if (!MenuNav::GetCheckHoverForStandardInput(_this))
                        MenuNav::UpdateMouse(_this);
                    MenuNav::UpdateStandard(_this);
                    break;
                }
            } break;
            }
            timeToWaitBeforeStateChange = CTimer::m_snTimeInMillisecondsPauseMode;
        }

        if (currentInput == INPUT_STANDARD && MenuNav::GetCheckHoverForStandardInput(_this)) {
            enter = Input::GetEnter() || (Input::GetLMB() && _this->m_nHoverOption != 44);
            arrows = Input::GetLeft() || Input::GetWheelDown() ? -1 : Input::GetRight() || Input::GetWheelUp() ? 1 : 0;
            back = false;
            if (enter || arrows != 0) {
                res = MenuScreens::ProcessOptions(_this, arrows, &back, enter);
                if (res && !enter) {
#if defined(GTA3) || defined(GTAVC)
                    DMAudio.PlayFrontEndSound(FE_SOUND_ENTER, 0);
#elif defined(GTASA)
                    AudioEngine.ReportFrontendAudioEvent(FE_SOUND_ENTER, 0.0f, 1.0f);
#endif
                }
            }

#ifdef GTA3
            if (_this->m_nCurrentMenuPage == MENUPAGE_STATS && MenuNav::GetCheckHoverForStandardInput(_this)) {
                if (Input::GetLMBPressed())
                    statsScrollY -= _this->m_nMouseOldPosY - _this->m_nMousePosY;
                else {
                    if (Input::GetUpPressed())
                        statsScrollY -= (CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds) * 0.1f;
                    else if (Input::GetDownPressed())
                        statsScrollY += (CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds) * 0.1f;
                }

                for (i = 0; i < 2; i++) {
                    numRows = _this->CostructStatLine(99999);
                    size = (20 * numRows);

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
        if (_this->m_nCurrentMenuPage == MENUPAGE_GALLERY && currentInput == INPUT_STANDARD) {
            Gallery::Process(_this);
        }
#endif
        if (timeToVibrate != 0 && timeToVibrate < static_cast<int32_t>(CTimer::m_snTimeInMillisecondsPauseMode)) {
            timeToVibrate = 0;
            CPad::GetPad(0)->StopShaking(0);
        }

        previousTimeInMilliseconds = CTimer::m_snTimeInMillisecondsPauseMode;
    }

SkyUI::SkyUI() {
        std::string iniName;

        // Every inherited hook below uses the 1.0 address map.
        if (!plugin::IsSupportedGameVersion()) return;
        iniName = PLUGIN_FILENAME;
        iniName = iniName.substr(0, iniName.find_last_of('.')) + ".ini";
        Settings::Load(PLUGIN_PATH(iniName.c_str()));
#if defined(GTASA)
        Gallery::ReloadDeleteCursorSettings();
        Gallery::ReloadTopRowSettings();
        Gallery::ReloadPositionSettings();
#endif
        if (!Settings::main.enabled) return;
        Hooks::Install();
    }


SkyUI skyUI;

// Stable C entry points for the cross build; exports.def preserves the MSVC API names.
#if defined(__MINGW32__)
extern "C" uint32_t sky_GetAlpha(uint32_t a) { return SkyUI::GetAlpha(a); }
extern "C" float sky_GetMenuOffsetX() { return SkyUI::GetMenuOffsetX(); }
extern "C" bool sky_GetGTA3LCS() { return SkyUI::GetGTA3LCS(); }
extern "C" uint8_t sky_GetCurrentInput() { return SkyUI::GetCurrentInput(); }
extern "C" int32_t sky_GetTimeToWaitBeforeStateChange() { return SkyUI::GetTimeToWaitBeforeStateChange(); }
extern "C" uint8_t sky_GetCheckHoverForStandardInput(CMenuManager* menu) { return MenuNav::GetCheckHoverForStandardInput(menu); }
extern "C" void sky_ProcessMenuOptionsCB(SkyUI::MenuOptionCB cb) { return SkyUI::ProcessMenuOptionsCB(cb); }
extern "C" void sky_ProcessMenuOptionsStringsCB(SkyUI::MenuOptionStringsCB cb) { return SkyUI::ProcessMenuOptionsStringsCB(cb); }
extern "C" void sky_AddEntryToMenuScreen(uint32_t s, uint32_t e, uint32_t a, const char* n, uint32_t t, uint32_t o) { return SkyUI::AddEntryToMenuScreen(s, e, a, n, t, o); }
extern "C" void sky_SaveOrLoadSettingsCB(void (*cb)(bool)) { return SkyUI::SaveOrLoadSettingsCB(cb); }
extern "C" void sky_SaveSettings() { return SkyUI::SaveSettings(); }
#endif
