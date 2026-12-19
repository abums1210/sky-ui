#include "Input.h"
#include "SkyUI.h"

static bool StickHeld(int val, int dir) {
        int threshold = Settings::controller.deadZoneThreshold;

        if (!Settings::controller.leftStickNavigationInMenu)
            return false;
        return dir < 0 ? (val < -threshold) : (val > threshold);
    }

static bool StickEdge(int newVal, int oldVal, int dir) {
        int threshold = Settings::controller.deadZoneThreshold;

        if (!Settings::controller.leftStickNavigationInMenu)
            return false;
        return dir < 0
            ? (newVal < -threshold && oldVal >= -threshold)
            : (newVal > threshold && oldVal <= threshold);
    }

bool Input::ShowControllerPrompts() {
        return Settings::ControllerPrompts(HasPadInHands());
    }

bool Input::ShowControllerNavigationPrompts() {
        // Navigation artwork only:
        //   0 = Automatic  -> follow physical controller state
        //   1 = PC         -> force PC navigation artwork
        //   2 = Controller -> force controller navigation artwork
        switch (Settings::ui.promptMode) {
        case 1:
            return false;
        case 2:
            return true;
        case 0:
        default:
            return HasPadInHands();
        }
    }

bool Input::HasNativePadActivity() {
        return false;
    }

bool Input::ControllerSystemAvailable() {
        IGInputPad* pad = nullptr;
        bool loaded = false;

        if (!gInputChecked) {
            gInputChecked = true;
            loaded = GInput_Load(&pad);
            if (loaded && pad)
                gInputPad = pad;
        }

        return gInputPad != nullptr;
    }

bool Input::CameraHeld() {
        CPlayerPed* player = nullptr;
        int slot = 0;

        player = FindPlayerPed();
        if (!player) return false;
        slot = static_cast<int>(player->m_nSelectedWepSlot);
        return slot >= 0 && slot < 13 && player->m_aWeapons[slot].m_eWeaponType == 43;
    }

bool Input::HasPadInHands() {
        bool apiReady = false, connected = false, lastInputWasPad = false, result = false;

        apiReady = ControllerSystemAvailable();
        connected = apiReady && GInputIsConnected(gInputPad);
        lastInputWasPad = connected && GInputHasPad(gInputPad);
        result = connected && lastInputWasPad;
        return result;
    }

bool Input::GetWheelUp() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewMouseControllerState.wheelUp && !pad->OldMouseControllerState.wheelUp);
    }

bool Input::GetWheelDown() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewMouseControllerState.wheelDown && !pad->OldMouseControllerState.wheelDown);
    }

bool Input::GetLeft() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.DPadLeft && !pad->OldState.DPadLeft) ||
            (pad->NewKeyState.left && !pad->OldKeyState.left) ||
            StickEdge(pad->NewState.LeftStickX, pad->OldState.LeftStickX, -1);
    }

bool Input::GetRight() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.DPadRight && !pad->OldState.DPadRight) ||
            (pad->NewKeyState.right && !pad->OldKeyState.right) ||
            StickEdge(pad->NewState.LeftStickX, pad->OldState.LeftStickX, 1);
    }

bool Input::GetUp() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.DPadUp && !pad->OldState.DPadUp) ||
            (pad->NewKeyState.up && !pad->OldKeyState.up) ||
            StickEdge(pad->NewState.LeftStickY, pad->OldState.LeftStickY, -1);
    }

bool Input::GetUpPressed() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.DPadUp) || (pad->NewKeyState.up) || StickHeld(pad->NewState.LeftStickY, -1);
    }

bool Input::GetDown() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.DPadDown && !pad->OldState.DPadDown) ||
            (pad->NewKeyState.down && !pad->OldKeyState.down) ||
            StickEdge(pad->NewState.LeftStickY, pad->OldState.LeftStickY, 1);
    }

bool Input::GetDownPressed() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.DPadDown) || (pad->NewKeyState.down) || StickHeld(pad->NewState.LeftStickY, 1);
    }

bool Input::GetEnter() {
        CPad* pad = CPad::GetPad(0);
        return (pad->NewState.ButtonCross && !pad->OldState.ButtonCross) || (pad->NewKeyState.extenter && !pad->OldKeyState.extenter) || (pad->NewKeyState.enter && !pad->OldKeyState.enter);
    }

