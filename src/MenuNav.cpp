#include "MenuNav.h"
#include "SkyUI.h"
#include "Skins.h"

static void StepTabHorizontal(CMenuManager* _this, int32_t tab, int firstTab, int lastTab, int step) {
    while (true) {
        if (step < 0)
            tab = (tab == firstTab) ? lastTab : (tab - 1);
        else
            tab = (tab == lastTab) ? firstTab : (tab + 1);

        if (Renderer::IsTabAvailable(_this, tab))
            break;
    }
    MenuNav::SwitchTab(_this, static_cast<uint8_t>(tab));
}

void MenuNav::UpdateMouse(CMenuManager* _this) {
        CPad* pad = nullptr;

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

        pad = CPad::GetPad(0);
        if (Input::GetLeft() ||
            Input::GetRight() ||
            Input::GetUp() ||
            Input::GetDown() ||
            Input::GetEsc() ||
            Input::GetEnter() ||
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

uint8_t MenuNav::GetTargetPage() {
        uint8_t targetPage = SkyUI::tabs.at(SkyUI::currentTab).targetPage;

        if (SkyUI::saveMenuActive && targetPage == MENUPAGE_NEW_GAME) {
#ifdef GTA3
            targetPage = MENUPAGE_SAVE;
#elif defined(GTAVC)
            targetPage = MENUPAGE_CHOOSE_SAVE_SLOT;
#elif defined(GTASA)
            targetPage = MENUPAGE_CHOOSE_SAVE_SLOT;
#endif
        }

        return targetPage;
    }

uint8_t MenuNav::CheckHover(CMenuManager* _this, float x1, float x2, float y1, float y2) {
        uint8_t result = 0;

        if (!_this->m_bShowMouse)
            return 0;

        if (_this->m_nMousePosX > x1 && _this->m_nMousePosX < x2 &&
            _this->m_nMousePosY > y1 && _this->m_nMousePosY < y2) {
            result = 1;

            if (Input::GetLMBPressed())
                result = 3;

            if (Input::GetLMB())
                result = 2;
        }

        return result;
    }

void MenuNav::SwitchMenuPage(CMenuManager* _this, int32_t page, bool refresh) {
#if SKYUI_IS_LCS || defined(GTAVC)
        CPlayerPed* playa = nullptr;
        CBaseModelInfo* mi = nullptr;
        RpClump* clump = nullptr;
#endif

        if (page < 0 || page >= NUM_MENU_PAGES) return;
        _this->m_nPreviousMenuPage = _this->m_nCurrentMenuPage;
        _this->m_nCurrentMenuPage = page;
        _this->m_nCurrentMenuEntry = 0;

#if SKYUI_IS_LCS || defined(GTAVC)
        Skins::currPlayerSkinPage = 0;
        Skins::currPlayerSkin = 0;
#endif

#ifdef GTAVC
        _this->m_nOptionHighlightTransitionBlend = 0;
        UpdateBackPoly(_this);
#endif

#if SKYUI_IS_LCS
        _this->m_nMenuFadeAlpha = 255;
#endif

#if (defined(GTA3) && !SKYUI_IS_LCS) || defined(GTAVC)
        if (refresh) {
            _this->m_nMenuFadeAlpha = 0;
        }
#endif

#if SKYUI_IS_LCS || defined(GTAVC)
        if (page == MENUPAGE_SKIN_SELECT && !SkyUI::playerSkinInitialised) {
            playa = FindPlayerPed();

            if (!gpPlayerClump && playa) {
                mi = CModelInfo::GetModelInfo("player", 0);
                if (mi) {
                    clump = (RpClump*)mi->CreateInstance();
                    if (clump) {
                        CWorld::Players[0].LoadPlayerSkin();

                        SkyUI::previousFOV = CDraw::ms_fFOV;
                        CDraw::ms_fFOV = 40.0f;

                        RpAnimBlendClumpInit(clump);
                        CAnimManager::AddAnimation(clump, playa->m_nAnimGroupId, 3);
                        gpPlayerClump = clump;
                    }
                }
            }

            _this->m_bSkinsEnumerated = false;
            Skins::playerRotation = -25.0f;
            Skins::playerRotationLerp = -25.0f;
            Skins::playerZoom = 1.0f;
            Skins::playerZoomLerp = 1.0f;
            SkyUI::playerSkinInitialised = true;
        }

        if (page != MENUPAGE_SKIN_SELECT && SkyUI::playerSkinInitialised) {
            if (gpPlayerClump) {
                RpClumpDestroy(gpPlayerClump);
                gpPlayerClump = nullptr;
            }
            CDraw::ms_fFOV = SkyUI::previousFOV;

            SkyUI::playerSkinInitialised = false;
        }
#endif
    }

#ifdef GTAVC
void MenuNav::UpdateBackPoly(CMenuManager* _this) {
        float me = 16.0f, x = 0.0f, y = 0.0f, halfw = 0.0f, halfh = 0.0f;
        float topOffset = 24.0f, bottomOffset = 58.0f, leftRightOffset = 16.0f;

        if (!SkyUI::updateBackPoly)
            return;

        x = DEFAULT_SCREEN_WIDTH / 2;
        y = DEFAULT_SCREEN_HEIGHT / 2;
        halfw = (DEFAULT_SCREEN_WIDTH - 64.0f) / 2;
        halfh = (DEFAULT_SCREEN_HEIGHT - 64.0f) / 2;

        SkyUI::tempBackgroundPoly.x1 = (x - halfw + leftRightOffset - plugin::RandomNumberInRange(-me / 2, me / 2));  SkyUI::tempBackgroundPoly.x2 = (x + halfw - leftRightOffset + plugin::RandomNumberInRange(-me / 2, me / 2));
        SkyUI::tempBackgroundPoly.y1 = (y - halfh + topOffset - plugin::RandomNumberInRange(-me / 2, me / 2));  SkyUI::tempBackgroundPoly.y2 = (y - halfh + topOffset - plugin::RandomNumberInRange(-me / 2, me / 2));

        SkyUI::tempBackgroundPoly.x3 = (x - halfw + leftRightOffset - plugin::RandomNumberInRange(-me / 2, me / 2));  SkyUI::tempBackgroundPoly.x4 = (596.0f);
        SkyUI::tempBackgroundPoly.y3 = (y + halfh - bottomOffset + plugin::RandomNumberInRange(-me / 2, me / 2));  SkyUI::tempBackgroundPoly.y4 = (366.0f);

        SkyUI::updateBackPoly = false;
    }
#endif

void MenuNav::SwitchTab(CMenuManager* _this, uint8_t tab) {
        if (!Renderer::IsTabAvailable(_this, tab))
            return;

        EscTab(_this, false);

        SkyUI::currentInput = SkyUI::INPUT_TAB;
        SkyUI::currentTab = tab;
#if defined(GTA3) || defined(GTAVC)
        DMAudio.PlayFrontEndSound(SkyUI::FE_SOUND_SWITCH, 0);
#elif defined(GTASA)
        AudioEngine.ReportFrontendAudioEvent(SkyUI::FE_SOUND_SWITCH, 0.0f, 1.0f);
#endif
#ifdef GTAVC
        SkyUI::updateBackPoly = true;
        SkyUI::updateItemPoly = true;
#endif

#ifdef GTAVC
        SkyUI::RestoreAllScreenHacks(_this, true);
#endif
    }

void MenuNav::EnterTab(CMenuManager* _this, int32_t i, bool playSound) {
        if (SkyUI::saveMenuActive)
            return;

        if (i != -1 && !Renderer::IsTabAvailable(_this, i)) return;
        if (i != -1)
            SkyUI::currentTab = i;
        else
            i = SkyUI::currentTab;

#ifdef GTA3
#elif defined(GTAVC)
        if (i == SkyUI::TAB_BRI)
            return;
#elif defined(GTASA)
        if (i == SkyUI::TAB_GAL) {
            if (Gallery::numGalleryPhotos <= 0)
                return;
            else {
                Gallery::scanGalleryPhotos = true;
            }
        }
#endif

        SwitchMenuPage(_this, GetTargetPage(), false);
        _this->m_nCurrentMenuEntry = 0;
        _this->m_nHoverOption = 0;

        SkyUI::currentInput = SkyUI::INPUT_STANDARD;

        if (i == SkyUI::TAB_AUD) {
#if defined(GTA3) || defined(GTAVC)
            DMAudio.PlayFrontEndTrack(_this->m_nPrefsRadioStation, 1);
#elif defined(GTASA)
            AudioEngine.StartRadio(_this->m_nPrefsRadioStation, 0);
#endif
        }

        if (playSound) {
#if defined(GTA3) || defined(GTAVC)
            DMAudio.PlayFrontEndSound(SkyUI::FE_SOUND_ENTER, 0);
#elif defined(GTASA)
            AudioEngine.ReportFrontendAudioEvent(SkyUI::FE_SOUND_ENTER, 0.0f, 1.0f);
#endif
        }
#ifdef GTAVC
        SkyUI::updateItemPoly = true;
#endif
        SkyUI::previousMenuEntry = -1;
        SkyUI::justEnteredTab = true;
    }

void MenuNav::EscTab(CMenuManager* _this, bool playSound) {
#ifdef GTASA
        // SKYUI_V254_ADVANCED_BACK_TO_DISPLAY
        // OG mode only: Advanced Settings belongs to Display, not the tab bar.
        if (SkyUI::skyOgTab && SkyUI::currentInput == SkyUI::INPUT_STANDARD &&
            _this->m_nCurrentMenuPage == MENUPAGE_DISPLAY_ADVANCED) {
            _this->SwitchToNewScreen(MENUPAGE_DISPLAY_SETTINGS);
            _this->m_nCurrentMenuEntry = 0;
            _this->m_nHoverOption = 0;
            SkyUI::currentTab = SkyUI::TAB_DIS;
            SkyUI::currentInput = SkyUI::INPUT_STANDARD;
            SkyUI::previousMenuPage = MENUPAGE_DISPLAY_SETTINGS;
            SkyUI::previousMenuEntry = -1;
            SkyUI::justEnteredTab = true;
            if (playSound) {
                AudioEngine.ReportFrontendAudioEvent(SkyUI::FE_SOUND_BACK, 0.0f, 1.0f);
            }
            SkyUI::ClearInput();
            return;
        }
#endif
#ifdef GTASA
        // SKYUI_GALLERY_FULLVIEW2_V207_BACK
        // Full View 2 -> Full View 1; the next BACK goes to thumbnails.
        if (_this->m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY &&
            SkyUI::currentInput == SkyUI::INPUT_STANDARD && Gallery::galleryFullView2 &&
            !Gallery::cameraPreviewActive) {
            Gallery::galleryFullView2 = false;
            Gallery::galleryFullView = true;
            if (playSound)
                AudioEngine.ReportFrontendAudioEvent(SkyUI::FE_SOUND_BACK, 0.0f, 1.0f);
            SkyUI::ClearInput();
            return;
        }
#endif
#if defined(GTASA)
        // SKYUI_GALLERY_NOGRID_BACK_V215
        // No-grid Full View 1 has no thumbnail level to return to.
        // Let the normal EscTab() path switch to SkyUI's tab menu.
        if (_this->m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY &&
            SkyUI::currentInput == SkyUI::INPUT_STANDARD && Gallery::galleryFullView &&
            !Gallery::galleryFullView2 && !skyMenuOptions.tileGallery &&
            !Gallery::cameraPreviewActive) {
            Gallery::galleryFullView = false;
            Gallery::galleryFullView2 = false;
            // Fall through to the normal tab-menu exit; do not return here.
        }
        // SKYUI_GALLERY_V3
        // Back from full photograph returns to the thumbnail grid.
        if (_this->m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY &&
            SkyUI::currentInput == SkyUI::INPUT_STANDARD &&
            Gallery::galleryFullView) {
            if (Gallery::cameraPreviewActive && Gallery::cameraPreviewOpenedFrontend) {
                Gallery::cameraPreviewActive = false;
                Gallery::cameraPreviewOpenedFrontend = false;
                Gallery::cameraPreviewStartupRequested = false;
                Gallery::cameraPreviewPending = false;
                Gallery::cameraPreviewPendingPath.clear();

                Gallery::galleryFullView = false;
                Gallery::Shutdown();
                Gallery::scanGalleryPhotos = true;

                SkyUI::ChangeState(SkyUI::STATE_CLOSING);
                SkyUI::ClearInput();
                return;
            }

            Gallery::cameraPreviewActive = false;
            Gallery::galleryFullView = false;
            Gallery::galleryFullView2 = false;
            if (playSound)
                AudioEngine.ReportFrontendAudioEvent(SkyUI::FE_SOUND_BACK, 0.0f, 1.0f);
            return;
        }
        if (AudioEngine.IsRadioRetuneInProgress())
            return;
#endif

        if (SkyUI::saveMenuActive) {
            SkyUI::ChangeState(SkyUI::STATE_CLOSING);
            return;
        }

        SkyUI::currentInput = SkyUI::INPUT_TAB;
        if (playSound)
            SkyUI::ClearInput();

#ifdef GTASA
        if (SkyUI::currentTab == SkyUI::TAB_GAL) {
            Gallery::Shutdown();
            Gallery::scanGalleryPhotos = true;
        }
#endif

        if (_this->m_nCurrentMenuPage == MENUPAGE_SOUND_SETTINGS) {
#if defined(GTA3) || defined(GTAVC)
            DMAudio.StopFrontEndTrack();
#elif defined(GTASA)
            AudioEngine.RetuneRadio(_this->m_nPrefsRadioStation);
            AudioEngine.StopRadio(0, 0);
#endif
        }

        if (playSound) {
#if defined(GTA3) || defined(GTAVC)
            DMAudio.PlayFrontEndSound(SkyUI::FE_SOUND_BACK, 0);
#elif defined(GTASA)
            AudioEngine.ReportFrontendAudioEvent(SkyUI::FE_SOUND_BACK, 0.0f, 1.0f);
#endif
        }
#ifdef GTAVC
        SkyUI::updateItemPoly = true;
#endif
        SkyUI::previousMenuEntry = -1;
        SkyUI::justEnteredTab = false;
    }

#if defined(GTASA)
bool MenuNav::TryStartResume(CMenuManager* _this) {
        const CPad* pad = CPad::GetPad(0);
        const bool down = pad && pad->NewState.Start;

        const bool ready =
            SkyUI::menuActive &&
            _this->m_bMenuActive &&
            !_this->m_bGameNotLoaded &&
            !_this->m_bSaveMenuActive &&
            !SkyUI::saveMenuActive &&
            !SkyUI::SettingsActive() &&
            SkyUI::menuState == SkyUI::STATE_IDLE &&
            !_this->m_bStartUpFrontEndRequested &&
            !_this->m_bShutDownFrontEndRequested &&
            
            
            !SkyUI::saveTabInputBlockedFrame &&
            
            /* V233: ordinary Gallery views permitted */
            Input::gInputPad &&
            GInputIsConnected(Input::gInputPad);

        if (!down && !SkyUI::startResumeArmed &&
            _this->m_bMenuActive &&
            !_this->m_bGameNotLoaded &&
            SkyUI::menuState == SkyUI::STATE_IDLE) {
            SkyUI::startResumeArmed = true;
        }

        const bool edge = down && !pad->OldState.Start;

        if (!SkyUI::startResumeArmed || !edge || !ready)
            return false;

        if (!SkyUI::StartResumeBridgeEnabled()) {
            return false;
        }

        SkyUI::startResumeArmed = false;
        SkyUI::ChangeState(SkyUI::STATE_CLOSING);
        return true;
    }
#endif

void MenuNav::UpdateTab(CMenuManager* _this) {
        int firstTab = 0, lastTab = static_cast<int>(SkyUI::tabs.size()) - 1;
        int32_t tab = SkyUI::currentTab;
        uint8_t hover = 0;
#ifdef GTASA
        std::vector<int32_t> visibleTabs;
        int32_t firstRowCount = 0, secondRowCount = 0, visibleIndex = -1, targetIndex = -1, column = 0, i = 0;
#endif

#ifdef GTASA
        _this->m_bStandardInput = false;
#endif

#if defined(GTAVC) || SKYUI_IS_LCS
        if (!_this->m_bGameNotLoaded) {
            if (SkyUI::currentTab >= SkyUI::TAB_MAP && SkyUI::currentTab <= SkyUI::TAB_STA) {
                firstTab = SkyUI::TAB_MAP;
                lastTab = SkyUI::TAB_STA;
            } else if (SkyUI::currentTab >= SkyUI::TAB_CON && SkyUI::currentTab <= SkyUI::TAB_PS) {
                firstTab = SkyUI::TAB_CON;
                lastTab = SkyUI::TAB_PS;
            }
        }
#elif defined(GTASA)
        if (!_this->m_bGameNotLoaded) {
            firstTab = SkyUI::TAB_SAV;
            lastTab = SkyUI::skyOgTab ? SkyUI::TAB_DIS : SkyUI::TAB_GRA;
        }
#endif

        if (Input::GetLeft())
            StepTabHorizontal(_this, tab, firstTab, lastTab, -1);
        else if (Input::GetRight())
            StepTabHorizontal(_this, tab, firstTab, lastTab, 1);

#if defined(GTAVC) || defined(GTASA) || SKYUI_IS_LCS
#ifdef GTASA
        if (Input::GetUp() || Input::GetDown()) {
            visibleTabs.reserve(SkyUI::tabs.size());
            for (i = 0; i < static_cast<int32_t>(SkyUI::tabs.size()); ++i) {
                if (Renderer::IsTabAvailable(_this, i))
                    visibleTabs.push_back(i);
            }

            firstRowCount = SkyUI::skyOgTab
                ? static_cast<int32_t>(std::min<size_t>(visibleTabs.size(), 4))
                : ((visibleTabs.size() <= 5) ? 3 : 5);
            secondRowCount = static_cast<int32_t>(visibleTabs.size()) - firstRowCount;

            for (i = 0; i < static_cast<int32_t>(visibleTabs.size()); ++i) {
                if (visibleTabs[i] == SkyUI::currentTab) {
                    visibleIndex = i;
                    break;
                }
            }

            if (visibleIndex >= 0 && secondRowCount > 0) {
                if (Input::GetDown() && visibleIndex < firstRowCount) {
                    column = visibleIndex;
                    targetIndex = firstRowCount + std::min(column, secondRowCount - 1);
                } else if (Input::GetUp() && visibleIndex >= firstRowCount) {
                    column = visibleIndex - firstRowCount;
                    targetIndex = std::min(column, firstRowCount - 1);
                }

                if (targetIndex >= 0 && targetIndex < static_cast<int32_t>(visibleTabs.size()))
                    SwitchTab(_this, visibleTabs[targetIndex]);
            }
        }
#else
        if (!_this->m_bGameNotLoaded) {
            if (Input::GetDown() || Input::GetUp()) {
                switch (SkyUI::currentTab) {
                case 0: tab = 4; break;
                case 1: tab = 5; break;
                case 2: tab = 6; break;
                case 3: tab = SkyUI::NUM_TABS - 1; break;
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

        if (_this->m_nCurrentMenuPage != GetTargetPage()) {
            SwitchMenuPage(_this, GetTargetPage(), true);
        } else {
            if (Input::GetEnter())
                EnterTab(_this);
            else if ((Input::GetEsc() || Input::GetEscGamePadOnly()) && !_this->m_bGameNotLoaded)
                SkyUI::ChangeState(SkyUI::STATE_CLOSING);
        }

        hover = GetCheckHoverForStandardInput(_this);
        if (_this->m_bShowMouse && hover == 2)
            EnterTab(_this, SkyUI::currentTab, true);
    }

uint8_t MenuNav::GetCheckHoverForStandardInput(CMenuManager* _this) {
        float x1 = 0.0f, x2 = 0.0f, y1 = 0.0f, y2 = 0.0f;

        if (SkyUI::justEnteredTab)
            return false;

#if defined(_MSC_VER) && !defined(__clang__)
#pragma comment(linker, "/EXPORT:SkyUI::GetCheckHoverForStandardInput=" __FUNCDNAME__)
#endif
#if (defined(GTA3) && !SKYUI_IS_LCS) || defined(GTAVC)
        x1 = ScaleXKeepCentered(32.0f);
        x2 = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 32.0f);
        y1 = ScaleY(32.0f);
        y2 = ScaleY(DEFAULT_SCREEN_HEIGHT - 32.0f - 92.0f);
#elif defined(GTASA) || SKYUI_IS_LCS
        x1 = 0.0f;
        x2 = SCREEN_WIDTH;
        y1 = 0.0f;
        y2 = ScaleY(DEFAULT_SCREEN_HEIGHT - 92.0f);

        if ((_this->m_nCurrentMenuPage == MENUPAGE_MAP || _this->m_nCurrentMenuPage == MENUPAGE_CHOOSE_SAVE_SLOT) && SkyUI::currentInput != SkyUI::INPUT_TAB)
            y2 = ScaleY(DEFAULT_SCREEN_HEIGHT);
#endif

        if (_this->m_nCurrentMenuPage == MENUPAGE_KEYBOARD_CONTROLS)
            return true;

        return _this->m_bShowMouse ? (CheckHover(_this, x1, x2, y1, y2)) : true;
    }

void MenuNav::UpdateStandard(CMenuManager* _this) {
        size_t i = 0;

#ifdef GTASA
        _this->m_bStandardInput = true;
#endif

        if (SkyUI::previousMenuPage != _this->m_nCurrentMenuPage) {
            SkyUI::previousMenuPage = _this->m_nCurrentMenuPage;

#ifdef GTAVC
            SkyUI::updateItemPoly = true;
#endif
            SkyUI::justEnteredTab = false;
        }

        if (!SkyUI::saveMenuActive) {
            for (i = 0; i < SkyUI::tabs.size(); ++i) {
                if (SkyUI::tabs[i].targetPage == _this->m_nCurrentMenuPage) {
                    SkyUI::currentTab = static_cast<uint8_t>(i);
                    break;
                }
            }
        }

        if (_this->m_nCurrentMenuPage != GetTargetPage()
#ifdef GTAVC
            || SkyUI::IsCurrentScreenCustom(_this)
#endif
            ) {
#ifdef GTAVC
            if (Input::GetEsc() && SkyUI::IsCurrentScreenCustom(_this))
                SkyUI::RestoreAllScreenHacks(_this, true);
#endif
        }
        else {
            if (Input::GetEsc()) {
                EscTab(_this);
            }
            // Stats Enter/A stays in standard input so the active highlight is preserved.
        }
    }

