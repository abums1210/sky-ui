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

#ifdef GTAVC
void SkyUI::UpdateItemPoly(CMenuManager* _this, float x, float y, float halfw, float halfh) {
        const float me = 8.0f;

        if (!updateItemPoly)
            return;

        tempItemPoly.x1 = (x - halfw - ScaleX(plugin::RandomNumberInRange(-me / 2, me / 2)));
        tempItemPoly.x2 = (x + halfw + ScaleX(plugin::RandomNumberInRange(-me / 2, me / 2)));
        tempItemPoly.y1 = (y - halfh - ScaleY(plugin::RandomNumberInRange(-me / 2, me / 2)));
        tempItemPoly.y2 = (y - halfh - ScaleY(plugin::RandomNumberInRange(-me / 2, me / 2)));

        tempItemPoly.x3 = (x - halfw - ScaleX(plugin::RandomNumberInRange(-me / 2, me / 2)));
        tempItemPoly.x4 = (x + halfw + ScaleX(plugin::RandomNumberInRange(-me / 2, me / 2)));
        tempItemPoly.y3 = (y + halfh + ScaleY(plugin::RandomNumberInRange(-me / 2, me / 2)));
        tempItemPoly.y4 = (y + halfh + ScaleY(plugin::RandomNumberInRange(-me / 2, me / 2)));

        updateItemPoly = false;
    }

void SkyUI::SwitchCurrentScreenHack(CMenuManager* _this, uint32_t curr, uint32_t dest) {
        auto& currScreen = aScreens[curr];
        auto& destScreen = aNewScreens[dest];
        auto& prevScreen = previousScreens[curr];

        prevScreen = currScreen;
        currScreen = destScreen;

        MenuNav::SwitchMenuPage(_this, curr, true);
    }
#endif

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

        if (screen >= NUM_MENU_PAGES || entry >= NUM_ENTRIES || !entryName ||
            strlen(entryName) >= sizeof(aScreens[screen].m_aEntries[entry].m_EntryName)) return;
        aScreens[screen].m_aEntries[entry].m_nAction = action;
        strcpy(aScreens[screen].m_aEntries[entry].m_EntryName, entryName);
        aScreens[screen].m_aEntries[entry].m_nSaveSlot = 0;
        aScreens[screen].m_aEntries[entry].m_nTargetMenu = targetScreen;
        menuOptionOrientationsMap[action] = orientation;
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

void SkyUI::PrintPlain(float x, float y, const std::string& text) {
#ifdef GTASA
        CFont::PrintString(x, y, text.c_str());
#else
        std::wstring wide(text.begin(), text.end());
        CFont::PrintString(x, y, wide.c_str());
#endif
    }

void SkyUI::PrintSettingsColumn(float x, float y, const std::string& text, float width) {
        float measured = 0.0f;
#ifndef GTASA
        std::wstring wide(text.begin(), text.end());
#endif

        CFont::SetScale(ScaleX(0.43f), ScaleY(0.85f));
#ifdef GTASA
        measured = CFont::GetStringWidth(text.c_str(), true);
#else
        measured = CFont::GetStringWidth(wide.c_str(), true);
#endif
        if (measured > width && measured > 0.0f)
            CFont::SetScale(ScaleX(0.43f) * width / measured, ScaleY(0.85f));
        PrintPlain(x, y, text);
        CFont::SetScale(ScaleX(0.43f), ScaleY(0.85f));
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

#ifdef GTAVC
void SkyUI::RestoreAllScreenHacks(CMenuManager* _this, bool switchPage) {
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
            MenuNav::SwitchMenuPage(_this, _this->m_nCurrentMenuPage, true);
            _this->m_nCurrentMenuEntry = entry;
        }
    }

bool SkyUI::IsCurrentScreenCustom(CMenuManager* _this) {
        auto prev = previousScreens.find(_this->m_nCurrentMenuPage);
        if (prev != previousScreens.end())
            return true;

        return false;
    }