bool Input::GetEscGamePadOnly() {
#ifdef GTASA
        return false;
#else
        CPad* pad = CPad::GetPad(0);
        return pad->NewState.Start && !pad->OldState.Start;
#endif
    }

bool Input::GetLMBPressed() {
        CPad* pad = CPad::GetPad(0);
        return pad->NewMouseControllerState.lmb;
    }

bool Input::GetLMB() {
        CPad* pad = CPad::GetPad(0);
#if defined(GTASA) || defined(GTAVC)
        return !pad->NewMouseControllerState.lmb && pad->OldMouseControllerState.lmb;
#else
        return pad->NewMouseControllerState.lmb && !pad->OldMouseControllerState.lmb;
#endif
    }

bool Input::GetEsc() {
        CPad* pad = CPad::GetPad(0);
        bool back = (!pad->NewState.ButtonTriangle && pad->OldState.ButtonTriangle);

        if (SkyUI::prefsConfigSetup == PAD_IV_CONTROLS_MODE) {
            back = (!pad->NewState.ButtonCircle && pad->OldState.ButtonCircle);
        }

        return back || (pad->NewKeyState.esc && !pad->OldKeyState.esc);
    }

bool Input::ProcessControllerSettings(CMenuManager* menu) {
        CPad* pad = nullptr;
        int page = 0, count = 0, navigation = 0, first = 0, edit = 0, i = 0;
        bool displayPage = false, ownToggle = false;
        float y = 0.0f;
        SettingsPanel& settings = SkyUI::menuSettings;

        pad = CPad::GetPad(0);
        page = menu->m_nCurrentMenuPage;

        if (SkyUI::menuSettings.active && page != SkyUI::settingsOwnerPage) {
            SkyUI::menuSettings.active = false;
            SkyUI::settingsNavigation.Reset();
            return false;
        }

        displayPage = page == MENUPAGE_DISPLAY_SETTINGS;

        if (!displayPage && !SkyUI::menuSettings.active)
            return false;

        MenuNav::UpdateMouse(menu);

        ownToggle = pad->NewKeyState.FKeys[6] && !pad->OldKeyState.FKeys[6];

        if (ownToggle && SkyUI::currentInput == SkyUI::INPUT_STANDARD) {
            if (SkyUI::menuSettings.active) {
                SkyUI::menuSettings.active = false;
                SkyUI::settingsNavigation.Reset();
            } else {
                SkyUI::menuSettings.active = true;
                SkyUI::settingsOwnerPage = page;
                SkyUI::settingsNavigation.Reset();
            }

            SkyUI::ClearInput();
            return true;
        }

        if (!SkyUI::menuSettings.active)
            return false;

        if (GetEsc() || GetEscGamePadOnly()) {
            SkyUI::menuSettings.active = false;
            SkyUI::settingsNavigation.Reset();
            SkyUI::ClearInput();
            return true;
        }

        if ((pad->NewKeyState.home && !pad->OldKeyState.home) ||
            (pad->NewState.ButtonSquare && !pad->OldState.ButtonSquare)) {
            SkyUI::menuSettings.RestoreSelected();
            return true;
        }

        count = static_cast<int>(settings.options.size());

        navigation =
            SkyUI::settingsNavigation.Update(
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

        first = settings.selection / 7 * 7;

        edit =
            navigation == 1 ? -1 :
            navigation == 2 || GetEnter() ? 1 : 0;

        if (SkyUI::settingsNavigation.Repeated() &&
            !settings.CanHoldToRepeat(settings.selection))
            edit = 0;

        if (menu->m_bShowMouse) {
            for (i = first; i < std::min(first + 7, count); ++i) {
                y = ScaleY(116.0f + (i - first) * 30.0f);

                if (MenuNav::CheckHover(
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

            if (MenuNav::CheckHover(
                    menu,
                    ScaleXKeepCentered(52.0f),
                    ScaleXKeepCentered(174.0f),
                    ScaleY(337.0f),
                    ScaleY(354.0f)
                ) == 2)
                settings.MoveSelection(-1, true);

            if (MenuNav::CheckHover(
                    menu,
                    ScaleXKeepCentered(440.0f),
                    ScaleXKeepCentered(588.0f),
                    ScaleY(337.0f),
                    ScaleY(354.0f)
                ) == 2)
                settings.MoveSelection(1, true);

            if (MenuNav::CheckHover(
                    menu,
                    ScaleXKeepCentered(52.0f),
                    ScaleXKeepCentered(190.0f),
                    ScaleY(383.0f),
                    ScaleY(401.0f)
                ) == 2) {

                SkyUI::menuSettings.active = false;
                SkyUI::settingsNavigation.Reset();
                SkyUI::ClearInput();
                return true;
            }
        }

        if (edit)
            settings.StepSelectedOption(edit);

#ifdef GTAVC
        SkyUI::updateItemPoly = true;
        SkyUI::updateBackPoly = true;
#endif

        SkyUI::previousTimeInMilliseconds =
            CTimer::m_snTimeInMillisecondsPauseMode;

        return true;
    }

void Input::DrawControllerSettings(CMenuManager*) {
        SettingsPanel& settings = SkyUI::menuSettings;
        int count = 0, first = 0, i = 0;
        float y = 0.0f;
        std::string label;

        CFont::SetAlphaFade(255.0f);
        CFont::SetSlant(0.0f);
#ifdef GTASA
        CFont::SetJustify(false);
        CFont::SetEdge(0);
#else
        CFont::SetJustifyOff();
#endif
        CSprite2d::DrawRect(CRect(0, 0, SCREEN_WIDTH, SkyUI::menuSettings.active ? float(SCREEN_HEIGHT) : ScaleY(404.0f)), CRGBA(14, 18, 25, 255));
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
        Renderer::PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(68.0f), "SkyUI options");

        count = static_cast<int>(settings.options.size());
        first = settings.selection / 7 * 7;
        for (i = first; i < std::min(first + 7, count); ++i) {
            y = ScaleY(116.0f + (i - first) * 30.0f);
            if (i == settings.selection)
                CSprite2d::DrawRect(CRect(ScaleXKeepCentered(46.0f), y - ScaleY(3.0f), ScaleXKeepCentered(594.0f), y + ScaleY(25.0f)), CRGBA(45, 76, 106, 255));
            CFont::SetOrientation(ALIGN_LEFT);
            Renderer::PrintSettingsColumn(ScaleXKeepCentered(54.0f), y, settings.options[i].label, ScaleX(380.0f));
            label = settings.GetFormattedValue(i);
            CFont::SetOrientation(ALIGN_RIGHT);
            Renderer::PrintSettingsColumn(ScaleXKeepCentered(566.0f), y, label, ScaleX(86.0f));
            CFont::SetOrientation(ALIGN_LEFT);
            Renderer::PrintPlain(ScaleXKeepCentered(454.0f), y, "-");
            Renderer::PrintPlain(ScaleXKeepCentered(576.0f), y, "+");
        }
            CFont::SetOrientation(ALIGN_LEFT);
            CFont::SetScale(ScaleX(0.30f), ScaleY(0.65f));
            Renderer::PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(337.0f), "< Previous page");
            Renderer::PrintPlain(ScaleXKeepCentered(240.0f), ScaleY(337.0f), "Page " + std::to_string(first / 7 + 1) + " / " + std::to_string((count + 6) / 7));
            Renderer::PrintPlain(ScaleXKeepCentered(440.0f), ScaleY(337.0f), "Next page >");
            Renderer::PrintPlain(ScaleXKeepCentered(210.0f), ScaleY(386.0f), settings.status);
        if (SkyUI::menuSettings.active) {
            CFont::SetScale(ScaleX(0.28f), ScaleY(0.65f));
            Renderer::PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(353.0f), ShowControllerPrompts() ?
                "Square/X: restore selected default" : "Home: restore selected default");
        }
        CFont::SetScale(ScaleX(0.32f), ScaleY(0.7f));
        Renderer::PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(369.0f), ShowControllerPrompts() ?
            "Stick / D-pad: edit   L1/R1: page   Back: close" : "Arrows: edit   Click -/+: adjust   PgUp/PgDn: page");
        Renderer::PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(386.0f), "< Back / Esc");
        if (SkyUI::menuSettings.active) {
            CFont::SetOrientation(ALIGN_LEFT);
            CFont::SetScale(ScaleX(0.5f * Settings::ui.tabScale), ScaleY(Settings::ui.tabScale));
            Renderer::PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(407.0f), "Menu text preview");
            CFont::SetScale(ScaleX(0.35f * Settings::ui.helpScale), ScaleY(0.7f * Settings::ui.helpScale));
            Renderer::PrintPlain(ScaleXKeepCentered(52.0f), ScaleY(437.0f), "Help text preview - changes apply immediately");
        }
    }