#endif
uint8_t SkyUI::ProcessMenuOptions(CMenuManager* _this, int8_t arrows, bool* back, bool enter) {
        int32_t action = aScreens[_this->m_nCurrentMenuPage].m_aEntries[_this->m_nCurrentMenuEntry].m_nAction;
        int next = 0;
        uint8_t result = 0;
#ifdef GTASA
        int oldSelection = 0;
#endif

        switch (action) {
#ifdef GTASA
            case MENUACTION_SKYUI_ASPECT:
                if (arrows != 0) {
                    oldSelection = menuSettings.selection;

                    menuSettings.selection = 4;
                    menuSettings.StepSelectedOption(arrows);
                    menuSettings.selection = oldSelection;
                }
                return 1;

#endif
            case MENUACTION_CONTROLLER_CONFIG:
                if (!Input::ControllerSystemAvailable()) return 1;
                next = (static_cast<int>(prefsConfigSetup) + 1) + (arrows < 0 ? -1 : 1);

                if (next < 1) next = 2;
                if (next > 2) next = 1;
                prefsConfigSetup = next - 1;

                configLayout = 0;
                SetFocus();

                // Persist the selected controller layout.
                SaveSettings();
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
                HelpPrompts::controllerPlayStationButtons = !HelpPrompts::controllerPlayStationButtons;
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
#elif defined(GTASA)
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
                result = menuOptionCallbacks.Invoke(action, arrows, back, enter);
                if (result) return result;
                break;
        }

        return 0;
    }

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
void SkyUI::DrawRadioIcon(CMenuManager* _this, int8_t id, float x, float y, float scale) {
#ifdef GTA3
        uint8_t sprite = FE_RADIO1;

        if (id == 9)
            _this->m_aMenuSprites[MENUSPRITE_MP3LOGO].Draw(x, y, scale, scale, id == _this->m_nPrefsRadioStation ? CRGBA(255, 255, 255, GetAlpha()) : CRGBA(255, 255, 255, GetAlpha(55)));
        else {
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
#elif defined(GTAVC)
        _this->m_aMenuSprites[MENUSPRITE_WILDSTYLE + id].Draw(x, y, scale, scale, id == _this->m_nPrefsRadioStation ? CRGBA(255, 255, 255, GetAlpha()) : CRGBA(255, 255, 255, GetAlpha(55)));
#endif

        if (currentInput == INPUT_STANDARD && MenuNav::CheckHover(_this, x, x + scale, y, y + scale) == 2) {
            _this->m_nPrefsRadioStation = id;

#if defined(GTA3) || defined(GTAVC)
            DMAudio.PlayFrontEndTrack(_this->m_nPrefsRadioStation, 1);
#endif
        }
    }

void SkyUI::DrawSlider(CMenuManager*_this, float x, float y, float progress, int type) {
#if SKYUI_IS_LCS
        float _x = (x - ScaleX(-24.0f)), _y = (y), _w = ScaleX(8.0f), _h = ScaleY(11.0f), spacing = ScaleX(4.0f);
#else
        float _x = (x), _y = (y), _w = ScaleX(3.5f), _h = ScaleY(1.0f), spacing = _w;
#endif
        float off = ScaleY(2.0f), current = 0.0f, difference = 0.0f;
        uint32_t i = 0;
        bool selected = false, lower = false;
        const int max_steps = 16 + 1;
        int32_t steps = 0, step = 0;
        int8_t delta = 0;

        for (i = 0; i < 16; i++) {
            current = i / 16.0f + 1 / 32.0f;
            CSprite2d::DrawRect(CRect(_x + off, _y - _h + off, _x + _w + off, _y + off), CRGBA(0, 0, 0, GetAlpha()));

            CSprite2d::DrawRect(CRect(_x, _y - _h, _x + _w, _y),
#if SKYUI_IS_LCS
                CRGBA(HUD_COLOUR_LCS_GREY, GetAlpha())
#elif defined(GTASA)
                HudColour.GetRGB(HUD_COLOUR_BLUEDARK, GetAlpha())
#else
                CRGBA(20, 94, 136, GetAlpha())
#endif
            );

            selected = (aScreens[_this->m_nCurrentMenuPage].m_aEntries[_this->m_nCurrentMenuEntry].m_nAction == type) && currentInput == INPUT_STANDARD;
            if (current < progress)
                CSprite2d::DrawRect(CRect(_x, _y - _h, _x + _w, _y),
#if SKYUI_IS_LCS
                   selected ? CRGBA(HUD_COLOUR_WHITE, GetAlpha()) : CRGBA(HUD_COLOUR_LCS_MENU, GetAlpha())
#elif defined(GTASA)
                    HudColour.GetRGB(HUD_COLOUR_BLUELIGHT, GetAlpha())
#else
                    CRGBA(86, 196, 255, GetAlpha())
#endif
                   );

            if (selected && MenuNav::CheckHover(_this, CRect(_x - ScaleX(2.0f), _y - ScaleY(16.0f + 4), _x + _w + ScaleX(2.0f), _y + ScaleY(4.0f))) == 3) {
                lower = current < progress;
                difference = lower ? (progress - current) : (current - progress);
                steps = static_cast<int32_t>(difference * max_steps);

                delta = (lower) ? -1 : 1;
                for (step = 0; step < steps; ++step) {
                    _this->CheckSliderMovement(delta);
                }
            }

            _x += _w + spacing;

#if SKYUI_IS_LCS
#else
            _h += ScaleY(1.0f);
#endif
        }
    }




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
        static bool menuConfigured = false;
        int i = 0, j = 0;
        bool menuPage = true;

        if (initialised)
            return;

#ifdef GTASA
        aScreens = plugin::patch::Get<CMenuScreen*>(0x576B37 + 1);
#endif

        CheckForExternalScripts();

        // Install SkyUI-private text resolution before frontend text refresh.
        UpdateText(&FrontEndMenuManager);
        GXTConfig::InstallHook();

        if (!menuConfigured) {
        for (i = 0; i < NUM_MENU_PAGES; i++) {
            for (j = 0; j < NUM_ENTRIES; j++) {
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

                menuPage = true;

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

#if SKYUI_IS_LCS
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
#elif defined(GTAVC)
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
#elif defined(GTASA)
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

#if SKYUI_GTA3_MAP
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

#if defined(GTAVC) || SKYUI_IS_LCS
        if (!_this->m_bGameNotLoaded && !saveMenuActive)
            currentTab = TAB_MAP;
#elif defined(GTASA)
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
        RestoreAllScreenHacks(_this, true);
#endif
    }

void SkyUI::LoadSettings() {
        Settings::LoadControllerProfile(PAD_IV_CONTROLS_MODE);
        prefsConfigSetup = Settings::controller.configSetup;
        prefsVibration = Settings::controller.vibration;
#ifdef GTASA
        HelpPrompts::controllerPlayStationButtons = Settings::controller.playStationButtons;
#endif
        skyOgTab = Settings::ui.ogTab;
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

const plugin::char_t* SkyUI::GetHelpPrompt(const std::string& key) {
        // Controller-specific helper rendering resolves native GTA GXT keys directly.
        const char* replacement = nullptr;
#ifdef GTAVC
        if (key == "FEI_BTX") replacement = "SK_KEYE";
        else if (key == "FEI_BTT" || key == "FEI_BTC" || key == "FEI_STA") replacement = "SK_KEYB";
        else if (key == "FEI_BTD" || key == "FEI_BTU") replacement = "SK_KEYA";
        else if (key == "FEI_R1B") replacement = "SK_KEYZ";
#elif defined(GTASA)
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
            return GXTConfig::Get("SK_MODL");


        if (key == "SK_ASPR")
            return GXTConfig::Get("SK_ASPR");

        return TheText.Get(key.c_str());
#endif
        return GXTConfig::Get(key.c_str());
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
            Gallery::galleryDeleteTargetPath.clear();

            Gallery::cameraPreviewActive = false;
            Gallery::cameraPreviewSaveSuccessActive = false;
            Gallery::cameraPreviewPending = false;
            Gallery::cameraPreviewStartupRequested = false;
            Gallery::cameraPreviewOpenedFrontend = false;
            Gallery::cameraPreviewPendingPath.clear();
            Gallery::cameraSaveConfirmPath.clear();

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

            UpdateItemPoly(_this, x, y, ScaleX(8.0f) + strWidth, ScaleY(14.0f));
        }

        f = skyMenuOptions.Blend(CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds);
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
                    menuOffsetX = skyMenuOptions.reduceMotion ? 0.0f : std::max(0.0f, menuOffsetX - (CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds) * skyMenuOptions.animationSpeed);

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
                    menuOffsetX = skyMenuOptions.reduceMotion ? DEFAULT_SCREEN_WIDTH : std::min(DEFAULT_SCREEN_WIDTH, menuOffsetX + (CTimer::m_snTimeInMillisecondsPauseMode - previousTimeInMilliseconds) * skyMenuOptions.animationSpeed);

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
                res = ProcessMenuOptions(_this, arrows, &back, enter);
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

const plugin::char_t* SkyUI::ProcessMenuOptionsStrings(CMenuManager* _this, int32_t i) {
        const plugin::char_t* str = nullptr, *out = nullptr;
        int32_t action = aScreens[_this->m_nCurrentMenuPage].m_aEntries[i].m_nAction;
#ifdef GTASA
        static std::string aspectLabel;
#endif

        currentEntryOnLoopHackyHacky = i;


        switch (action) {
            case MENUACTION_CONTROLLER_CONFIG:
                if (!Input::ControllerSystemAvailable()) { str = GXTConfig::Get("SK_NOGI"); break; }
#ifdef GTASA
                str = plugin::FormatStatic("%s %d", GXTConfig::Get("FEC_SET"), prefsConfigSetup + 1);
#else
                str = plugin::FormatStatic(L"%ls %d", GXTConfig::Get("FEC_SET"), prefsConfigSetup + 1);
#endif
                break;
            case MENUACTION_CONTROLLER_DISPLAY:
                str = prefsDisplayOnFootInCar ? GXTConfig::Get("FEC_INC") : GXTConfig::Get("FEC_ONF");
                break;
            case MENUACTION_CONTROLLER_VIBRATION:
                if (!Input::ControllerSystemAvailable()) { str = GXTConfig::Get("SK_NOGI"); break; }
                str = prefsVibration ? GXTConfig::Get("FEM_ON") : GXTConfig::Get("FEM_OFF");
                break;
#ifdef GTASA
            case MENUACTION_SKYUI_CONTROLLER_TYPE:
                str = HelpPrompts::controllerPlayStationButtons ? "PLAYSTATION" : "XBOX";
                break;
#endif
#ifdef GTASA
            case MENUACTION_SKYUI_ASPECT:
                aspectLabel = menuSettings.GetFormattedValue(4);
                str = aspectLabel.c_str();
                break;
#endif
            case MENUACTION_CHANGELANG:
                switch (_this->m_nPrefsLanguage) {
                    case 1:
                        str = GXTConfig::Get("FEL_FRE");
                        break;
                    case 2:
                        str = GXTConfig::Get("FEL_GER");
                        break;
                    case 3:
                        str = GXTConfig::Get("FEL_ITA");
                        break;
                    case 4:
                        str = GXTConfig::Get("FEL_SPA");
                        break;
                    default:
                        str = GXTConfig::Get("FEL_ENG");
                        break;
                }
                break;
            default:
                out = menuOptionStringCallbacks.Invoke(action);
                if (out) str = out;
                break;
        }

        return str;
    }


SkyUI::SkyUI() {
        std::string iniName;

        // Every inherited hook below uses the 1.0 address map.
        if (!plugin::IsSupportedGameVersion()) return;
        iniName = PLUGIN_FILENAME;
        iniName = iniName.substr(0, iniName.find_last_of('.')) + ".ini";
        skyMenuOptions.Load(PLUGIN_PATH(iniName.c_str()));
#if defined(GTASA)
        Gallery::ReloadDeleteCursorSettings();
        Gallery::ReloadTopRowSettings();
        Gallery::ReloadPositionSettings();
#endif
        if (!skyMenuOptions.enabled) return;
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
