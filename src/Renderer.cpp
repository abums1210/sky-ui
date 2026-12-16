#include "Renderer.h"
#include "SkyUI.h"
#include "Skins.h"

#ifdef GTASA
static void PrintHeaderTracked(float x, float y, const plugin::char_t* headerText, float spacing, float wordSpacing) {
    const unsigned char* p;
    plugin::char_t glyph[2] = { 0, 0 };

    if (spacing == 0.0f && wordSpacing == 1.0f) {
        CFont::PrintString(x, y, headerText);
        return;
    }

    // Match SkyUI's existing per-character tracking technique.
    for (p = reinterpret_cast<const unsigned char*>(headerText); *p; ++p) {
        // SKYUI_GOTHIC_WORD_SPACING_V1: advance explicitly for spaces in Gothic header tracking.
        if (*p == 0x20) {
            x += ScaleY(12.0f * wordSpacing);
            if (p[1] != 0)
                x += spacing;
            continue;
        }

        glyph[0] = static_cast<plugin::char_t>(*p);
        CFont::PrintString(x, y, glyph);
        x += CFont::GetStringWidth(glyph, false);

        if (p[1] != 0)
            x += spacing;
    }
}

static void ResetCameraPreviewState() {
    Gallery::cameraPreviewSaveSuccessActive = false;
    Gallery::cameraPreviewActive = false;
    Gallery::cameraPreviewPending = false;
    Gallery::cameraPreviewStartupRequested = false;
    Gallery::cameraPreviewOpenedFrontend = false;
    Gallery::cameraPreviewPendingPath.clear();
    Gallery::cameraSaveConfirmPath.clear();
}

static float GetSaRowWidth(CMenuManager* _this, int32_t firstVisible, int32_t wantedCount) {
    float width = 0.0f;
    int32_t visibleIndex = 0, added = 0;
    uint32_t i;
    const plugin::char_t* str;

    for (i = 0; i < SkyUI::tabs.size(); ++i) {
        if (!Renderer::IsTabAvailable(_this, i))
            continue;

        if (visibleIndex >= firstVisible && added < wantedCount) {
            str = GXTConfig::Get(SkyUI::tabs.at(i).str);

            if (added > 0)
                width += ScaleY(TABS_SPACING); // SKYUI_V268_UNIFORM_TAB_SPACING

            width += Renderer::SkyTabWidthFor(static_cast<int32_t>(i), str);
            ++added;
        }

        ++visibleIndex;

        if (added >= wantedCount)
            break;
    }

    return width;
}
#endif

#ifdef GTAVC
static void DrawPolyQuad(const CMenuPoly& pos, const CRGBA& color) {
    Draw2DPolygon(pos.x1, pos.y1, pos.x2, pos.y2, pos.x3, pos.y3, pos.x4, pos.y4, color);
}
#endif

void Renderer::DrawHeader(CMenuManager* _this) {
#ifdef GTASA
        float headerX, headerY, thickness, spacing;
        const plugin::char_t* headerText;
#endif
        if (SkyUI::SettingsActive())
            return;
#ifdef GTASA
        // V293: hide the gallery title on Full View 2 only.
        if (_this && _this->m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY &&
            Gallery::galleryFullView && Gallery::galleryFullView2 && !Gallery::cameraPreviewActive)
            return;
#endif
#ifdef GTA3
#if SKYUI_IS_LCS
        CFont::SetPropOn();
        CFont::SetBackgroundOff();
        CFont::SetCentreOff();
        CFont::SetRightJustifyOff();
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetDropShadowPosition(2);
        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));
        CFont::SetColor(CRGBA(219, 36, 38, SkyUI::GetAlpha()));
        CFont::SetFontStyle(2);
        CFont::SetScale(ScaleX(1.0f), ScaleY(1.8f));
        CFont::PrintString(ScaleX(26.0f + SkyUI::GetMenuOffsetX()), ScaleY(18.0f), UpperCase(GXTConfig::Get(SkyUI::tabs.at(SkyUI::currentTab).str)));
#else
        CFont::SetPropOn();
        CFont::SetBackgroundOff();
        CFont::SetCentreOff();
        CFont::SetRightJustifyOn();
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetDropShadowPosition(0);
        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));
        CFont::SetColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));
        CFont::SetFontStyle(2);

        if (_this->m_nCurrentMenuPage == MENUPAGE_KEYBOARD_CONTROLS) {
            CFont::SetScale(ScaleX(0.8f), ScaleY(1.2f));
            CFont::PrintString(SCREEN_WIDTH - ScaleX(44.0f + SkyUI::GetMenuOffsetX()), ScaleY(DEFAULT_SCREEN_HEIGHT - 74.0f), UpperCase(GXTConfig::Get(SkyUI::tabs.at(SkyUI::currentTab).str)));
        }
        else {
            CFont::SetScale(ScaleX(0.8f), ScaleY(1.2f));
            CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 44.0f + SkyUI::GetMenuOffsetX()), ScaleY(DEFAULT_SCREEN_HEIGHT - 74.0f), UpperCase(GXTConfig::Get(SkyUI::tabs.at(SkyUI::currentTab).str)));
        }
#endif
#elif defined(GTASA)
        if (!(_this->m_nCurrentMenuPage == MENUPAGE_MAP &&
              SkyUI::currentInput == SkyUI::INPUT_STANDARD) &&
            (NativePages::IsDeletePage(_this) || NativePages::IsCameraSuccessPage(_this) || NativePages::IsPhotoRemovedPage(_this) ||
             (SkyUI::KnownMenu(_this) && aScreens[_this->m_nCurrentMenuPage].m_ScreenName[0] != '\0'))) {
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
            CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));
            // SKYUI_GALLERY_HEADER_MOVE_GAP_V55: keep the normal Gallery page title color.
            CFont::SetColor(CRGBA(172, 203, 241, SkyUI::GetAlpha()));
            CFont::SetFontStyle(FONT_GOTHIC);
            // Keep Gothic header proportions stable on ultrawide displays.
            CFont::SetScale(ScaleY(skyMenuOptions.headerLayout.scaleX),
                            ScaleY(skyMenuOptions.headerLayout.scaleY));
            headerX = ScaleX(skyMenuOptions.headerLayout.positionX);
            headerY = ScaleY(skyMenuOptions.headerLayout.positionY);
            // SKYUI_GALLERY_V57_HEADER: only the redefine page gets its own heading.
            // Gallery stays Gallery; Delete Photo remains inside its confirmation.
            headerText =
                (NativePages::IsDeletePage(_this) || NativePages::IsCameraSuccessPage(_this) || NativePages::IsPhotoRemovedPage(_this))
                    ? NativePages::DeletePageText("FEP_QUI")
                    : (_this->m_nCurrentMenuPage == MENUPAGE_REDEFINE_CONTROLS
                        ? "Redefine Controls"
                        : GXTConfig::Get(aScreens[_this->m_nCurrentMenuPage].m_ScreenName));

            // SKYUI_V25_HEADER_RENDER
            thickness = skyMenuOptions.headerLayout.outlineThickness;
            spacing = ScaleX(skyMenuOptions.headerLayout.letterSpacing);

            if (!_this->m_bGameNotLoaded &&
                skyMenuOptions.headerLayout.outlineEnabled && thickness > 0.0f) {
                CFont::SetColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));

                PrintHeaderTracked(headerX - thickness, headerY, headerText, spacing, skyMenuOptions.headerLayout.wordSpacing);
                PrintHeaderTracked(headerX + thickness, headerY, headerText, spacing, skyMenuOptions.headerLayout.wordSpacing);
                PrintHeaderTracked(headerX, headerY - thickness, headerText, spacing, skyMenuOptions.headerLayout.wordSpacing);
                PrintHeaderTracked(headerX, headerY + thickness, headerText, spacing, skyMenuOptions.headerLayout.wordSpacing);
            }

            CFont::SetColor(CRGBA(172, 203, 241, SkyUI::GetAlpha()));
            PrintHeaderTracked(headerX, headerY, headerText, spacing, skyMenuOptions.headerLayout.wordSpacing);
        }
#endif
    }

#ifdef GTAVC
void Renderer::DrawTrapezoid() {
        CMenuPoly t = SkyUI::selectedItemPoly;

        SkyUI::Translate(t);
        Draw2DPolygon((t.x1), (t.y1),
            (t.x2), (t.y2),
            (t.x3), (t.y3),
            (t.x4), (t.y4), CRGBA(25, 130, 70, SkyUI::GetAlpha()));
    }

#endif
float Renderer::CalculateAlpha(float y, float startY, float endY) {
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
void Renderer::DrawStats(CMenuManager* _this) {
        int32_t numLines, i;
        float spacing, crimRaY, startY, endY, y, alpha;

        numLines = _this->CostructStatLine(99999);

        #ifdef GTASA
        CFont::SetBackground(false, false);
#else
        CFont::SetBackground(false);
#endif
        CFont::SetProportional(true);
        CFont::SetDropShadowPosition(1);
        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScale(ScaleX(CONSOLE_MENU_SCALE_X * 0.9f), ScaleY(CONSOLE_MENU_SCALE_Y * 0.9f));

        spacing = 20.0f;
        crimRaY = 64.0f;
        startY = crimRaY + 24.0f;
        endY = DEFAULT_SCREEN_HEIGHT - (startY + (spacing * 2));

        for (i = 1; i < numLines; i++) {
            _this->CostructStatLine(i);

            y = (startY + SkyUI::statsScrollY) + spacing * i;
            alpha = CalculateAlpha(y, startY, endY);

            CFont::SetColor(CRGBA(225, 225, 225, SkyUI::GetAlpha(255 * alpha)));
            CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha(255 * alpha)));

            CFont::SetOrientation(ALIGN_LEFT);
            CFont::PrintString(ScaleXKeepCentered(40.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), gUString);

            CFont::SetOrientation(ALIGN_RIGHT);
            CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 40.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), gUString2);
        }

        CFont::SetColor(CRGBA(225, 225, 225, SkyUI::GetAlpha(255)));
        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha(255)));

#if SKYUI_IS_LCS
        Skins::SetLCSFontStyle(false);
#endif

        CFont::SetOrientation(ALIGN_LEFT);
        CFont::PrintString(ScaleXKeepCentered(40.0f + SkyUI::GetMenuOffsetX()), ScaleY(crimRaY), TheText.Get("CRIMRA"));

        CFont::SetOrientation(ALIGN_RIGHT);
        CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 40.0f + SkyUI::GetMenuOffsetX()), ScaleY(crimRaY), plugin::FormatStatic(L"%ls (%d)", CStats::FindCriminalRatingString(), CStats::FindCriminalRatingNumber()));
    }

#endif
void Renderer::DrawControllerScreen(CMenuManager* _this) {
        CRGBA col = { 255, 255, 255, (uint8_t)SkyUI::GetAlpha(255) };
        float x, y, halfw, halfh;
        static int arrowIndex = 0;
        static bool switched = false;
#ifdef GTASA
        CSprite2d* diagram = nullptr;
#endif

        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScale(ScaleX(0.30f), ScaleY(0.62f));
        CFont::SetColor(CRGBA(225, 225, 225, SkyUI::GetAlpha()));
        if (skyMenuOptions.showGInputHint) SkyUI::PrintPlain(ScaleXKeepCentered(40.0f), ScaleY(364.0f), Input::ShowControllerPrompts() ?
            "Back/Select: Controller settings" : "F6 / click here: Controller settings");

        #ifdef GTASA
        x = ScaleXKeepCentered(320.0f);
        // V276: Reserve room above the diagram for the fourth settings row.
        y = ScaleY(292.0f);
        halfw = ScaleX(104.0f);
        halfh = ScaleY(100.0f);
#else
        x = ScaleXKeepCentered(288.0f + SkyUI::GetMenuOffsetX());
        y = ScaleY(188.0f);
        halfw = ScaleX(236.0f / 2.0f);
        halfh = ScaleY(188.0f / 2.0f);
#endif
#ifdef GTAVC
        y += ScaleY(90.0f);
#endif

#ifndef GTASA
        if (ImgLoader::feController.m_pTexture)
            ImgLoader::feController.Draw(CRect(x - halfw, y - halfh, x + halfw, y + halfh), col);
        if (ImgLoader::feArrows[arrowIndex].m_pTexture)
            ImgLoader::feArrows[arrowIndex].Draw(CRect(x - halfw, y - halfh, x + halfw, y + halfh), col);
#else
        // V278: Artwork follows Controller Pad choice immediately.
        diagram = HelpPrompts::controllerPlayStationButtons
            ? &ImgLoader::ps3Controller : &ImgLoader::x360Controller;
        if (ImgLoader::frontendSkyUiAvailable && diagram->m_pTexture)
            diagram->Draw(CRect(x - halfw, y - halfh, x + halfw, y + halfh), col);
        else if (ImgLoader::controllerPs2.m_pTexture)
            ImgLoader::controllerPs2.Draw(CRect(x - halfw, y - halfh, x + halfw, y + halfh), col);
#endif
        if (SkyUI::currentInput == SkyUI::INPUT_STANDARD && CTimer::m_snTimeInMillisecondsPauseMode & 1024) {
            if (!switched) {
                SkyUI::configLayout++;
                switched = true;
            }
        }
        else {
            switched = false;
        }

        if (SkyUI::configLayout > 2)
            SkyUI::configLayout = 0;

        CFont::SetProportional(true);
        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScale(ScaleX(0.4f), ScaleY(0.58f));
        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha(255)));

#ifdef GTAVC
        CFont::SetDropShadowPosition(0);
        CFont::SetColor(CRGBA(0, 0, 0, SkyUI::GetAlpha(255)));

        CFont::SetWrapx(ScaleXKeepCentered(620.0f));
        CFont::SetRightJustifyWrap(ScaleXKeepCentered(20.0f));
#elif defined(GTASA)
        CFont::SetEdge(1);
        CFont::SetDropShadowPosition(0);
        CFont::SetColor(CRGBA(150, 150, 150, SkyUI::GetAlpha(255)));
        CFont::SetScale(ScaleX(0.4f), ScaleY(0.74f));

        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetRightJustifyWrap(0.0f);
#else
        CFont::SetDropShadowPosition(1);
        CFont::SetColor(CRGBA(225, 225, 225, SkyUI::GetAlpha(255)));

        CFont::SetWrapx(ScaleXKeepCentered(620.0f));
        CFont::SetRightJustifyWrap(ScaleXKeepCentered(20.0f));
#endif


#ifdef GTASA
        switch (SkyUI::prefsConfigSetup) {
            case 0:
                if (SkyUI::prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-92.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_LL" : "FEC_RL"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-80.0f), GXTConfig::Get("FEC_CAW"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-54.0f), GXTConfig::Get("FEC_TSK"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-38.0f), GXTConfig::Get("FEC_RSC"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_NA"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-4.0f), GXTConfig::Get("FEC_RSP"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_VES"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(22.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_HOR" : "FEC_HOV"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_CAM"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-92.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_LL" : "FEC_RR"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-80.0f), GXTConfig::Get("FEC_HAB"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-54.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_BRA" : "FEC_REV"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-38.0f), GXTConfig::Get("FEC_EXV"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-22.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_FWE" : "FEC_ALW"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-4.0f), GXTConfig::Get(SkyUI::configLayout == 2 ? "FEC_THR" : SkyUI::configLayout == 1 ? "FEC_HCA" : "FEC_ACC"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(10.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_TUC": "FEC_MCA"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(22.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_SM3" : "FEC_GER"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-92.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_CWL" : "FEC_ZSO"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-80.0f), GXTConfig::Get("FEC_FWT"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-54.0f), GXTConfig::Get("FEC_TKP"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-38.0f), GXTConfig::Get("FEC_GAM"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_TKN"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-4.0f), GXTConfig::Get("FEC_GPM"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(10.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_MOV" : "FEC_STR"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(22.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_CR3" : "FEC_DK3"));
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_CAM"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-92.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_CWR" : "FEC_ZSI"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-80.0f), GXTConfig::Get("FEC_TAR"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-54.0f), GXTConfig::Get("FEC_JMP"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-38.0f), GXTConfig::Get(SkyUI::configLayout == 2 ? "FEC_ENV" : SkyUI::configLayout == 1 ? "FEC_PKU" : "FEC_USE"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-22.0f), GXTConfig::Get(SkyUI::configLayout == 2 ? "FEC_DUW" : SkyUI::configLayout == 1 ? "FEC_ATT" : "FEC_FWE"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-4.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_SWF" : "FEC_RN2"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(10.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_MCA" : "FEC_MSC"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(22.0f), GXTConfig::Get("FEC_LB4"));
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));
                }
                break;
            case 1:
                if (SkyUI::prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-92.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_BRA" : "FEC_REV"));  // l2
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-80.0f), GXTConfig::Get("FEC_LL")); // l1
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-54.0f), GXTConfig::Get("FEC_TSK")); // dpad right
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-38.0f), GXTConfig::Get("FEC_RSC")); // up
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_NA"));  // left
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-4.0f), GXTConfig::Get("FEC_RSP"));  // down
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_VES"));  // stick
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(22.0f), GXTConfig::Get("FEC_HOV"));  // l3
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(44.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_TRP" : "FEC_CAM"));   // select

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-92.0f), GXTConfig::Get("FEC_ACC"));   // r2
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-80.0f), GXTConfig::Get("FEC_LR"));  // r1
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-54.0f), GXTConfig::Get("FEC_NA"));  // square
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-38.0f), GXTConfig::Get("FEC_EXV"));  // triangle
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_ALW"));  // circle
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-4.0f), GXTConfig::Get("FEC_HCA"));   // cr
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_MCA"));   // stick
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(22.0f), GXTConfig::Get("FEC_GER"));   // r3
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));   // start
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-92.0f), GXTConfig::Get("FEC_TAR"));  // l2
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-80.0f), GXTConfig::Get("FEC_USE"));  // l1
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-54.0f), GXTConfig::Get("FEC_CWR"));  // dpad right
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-38.0f), GXTConfig::Get("FEC_NA"));  // up
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_CWL"));  // left
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(-4.0f), GXTConfig::Get("FEC_NA"));   // down
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_MOV"));   // stick
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(22.0f), GXTConfig::Get("FEC_CR3"));   // l3
                    CFont::PrintString(x + ScaleX(-138.0f), y + ScaleY(44.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_TRP" : "FEC_CAM"));   // select

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-92.0f), GXTConfig::Get("FEC_FWE"));   // r2
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-80.0f), GXTConfig::Get("FEC_NA"));   // r1
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-54.0f), GXTConfig::Get("FEC_JMP"));   // square
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-38.0f), GXTConfig::Get("FEC_ENV"));   // triangle
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-22.0f), GXTConfig::Get(SkyUI::configLayout == 2 ? "FEC_DUW" : SkyUI::configLayout == 1 ? "FEC_ATT" : "FEC_FWE")); // circle
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(-4.0f), GXTConfig::Get(SkyUI::configLayout ? "FEC_SWF" : "FEC_RN2")); // cross
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_MCA"));    // stick
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(22.0f), GXTConfig::Get("FEC_LB4"));    // r3
                    CFont::PrintString(x + ScaleX(138.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));    // start
                }
                break;
        }
#else
        switch (SkyUI::prefsConfigSetup) {
            case 0:
                if (SkyUI::prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_LOL"));

                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-60.0f), GXTConfig::Get("FEC_RSC"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), GXTConfig::Get("FEC_VES"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_VES"));

                    CFont::SetOrientation(ALIGN_CENTER);
                    CFont::PrintString(x + ScaleX(0.0f), y + ScaleY(-100.0f), GXTConfig::Get("FEC_LB"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-32.0f), y + ScaleY(80.0f), GXTConfig::Get("FEC_HO3"));

                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), GXTConfig::Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_LOR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_HND"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(40.0f), y + ScaleY(-74.0f), GXTConfig::Get("FEC_BRA"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), GXTConfig::Get("FEC_EXV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_CAW"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), GXTConfig::Get("FEC_ACC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_TUC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), GXTConfig::Get("FEC_SMT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), GXTConfig::Get("FEC_R3"));

                    arrowIndex = 1;
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_CWL"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_LOF"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), GXTConfig::Get("FEC_MOV"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_MOV"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), GXTConfig::Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_CWR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_TAR"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(26.0f), y + ScaleY(-74.0f), GXTConfig::Get("FEC_JUM"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), GXTConfig::Get("FEC_ENV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_ATT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), GXTConfig::Get("FEC_RUN"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_FPC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), GXTConfig::Get("FEC_LB3"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), GXTConfig::Get("FEC_R3"));

                    arrowIndex = 0;
                }
                break;
            case 1:
                if (SkyUI::prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_LOL"));

                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-60.0f), GXTConfig::Get("FEC_HRN"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), GXTConfig::Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_VES"));

                    CFont::SetOrientation(ALIGN_CENTER);
                    CFont::PrintString(x + ScaleX(0.0f), y + ScaleY(-100.0f), GXTConfig::Get("FEC_LB"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-32.0f), y + ScaleY(80.0f), GXTConfig::Get("FEC_NA"));

                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), GXTConfig::Get("FEC_RSC"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_LOR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_HND"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(40.0f), y + ScaleY(-74.0f), GXTConfig::Get("FEC_BRA"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), GXTConfig::Get("FEC_EXV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_CAW"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), GXTConfig::Get("FEC_ACC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_TUC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), GXTConfig::Get("FEC_SMT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), GXTConfig::Get("FEC_R3"));

                    arrowIndex = 3;
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_CWL"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_LOF"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), GXTConfig::Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_MOV"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), GXTConfig::Get("FEC_NA"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_CWR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_TAR"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(26.0f), y + ScaleY(-74.0f), GXTConfig::Get("FEC_JUM"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), GXTConfig::Get("FEC_ENV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_ATT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), GXTConfig::Get("FEC_RUN"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_FPC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), GXTConfig::Get("FEC_LB3"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), GXTConfig::Get("FEC_R3"));

                    arrowIndex = 2;
                }
                break;
            case 2:
                if (SkyUI::prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_LOL"));

                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-60.0f), GXTConfig::Get("FEC_EXV"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), GXTConfig::Get("FEC_VES"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_VES"));

                    CFont::SetOrientation(ALIGN_CENTER);
                    CFont::PrintString(x + ScaleX(0.0f), y + ScaleY(-100.0f), GXTConfig::Get("FEC_LB"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-32.0f), y + ScaleY(80.0f), GXTConfig::Get("FEC_RS3"));

                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), GXTConfig::Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_LOR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_HRN"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(40.0f), y + ScaleY(-74.0f), GXTConfig::Get("FEC_BRA"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), GXTConfig::Get("FEC_HND"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_CAW"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), GXTConfig::Get("FEC_ACC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_TUC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), GXTConfig::Get("FEC_SMT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), GXTConfig::Get("FEC_R3"));

                    arrowIndex = 1;
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_CWL"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_ENV"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), GXTConfig::Get("FEC_MOV"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_MOV"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), GXTConfig::Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_CWR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_TAR"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(26.0f), y + ScaleY(-74.0f), GXTConfig::Get("FEC_JUM"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), GXTConfig::Get("FEC_LOF"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_RUN"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), GXTConfig::Get("FEC_ATT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_FPC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), GXTConfig::Get("FEC_LB3"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), GXTConfig::Get("FEC_R3"));

                    arrowIndex = 0;
                }
                break;
            case 3:
                if (SkyUI::prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_LOL"));

                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-60.0f), GXTConfig::Get("FEC_HAB"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), GXTConfig::Get("FEC_TUC"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_VES"));

                    CFont::SetOrientation(ALIGN_CENTER);
                    CFont::PrintString(x + ScaleX(0.0f), y + ScaleY(-100.0f), GXTConfig::Get("FEC_LB"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-32.0f), y + ScaleY(80.0f), GXTConfig::Get("FEC_HO3"));

                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), GXTConfig::Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_LOR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_CAW"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(40.0f), y + ScaleY(-74.0f), GXTConfig::Get("FEC_SMT"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), GXTConfig::Get("FEC_EXV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_RSC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), GXTConfig::Get("FEC_NA"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_ACC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), GXTConfig::Get("FEC_BRA"));

                    arrowIndex = 1;
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_CWL"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_TAR"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), GXTConfig::Get("FEC_NA"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_MOV"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), GXTConfig::Get("FEC_CAM"));
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_CWR"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_ATT"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(26.0f), y + ScaleY(-74.0f), GXTConfig::Get("FEC_JUM"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), GXTConfig::Get("FEC_ENV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_LOF"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), GXTConfig::Get("FEC_RUN"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_FPC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), GXTConfig::Get("FEC_LB3"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), GXTConfig::Get("FEC_R3"));

                    arrowIndex = 0;
                }
                break;
            case 4:
                if (SkyUI::prefsDisplayOnFootInCar) {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_BRA"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-60.0f), GXTConfig::Get("FEC_CAW"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-30.0f), GXTConfig::Get("FEC_RS"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_VES"));

                    CFont::SetOrientation(ALIGN_CENTER);
                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), GXTConfig::Get("FEC_CRE"));
                    CFont::PrintString(x + ScaleX(0.0f), y + ScaleY(-100.0f), GXTConfig::Get("FEC_NA"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(-32.0f), y + ScaleY(80.0f), GXTConfig::Get("FEC_HO3"));

                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_ACC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_LOC"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(26.0f), y + ScaleY(-74.0f), GXTConfig::Get("FEC_NA"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), GXTConfig::Get("FEC_EXV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_NA"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), GXTConfig::Get("FEC_HND"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_TUC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), GXTConfig::Get("FEC_SMT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), GXTConfig::Get("FEC_R3"));

                    arrowIndex = 1;
                }
                else {
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(-68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_TAR"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_NA"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(-24.0f), GXTConfig::Get("FEC_CWE"));
                    CFont::PrintString(x + ScaleX(-122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_MOV"));

                    CFont::SetOrientation(ALIGN_CENTER);
                    CFont::PrintString(x + ScaleX(-14.0f), y + ScaleY(58.0f), GXTConfig::Get("FEC_CRE"));

                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(14.0f), y + ScaleY(44.0f), GXTConfig::Get("FEC_PAU"));
                    CFont::PrintString(x + ScaleX(68.0f), y + ScaleY(-108.0f), GXTConfig::Get("FEC_ATT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-64.0f), GXTConfig::Get("FEC_CEN"));
                    CFont::SetOrientation(ALIGN_RIGHT);
                    CFont::PrintString(x + ScaleX(26.0f), y + ScaleY(-74.0f), GXTConfig::Get("FEC_JUM"));
                    CFont::SetOrientation(ALIGN_LEFT);
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-34.0f), GXTConfig::Get("FEC_ENV"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-22.0f), GXTConfig::Get("FEC_ATT"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(-8.0f), GXTConfig::Get("FEC_RUN"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(10.0f), GXTConfig::Get("FEC_FPC"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(20.0f), GXTConfig::Get("FEC_LB3"));
                    CFont::PrintString(x + ScaleX(122.0f), y + ScaleY(30.0f), GXTConfig::Get("FEC_R3"));

                    arrowIndex = 0;
                }
                break;
        }
#endif
    }

void Renderer::DrawBack(CMenuManager* _this) {
        SkyRenderStateGuard renderState;
        CRect rect = {};
        CRGBA col = CRGBA(255, 255, 255, SkyUI::GetAlpha());
        int i = 0;
        uint8_t action = 0;
#if defined(GTA3) && !SKYUI_IS_LCS
        CSprite2d* splash = nullptr;
        uint8_t sprite = FE_ICONBRIEF;
        const float x1 = 48.0f, x2 = 48.0f, y1 = 58.0f, y2 = 108.0f;
#endif
#ifdef GTA3
        float start = 0.0f, x = 0.0f, y = 0.0f, scale = 0.0f, scaling = 0.0f;
        bool mp3 = false;
        uint32_t radioIdx = 0;
#endif
#ifdef GTAVC
        CMenuPoly pos = {}, points = {};
        CRGBA backCol = CRGBA(0, 0, 0, 255);
        float y = 0.0f;
#endif

        if (!SkyUI::KnownMenu(_this) || SCREEN_WIDTH <= 0 || SCREEN_HEIGHT <= 0) return;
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

#if SKYUI_IS_LCS
#else
        CSprite2d::DrawRect(CRect(-5.0f, -5.0f, SCREEN_WIDTH + 5.0f, SCREEN_HEIGHT + 5.0f), CRGBA(0, 0, 0, 255));
#endif

#ifdef GTA3
#if SKYUI_IS_LCS
        //if (backgroundSprite.m_pTexture)
        //    backgroundSprite.Draw(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, CRGBA(255, 255, 255, 255));
#else
        splash = plugin::CallAndReturn<CSprite2d*, 0x48D550>("splash1"); // LoadSplash
        splash->Draw(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, CRGBA(50, 50, 50, 255));
#endif
#elif defined(GTAVC)
        _this->m_aMenuSprites[MENUSPRITE_BACKGROUND].Draw(CRect(ScaleXKeepCentered(0.0f), ScaleY(0.0f), ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH), ScaleY(DEFAULT_SCREEN_HEIGHT)), CRGBA(255, 255, 255, SkyUI::GetAlpha()));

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

#if defined(GTA3) && !SKYUI_IS_LCS
        rect.left = ScaleXKeepCentered(0.0f);
        rect.top = ScaleY(0.0f);
        rect.right = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH * 0.5f);
        rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT * 0.5f);
        SkyUI::Translate(rect);

        _this->m_aFrontEndSprites[FE2_MAINPANEL_UL].Draw(rect, col);

        rect.left = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH * 0.5f);
        rect.top = ScaleY(0.0f);
        rect.right = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH);
        rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT * 0.5f);
        SkyUI::Translate(rect);

        _this->m_aFrontEndSprites[FE2_MAINPANEL_UR].Draw(rect, col);

        rect.left = ScaleXKeepCentered(0.0f);
        rect.top = ScaleY(DEFAULT_SCREEN_HEIGHT * 0.5f);
        rect.right = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH * 0.5f);
        rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT);
        SkyUI::Translate(rect);

        _this->m_aFrontEndSprites[FE2_MAINPANEL_DL].Draw(rect, col);

        rect.left = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH * 0.5f);
        rect.top = ScaleY(DEFAULT_SCREEN_HEIGHT * 0.5f);
        rect.right = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH);
        rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT);
        SkyUI::Translate(rect);

        _this->m_aFrontEndSprites[FE2_MAINPANEL_DR].Draw(rect, col);

        sprite = FE_ICONBRIEF;
        switch (SkyUI::currentTab) {
        case SkyUI::TAB_STA:
        case SkyUI::TAB_SAV:
        case SkyUI::TAB_BRI:
            break;
        case SkyUI::TAB_CON:
            sprite = FE_ICONCONTROLS;
            break;
        case SkyUI::TAB_AUD:
            sprite = FE_ICONAUDIO;
            break;
        case SkyUI::TAB_DIS:
            sprite = FE_ICONDISPLAY;
            break;
        case SkyUI::TAB_LAN:
            sprite = FE_ICONLANGUAGE;
            break;
        };

        rect.left = ScaleXKeepCentered(x1);
        rect.top = ScaleY(y1);
        rect.right = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - x2);
        rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT - y2);
        SkyUI::Translate(rect);

        _this->m_aFrontEndSprites[sprite].Draw(rect, CRGBA(0, 0, 0, SkyUI::GetAlpha(_this->m_nMenuFadeAlpha)));

        if (SkyUI::currentInput == SkyUI::INPUT_STANDARD) {
            rect.left = ScaleXKeepCentered(62.0f);
            rect.top = ScaleY(DEFAULT_SCREEN_HEIGHT - 42.5f);
            rect.right = ScaleXKeepCentered(62.0f + 518.0f);
            rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT - 38.0f + 13.5f);
            SkyUI::Translate(rect);

            CSprite2d::DrawRect(rect, CRGBA(41, 102, 103, SkyUI::GetAlpha())); // green

            rect.left = ScaleXKeepCentered(62.0f);
            rect.top = ScaleY(DEFAULT_SCREEN_HEIGHT - 42.5f);
            rect.right = ScaleXKeepCentered(62.0f + 518.0f);
            rect.bottom = ScaleY(DEFAULT_SCREEN_HEIGHT - 42.5f + 3.5f); // grey
            SkyUI::Translate(rect);

            CSprite2d::DrawRect(rect, CRGBA(38, 48, 56, SkyUI::GetAlpha()));
        }

        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);
#endif

#ifdef GTA3
        // Radio icons
        if (_this->m_nCurrentMenuPage == MENUPAGE_SOUND_SETTINGS) {
            start = ScaleXKeepCentered(144.0f + SkyUI::GetMenuOffsetX());
            x = start;
            y = ScaleY(218.0f);
            scale = ScaleY(70.0);
            scaling = scale + ScaleX(2.0f);
            mp3 = DMAudio.IsMP3RadioChannelAvailable();

            for (radioIdx = 0; radioIdx < 10; radioIdx++) {
                if (radioIdx == 9 && !mp3)
                    break;

                SkyUI::DrawRadioIcon(_this, radioIdx, x, y, scale);
                x += scaling;

                if (radioIdx == 4) {
                    x = start;
                    if (!mp3)
                        x += scaling / 2;
                    y += scaling;
                }
            }
        }
#endif

#if SKYUI_IS_LCS || defined(GTAVC)
        if (_this->m_nCurrentMenuPage == MENUPAGE_SKIN_SELECT)
            Skins::DrawPlayerSetupScreen(_this);
#endif

#ifdef GTAVC
        if (_this->m_nCurrentMenuPage == MENUPAGE_STATS) {
            pos.x1 = ScaleXKeepCentered(90.0f); pos.y1 = ScaleY(140.0f);  pos.x2 = ScaleXKeepCentered(542); pos.y2 = ScaleY(152.0f);
            pos.x3 = ScaleXKeepCentered(108.0f); pos.y3 = ScaleY(338.0f);  pos.x4 = ScaleXKeepCentered(534.0f); pos.y4 = ScaleY(322.0f);
            DrawPolyQuad(pos, CRGBA(49, 101, 148, SkyUI::GetAlpha(130)));
        }
        else if (_this->m_nCurrentMenuPage == MENUPAGE_CHOOSE_SAVE_SLOT ||
            _this->m_nCurrentMenuPage == MENUPAGE_CHOOSE_LOAD_SLOT ||
            _this->m_nCurrentMenuPage == MENUPAGE_CHOOSE_DELETE_SLOT) {
            pos.x1 = ScaleXKeepCentered(76.0f); pos.y1 = ScaleY(88.0f);  pos.x2 = ScaleXKeepCentered(576.0f); pos.y2 = ScaleY(78.0f);
            pos.x3 = ScaleXKeepCentered(64.0f); pos.y3 = ScaleY(340.0f);  pos.x4 = ScaleXKeepCentered(556.0f); pos.y4 = ScaleY(354.0f);
            DrawPolyQuad(pos, CRGBA(49, 101, 148, SkyUI::GetAlpha(130)));
        }

        pos = {};
        points = SkyUI::currBackgroundPoly;

        // Left
        pos.x1 = (0.0f); pos.y1 = (0.0f);  pos.x2 = ScaleXKeepCentered(points.x1); pos.y2 = (0.0f);
        pos.x3 = (0.0f); pos.y3 = SCREEN_HEIGHT;  pos.x4 = ScaleXKeepCentered(points.x3); pos.y4 = SCREEN_HEIGHT;
        DrawPolyQuad(pos, backCol);

        // Top
        pos.x1 = (0.0f); pos.y1 = (0.0f);  pos.x2 = SCREEN_WIDTH; pos.y2 = (0.0f);
        pos.x3 = (0.0f); pos.y3 = ScaleY(points.y1);  pos.x4 = SCREEN_WIDTH; pos.y4 = ScaleY(points.y2);
        DrawPolyQuad(pos, backCol);

        // Right
        pos.x1 = ScaleXKeepCentered(points.x2); pos.y1 = (0.0f);  pos.x2 = SCREEN_WIDTH; pos.y2 = (0.0f);
        pos.x3 = ScaleXKeepCentered(points.x4); pos.y3 = SCREEN_HEIGHT;  pos.x4 = SCREEN_WIDTH; pos.y4 = SCREEN_HEIGHT;
        DrawPolyQuad(pos, backCol);

        // Bottom
        pos.x1 = (0.0f); pos.y1 = ScaleY(points.y3);  pos.x2 = SCREEN_WIDTH; pos.y2 = ScaleY(points.y4);
        pos.x3 = (0.0f); pos.y3 = SCREEN_HEIGHT;  pos.x4 = SCREEN_WIDTH; pos.y4 = SCREEN_HEIGHT;
        DrawPolyQuad(pos, backCol);

        _this->m_aMenuSprites[MENUSPRITE_VCLOGO].Draw(ScaleXKeepCentered(48.0f), ScaleY(20.0f), ScaleX(128.0f), ScaleY(132.0f), CRGBA(255, 255, 255, SkyUI::GetAlpha()));

        if (SkyUI::currentInput == SkyUI::INPUT_TAB || aScreens[_this->m_nCurrentMenuPage].m_aEntries[_this->m_nCurrentMenuEntry].m_EntryName[0] != '\0')
            DrawTrapezoid();
#endif

        // Sliders
        for (i = 0; i < NUM_ENTRIES; i++) {
            action = aScreens[_this->m_nCurrentMenuPage].m_aEntries[i].m_nAction;

#ifdef GTA3
            float x = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 172.0f + SkyUI::GetMenuOffsetX());
#if SKYUI_IS_LCS
            x = SCREEN_WIDTH - ScaleX(278.0f + SkyUI::GetMenuOffsetX());
#endif

            switch (action) {
            case MENUACTION_BRIGHTNESS:
                SkyUI::DrawSlider(_this, x, ScaleY(92.0f), _this->m_nPrefsBrightness / 512.0f, action);
                break;
            case MENUACTION_DRAWDIST:
                SkyUI::DrawSlider(_this, x, ScaleY(92.0f + 22.0f), (_this->m_fPrefsLOD - 0.8f) * 1.0f, action);
                break;
            case MENUACTION_MUSICVOLUME:
                SkyUI::DrawSlider(_this, x, ScaleY(92.0f), _this->m_nPrefsMusicVolume / 128.0f, action);
                break;
            case MENUACTION_SFXVOLUME:
                SkyUI::DrawSlider(_this, x, ScaleY(92.0f + 22.0f), _this->m_nPrefsSfxVolume / 128.0f,  action);
                break;
            case MENUACTION_MOUSESENS:
                SkyUI::DrawSlider(_this, x, ScaleY(92.0f), TheCamera.m_fMouseAccelHorzntal * 200.0f, action);
                break;
            }
#elif defined(GTAVC)
            y = (aScreens[_this->m_nCurrentMenuPage].m_aEntries[i].m_nY * DEFAULT_SCREEN_HEIGHT / 448.0f) + 16.0f;

            switch (action) {
            case MENUACTION_BRIGHTNESS:
                SkyUI::DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), _this->m_nPrefsBrightness / 384.0f, action);
                break;
            case MENUACTION_DRAWDIST:
                SkyUI::DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), (_this->m_fPrefsLOD - 0.925f) / 0.875f, action);
                break;
            case MENUACTION_MUSICVOLUME:
                SkyUI::DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), _this->m_nPrefsMusicVolume / 64.0f, action);
                break;
            case MENUACTION_SFXVOLUME:
                SkyUI::DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), _this->m_nPrefsSfxVolume / 64.0f, action);
                break;
            case MENUACTION_MOUSESENS:
                SkyUI::DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), TheCamera.m_fMouseAccelHorzntal * 200.0f, action);
                break;

#ifdef GTAVC
            case MENUACTION_MP3VOLUMEBOOST:
                if (_this->m_nPrefsAudio3DProviderIndex != -3 && DMAudio.IsMP3RadioChannelAvailable())
                    SkyUI::DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), _this->m_nPrefsMP3BoostVolume / 64.0f, action);
                break;
#endif
            }
#endif
        }
    }

bool Renderer::IsTabAvailable(CMenuManager* _this, int32_t tab) {
#if SKYUI_IS_LCS
        CPed* playa = nullptr;
        CBaseModelInfo* mi = nullptr;
#endif
#ifdef GTASA
        if (SkyUI::skyOgTab && tab == SkyUI::TAB_GRA) return false;
#endif
        if (tab < 0 || static_cast<size_t>(tab) >= SkyUI::tabs.size()) return false;
#if SKYUI_GTA3_MAP && !SKYUI_IS_LCS
        if (SkyUI::menuMap) {
            if (tab == SkyUI::TAB_LAN)
                return false;
        }
        else if (tab == SkyUI::TAB_MAP)
            return false;
#endif
#if SKYUI_IS_LCS
        if (tab == SkyUI::TAB_PS && _this->m_bGameNotLoaded)
            return false;

        if (tab == SkyUI::TAB_PS && !_this->m_bGameNotLoaded) {
            playa = FindPlayerPed();

            if (playa) {
                mi = CModelInfo::GetModelInfo(playa->m_nModelIndex);
                if (strcmp(mi->m_szName, "player"))
                    return false;
            }
        }
#elif  defined(GTAVC)
        if (tab == SkyUI::TAB_PS)
            return false;
#endif

        if (_this->m_bGameNotLoaded && (tab == SkyUI::TAB_STA || tab == SkyUI::TAB_BRI
#if defined(GTAVC) || defined(GTASA) || (SKYUI_GTA3_MAP)
            || (tab == SkyUI::TAB_MAP)
#endif
#ifdef GTASA
            || (tab == SkyUI::TAB_GAL)
#endif
            )) {
            return false;
        }

        return true;
    }

#ifdef GTASA
const plugin::char_t* Renderer::GetSkyTabGlyph(unsigned char c) {
        static plugin::char_t glyphs[256][2] = {};
        static bool initialized = false;
        int32_t i;

        if (!initialized) {
            for (i = 1; i < 256; ++i)
                glyphs[i][0] = static_cast<plugin::char_t>(i);

            initialized = true;
        }

        return glyphs[c];
    }

float Renderer::GetSkyTabTrackedWidth(const plugin::char_t* str, float letterSpacing) {
        float width = 0.0f;
        int32_t glyphCount = 0;
        const unsigned char* p = nullptr;

        if (!str || !*str)
            return 0.0f;

        for (p = reinterpret_cast<const unsigned char*>(str); *p; ++p) {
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

float Renderer::SkyTabWidthFor(int32_t, const plugin::char_t* str) {
        return GetSkyTabTrackedWidth(str, 0.0f);
    }

void Renderer::PrintSkyTabTracked(
        float x,
        float y,
        const plugin::char_t* str,
        float letterSpacing) {
        float tracking = 0.0f;
        const unsigned char* p = nullptr;
        const plugin::char_t* glyph = nullptr;

        if (!str)
            return;

        tracking = ScaleX(SKY_TAB_TRACKING * skyMenuOptions.tabScale - letterSpacing);

        for (p = reinterpret_cast<const unsigned char*>(str); *p; ++p) {
            glyph = GetSkyTabGlyph(*p);

            CFont::PrintString(x, y, glyph);

            x += CFont::GetStringWidth(glyph, false);

            if (p[1] != 0)
                x -= tracking;
        }
    }

#endif
float Renderer::GetTotalTabsWidth(CMenuManager* _this, int32_t start) {
        float spacing, w;
        int32_t count = 0;
        uint32_t i;
#ifdef GTASA
        const plugin::char_t* tabText = nullptr;
#endif

        spacing = ScaleX(TABS_SPACING);
        w = -spacing;

        for (i = start; i < SkyUI::tabs.size(); i++) {
            if (!IsTabAvailable(_this, i))
                continue;

            if (count > 3)
                break;

            auto& tab = SkyUI::tabs[i];
#ifdef GTASA
            tabText = GXTConfig::Get(tab.str);
            w += CFont::GetStringWidth(tabText, false);
#else
            w += CFont::GetStringWidth(GXTConfig::Get(tab.str), false);
#endif
            w += spacing;
            count++;
        }

        return w;
    }

#ifdef GTASA
float Renderer::GetSkyTabHoverProgress(int32_t tab, bool hovered) {
        static float progress[64] = {};
        static DWORD lastTick[64] = {};
        DWORD now, elapsed;
        float dt, blend, target;

        if (tab < 0 || tab >= 64)
            return 0.0f;

        if (!skyMenuOptions.menuTabScaleEnabled) {
            progress[tab] = 0.0f;
            lastTick[tab] = 0;
            return 0.0f;
        }

        now = GetTickCount();
        elapsed = lastTick[tab] ? now - lastTick[tab] : 16u;

        lastTick[tab] = now;

        dt = static_cast<float>(std::min<DWORD>(elapsed, 50u));

        // Exponential easing: smooth in and smooth out.
        blend = 1.0f - std::exp(-dt / 65.0f);
        target = hovered ? 1.0f : 0.0f;

        progress[tab] += (target - progress[tab]) * blend;

        return std::clamp(progress[tab], 0.0f, 1.0f);
    }

#endif
#if defined(GTASA)
void Renderer::DrawSATabVisual(int32_t tab, float x, float y, float strWidth, const plugin::char_t* str, bool selectedTab, bool mouseHover) {
        const bool browsingTabs = (SkyUI::currentInput == SkyUI::INPUT_TAB);
        const bool tabKeyboardHover = selectedTab && browsingTabs;
        const bool tabHovered = mouseHover || tabKeyboardHover;
        CRGBA c(215, 146, 24, SkyUI::GetAlpha());
        float tabHoverProgress = 0.0f, scaleFactorX = 1.0f, scaleFactorY = 1.0f;
        float baseScaleX = 0.0f, baseScaleY = 0.0f, animatedX = 0.0f;

        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));

        // Keyboard/controller focus: white.
        // Mouse hover: pale yellow.
        if (tabKeyboardHover || selectedTab) {
            c = CRGBA(255, 255, 255, SkyUI::GetAlpha());
        } else if (mouseHover) {
            c = CRGBA(226, 192, 99, SkyUI::GetAlpha());
        }
        CFont::SetColor(c);

        tabHoverProgress = GetSkyTabHoverProgress(tab, tabHovered);
        scaleFactorX = 1.0f + (skyMenuOptions.menuTabHoverScaleX - 1.0f) * tabHoverProgress;
        scaleFactorY = 1.0f + (skyMenuOptions.menuTabHoverScaleY - 1.0f) * tabHoverProgress;
        baseScaleX = ScaleY(0.5f * skyMenuOptions.tabScale);
        baseScaleY = ScaleY(1.0f * skyMenuOptions.tabScale);

        CFont::SetScale(baseScaleX * scaleFactorX, baseScaleY * scaleFactorY);
        CFont::SetScaleForCurrentlanguage(baseScaleX * scaleFactorX, baseScaleY * scaleFactorY);

        animatedX = x - strWidth * (scaleFactorX - 1.0f) * 0.5f;
        PrintSkyTabTracked(animatedX, y, str, 0.0f);

        CFont::SetScale(baseScaleX, baseScaleY);
        CFont::SetScaleForCurrentlanguage(baseScaleX, baseScaleY);
    }
#endif

void Renderer::DrawOneTab(CMenuManager* _this, int32_t i, float x, float y, const plugin::char_t* str) {
        const float strWidth = CFont::GetStringWidth(str, false);
        CRect rect = {};
        CRGBA c = {};
        uint8_t hover = 0;
        const bool wasSelectedTab = (SkyUI::currentTab == i);
#ifdef GTASA
        const bool skySaveTab = SkyUI::IsSkySavePicker(_this);
        bool selectedTab = false;
#endif

        x += ScaleX(SkyUI::GetMenuOffsetX());

//#if SKYUI_GTA3_MAP
//        if (SkyUI::menuMap) {
//            if (i == SkyUI::TAB_MAP) {
//                wchar_t* strBuff = LowerCase((wchar_t*)str);
//                strBuff[0] = GetUpperCase(str[0]);
//                str = strBuff;
//            }
//        }
//#endif

#ifdef GTAVC
        if (i == SkyUI::currentTab && SkyUI::currentInput == SkyUI::INPUT_TAB)
            SkyUI::UpdateItemPoly(_this, x + strWidth / 2, y + ScaleY(10.0f), ScaleX(4.0f) + strWidth / 2, ScaleY(10.0f));
#endif

        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void*)rwFILTERNEAREST);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);

        rect.left = x + ScaleX(-4.0f);
        rect.top = y + ScaleY(-3.5f);
        rect.right = rect.left + ScaleX(130.0f);
        rect.bottom = rect.top + ScaleY(36.5f);

#ifdef GTA3
#if SKYUI_IS_LCS
        c = CRGBA(210, 150, 25, SkyUI::GetAlpha());
#else
        c = CRGBA(0, 0, 0, SkyUI::GetAlpha());
#endif
#elif defined(GTAVC)
        c = CRGBA(225, 225, 225, SkyUI::GetAlpha());
#elif defined(GTASA)
        c = HudColour.GetRGB(HUD_COLOUR_ORANGE, SkyUI::GetAlpha());
#endif

#if defined(GTA3) && !SKYUI_IS_LCS
        if (i == SkyUI::currentTab)
            _this->m_aFrontEndSprites[FE2_TABACTIVE].Draw(rect, CRGBA(255, 255, 255, SkyUI::GetAlpha()));
#endif

#if defined(GTA3) && !SKYUI_IS_LCS
        if (SkyUI::currentInput != SkyUI::INPUT_STANDARD || i == SkyUI::currentTab)
#endif
        {
#if defined(GTA3) && !SKYUI_IS_LCS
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
            // Keep the SkyUI::tabs interactive, but the save screen must NOT navigate
            // from the rendering pass. The input hook consumes the click first.
#ifdef GTASA
            if (skySaveTab && i >= 0 && i < SkyUI::SkyUI::NUM_TABS) {
                SkyUI::saveTabHitboxes[i] = rect;
                SkyUI::saveTabHitboxesValid[i] = true;
            }
            hover = MenuNav::CheckHover(_this, rect);
#else
            hover = MenuNav::CheckHover(_this, rect);
#endif

#if SKYUI_IS_LCS
            if (SkyUI::currentTab == i)
                c = CRGBA(219, 36, 38, SkyUI::GetAlpha());
#endif

#ifdef GTASA
            if (SkyUI::currentTab == i)
                c = HudColour.GetRGB(HUD_COLOUR_WHITE, SkyUI::GetAlpha());
#endif

            if (hover && SkyUI::currentTab != i) {
#ifdef GTA3
                c = CRGBA(205, 205, 205, SkyUI::GetAlpha());
#elif defined(GTAVC)
                c = CRGBA(25, 130, 70, SkyUI::GetAlpha());
#elif defined(GTASA)
                // No separate hover color for GTA SA.
#endif

                if (hover == 2
#ifdef GTASA
                    && !skySaveTab
#endif
                ) {
#ifdef GTASA
                    if (NativePages::IsDeletePage(_this)) {
                        // A tab change can never authorize deletion.
                        Gallery::galleryDeleteTargetPath.clear();
                        NativePages::deleteYesPressed = false;
                    }
#endif
#ifdef GTASA
                    if (NativePages::IsDeletePage(_this) || NativePages::IsCameraSuccessPage(_this) || NativePages::IsPhotoRemovedPage(_this)) {
                        // SKYUI_CAMERA_NATIVE_SUCCESS_V203: footer SkyUI::tabs may navigate.
                        if (NativePages::IsCameraSuccessPage(_this)) {
                            ResetCameraPreviewState();
                        }
                        MenuNav::EnterTab(_this, i, true);
                    } else
#endif
                    MenuNav::SwitchTab(_this, i);
                }
            }

            // Clicking the already-selected tab should enter its page too.
            if (hover == 2 && wasSelectedTab && (SkyUI::currentInput == SkyUI::INPUT_TAB
#ifdef GTASA
                 || NativePages::IsDeletePage(_this) || NativePages::IsCameraSuccessPage(_this) || NativePages::IsPhotoRemovedPage(_this)
#endif
                )
#ifdef GTASA
                && !skySaveTab
#endif
            ) {
#if defined(GTASA)
                if (NativePages::IsCameraSuccessPage(_this)) {
                    ResetCameraPreviewState();
                }
#endif
                MenuNav::EnterTab(_this, i, true);
            }

#ifdef GTASA
            selectedTab = (SkyUI::currentTab == i) ||
                (SkyUI::skyOgTab && i == SkyUI::TAB_DIS &&
                 _this->m_nCurrentMenuPage == MENUPAGE_DISPLAY_ADVANCED);
            DrawSATabVisual(i, x, y, strWidth, str, selectedTab, hover != 0);
#else
            CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));
            CFont::SetColor(c);
            CFont::PrintString(x, y, str);
#endif
        }
    }

void Renderer::DrawFront(CMenuManager* _this) {
        int32_t count = 0;
        uint32_t i = 0;
        float totalWidth = 0.0f, startX = 0.0f, currentX = 0.0f, spacing = 0.0f, y = 0.0f, strWidth = 0.0f;
        const plugin::char_t* str = nullptr;
#ifdef GTAVC
        static float layoutWidth = 0, layoutHeight = 0, layoutAspect = 0;
        float widestRow = 0.0f, reservedSpacing = 0.0f, rowRoom = 0.0f;
        int visibleTabs = 0;
        size_t idx = 0;
#endif
#ifdef GTASA
        float skyTabFontX = 0.0f, skyTabFontY = 0.0f, saFirstRowWidth = 0.0f, saSecondRowWidth = 0.0f;
        int32_t saVisibleTabCount = 0, saFirstRowCount = 0, saSecondRowCount = 0;
#endif
#if defined(GTA3) && !SKYUI_IS_LCS
        float naturalWidth = 0.0f, availableWidth = 0.0f;
#endif

#ifdef GTASA
        // Dedicated Save Photo confirmation owns the visible UI.
        if (Gallery::cameraPreviewActive && !NativePages::IsCameraSuccessPage(_this))
            return;
#endif
#ifdef GTASA
        // SKYUI_NATIVE_DELETE_V597: external native page may draw the safe
        // generic SkyUI SkyUI::tabs/helpers; never index aScreens with its page ID.
        if ((!SkyUI::KnownMenu(_this) && !NativePages::IsDeletePage(_this) && !NativePages::IsCameraSuccessPage(_this) && !NativePages::IsPhotoRemovedPage(_this)) ||
            SCREEN_WIDTH <= 0 || SCREEN_HEIGHT <= 0) return;
#else
        if (!SkyUI::KnownMenu(_this) || SCREEN_WIDTH <= 0 || SCREEN_HEIGHT <= 0) return;
#endif
        if (SkyUI::timeToWaitBeforeStateChange == -1)
            return;

        if (_this->m_nPrefsLanguage != SkyUI::previousLanguage) {
            if (SkyUI::previousLanguage != -1) {
#ifdef GTA3
                _this->m_bFrontEnd_ReloadObrTxtGxt = true;
                _this->InitialiseChangedLanguageSettings();
#elif defined(GTAVC)
                _this->m_bFrontEnd_ReloadObrTxtGxt = true;
#endif
            }
#ifdef GTAVC
            SkyUI::updateItemPoly = true;
            SkyUI::updateBackPoly = true;
#endif
            SkyUI::UpdateText(_this);
            SkyUI::previousLanguage = _this->m_nPrefsLanguage;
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
        if (layoutWidth != SCREEN_WIDTH || layoutHeight != SCREEN_HEIGHT || layoutAspect != GetAspectRatio()) {
            layoutWidth = SCREEN_WIDTH; layoutHeight = SCREEN_HEIGHT; layoutAspect = GetAspectRatio();
            SkyUI::updateItemPoly = true;
            SkyUI::updateBackPoly = true;
        }
#endif
        if (SkyUI::SettingsActive()) {
#ifdef GTASA
            // Native SA frontend text has already been queued.
            // Flush it before SkyUI queues the settings overlay text.
            CFont::DrawFonts();
#endif
            Input::DrawControllerSettings(_this);
            return;
        }

        // SKYUI_CONTROLS_HELPER_STAGE1_V1
        // Native SA draws Foot/Vehicle binding tables; SkyUI only adds prompts.
        if (_this->m_nCurrentMenuPage == MENUPAGE_KEYBOARD_CONTROLS) {
            if (skyMenuOptions.controlsHelperEnabled && SkyUI::currentInput == SkyUI::INPUT_STANDARD)
                HelpPrompts::DisplayHelpPrompts(_this);
            return;
        }

        if (_this->m_nCurrentMenuPage == SkyUI::MENUPAGE_CONTROLLER_PS2)
            DrawControllerScreen(_this);

#ifdef GTA3
        if (_this->m_nCurrentMenuPage == MENUPAGE_STATS)
            DrawStats(_this);
#endif

        HelpPrompts::DisplayHelpPrompts(_this);

#if SKYUI_IS_LCS
        if (_this->m_nCurrentMenuPage == MENUPAGE_MAP && SkyUI::currentInput == SkyUI::INPUT_STANDARD)
            return;
#endif

#if defined(GTASA) || defined(GTA3)
#ifdef GTASA
        // Native page header is already drawn by onDrawStandardMenu.after.
        if (!NativePages::IsDeletePage(_this) && !NativePages::IsCameraSuccessPage(_this) && !NativePages::IsPhotoRemovedPage(_this))
#endif
            DrawHeader(_this);
#endif

#ifdef GTASA
        // Full-screen SA map: keep map help/header, hide normal bottom SkyUI::tabs.
        if (_this->m_nCurrentMenuPage == MENUPAGE_MAP && SkyUI::currentInput == SkyUI::INPUT_STANDARD)
            return;
        // SKYUI_GALLERY_FULLVIEW2_V208_HIDE_TABS
        // DrawHelpText and DrawHeader already ran. Hide SkyUI::tabs only in Full View 2.
        // Keep the existing Full View 2 DELETE/BACK/SKIP/SCROLL helpers.
        if (_this->m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY &&
            Gallery::galleryFullView && Gallery::galleryFullView2 &&
            SkyUI::currentInput == SkyUI::INPUT_STANDARD && !Gallery::cameraPreviewActive)
            return;
#endif
#ifdef GTASA
        // SKYUI_SAVE_SLOT_SHOW_GAME_TABS_V1
        // The save-slot list is a native submenu: show the same bottom
        // SkyUI SkyUI::tabs as the GAME menu, with protected input routing.
        // Keep confirmation/overwrite/save-progress pages unchanged.
        if (SkyUI::saveMenuActive &&
            _this->m_nCurrentMenuPage != MENUPAGE_CHOOSE_SAVE_SLOT)
            return;
#else
        if (SkyUI::saveMenuActive)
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

#if defined(GTA3) && !SKYUI_IS_LCS
        CFont::SetDropShadowPosition(0);
        CFont::SetCentreOff();
        CFont::SetRightJustifyOff();
        CFont::SetFontStyle(0);
        CFont::SetScale(ScaleX(0.28f * skyMenuOptions.tabScale), ScaleY(0.54f * skyMenuOptions.tabScale));
#elif SKYUI_IS_LCS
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
#elif defined(GTAVC)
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
#elif defined(GTASA)
        CFont::SetEdge(0);
        CFont::SetDropShadowPosition(0);
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetFontStyle(FONT_PRICEDOWN);

        // SKYUI_V268_UNIFIED_SCALE_PHASE1
        // Same aspect-preserving font proportions on ALL SA menu SkyUI::tabs.
        skyTabFontX = ScaleY(0.5f * skyMenuOptions.tabScale);
        skyTabFontY = ScaleY(1.0f * skyMenuOptions.tabScale);

        CFont::SetScale(skyTabFontX, skyTabFontY);
        CFont::SetScaleForCurrentlanguage(
            skyTabFontX, skyTabFontY);
#endif

#ifdef GTASA
        for (i = 0; i < SkyUI::tabs.size(); ++i) {
            if (IsTabAvailable(_this, i))
                ++saVisibleTabCount;
        }

        // Initial frontend: 5 SkyUI::tabs = 3 + 2.
        // Loaded game:      9 SkyUI::tabs = 5 + 4.
        saFirstRowCount =
            SkyUI::skyOgTab
                ? (saVisibleTabCount <= 4 ? saVisibleTabCount : 4)
                : ((saVisibleTabCount <= 5) ? 3 : 5); // SKYUI_V253_OG_PAUSE_ROWS

        saSecondRowCount = saVisibleTabCount - saFirstRowCount;
        saFirstRowWidth = GetSaRowWidth(_this, 0, saFirstRowCount);
        saSecondRowWidth = saSecondRowCount > 0
            ? GetSaRowWidth(_this, saFirstRowCount, saSecondRowCount)
            : 0.0f;

        totalWidth = saFirstRowWidth;
        startX = (SCREEN_WIDTH - totalWidth) / 2.0f;
        currentX = startX;
        spacing = ScaleY(TABS_SPACING); // SKYUI_V290
        y = ScaleY((SkyUI::skyOgTab && _this->m_bGameNotLoaded) ? 421.0f : 410.0f); // SKYUI_V255_INITIAL_TAB_Y

#elif defined(GTAVC)
        widestRow = GetTotalTabsWidth(_this, 0);

        for (idx = 0; idx < SkyUI::tabs.size(); ++idx) {
            if (IsTabAvailable(_this, idx) && ++visibleTabs == 5) {
                widestRow = std::max(
                    widestRow,
                    GetTotalTabsWidth(_this, idx)
                );
                break;
            }
        }

        reservedSpacing = ScaleX(TABS_SPACING * 3.0f);
        rowRoom = ScaleX(560.0f);

        if (widestRow > rowRoom && widestRow > reservedSpacing) {
            CFont::SetScale(
                ScaleX(0.64f * skyMenuOptions.tabScale) *
                (rowRoom - reservedSpacing) /
                (widestRow - reservedSpacing),
                ScaleY(1.0f * skyMenuOptions.tabScale)
            );
        }

        totalWidth = GetTotalTabsWidth(_this, 0);
        startX = (SCREEN_WIDTH - totalWidth) / 2.0f;
        currentX = startX;
        spacing = ScaleX(TABS_SPACING);
        y = ScaleY(410.0f);

#else
        totalWidth = GetTotalTabsWidth(_this, 0);
        startX = (SCREEN_WIDTH - totalWidth) / 2.0f;
        currentX = startX;
        spacing = ScaleX(TABS_SPACING);
        y = ScaleY(410.0f);
#endif

        for (i = 0; i < SkyUI::tabs.size(); i++) {
            if (!IsTabAvailable(_this, i))
                continue;

#if defined(GTA3) && !SKYUI_IS_LCS
            currentX = ScaleXKeepCentered(SkyUI::tabs[count].x);
            y = ScaleY(SkyUI::tabs[count].y);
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
            str = GXTConfig::Get(SkyUI::tabs.at(i).str);
#else
            str = GXTConfig::Get(SkyUI::tabs.at(i).str);
#endif
#if defined(GTA3) && !SKYUI_IS_LCS
            CFont::SetScale(ScaleX(0.28f * skyMenuOptions.tabScale), ScaleY(0.54f * skyMenuOptions.tabScale));
            naturalWidth = CFont::GetStringWidth(str, false);
            availableWidth = ScaleX(58.0f);
            if (naturalWidth > availableWidth)
                CFont::SetScale(ScaleX(0.28f * skyMenuOptions.tabScale) * availableWidth / naturalWidth, ScaleY(0.54f * skyMenuOptions.tabScale));
#endif
#ifdef GTASA
            strWidth = SkyTabWidthFor(static_cast<int32_t>(i), str);
#else
            strWidth = CFont::GetStringWidth(str, false);
#endif
#ifdef GTASA
            DrawOneTab(_this, i, currentX, y, str);
#else
            DrawOneTab(_this, i, currentX, y, str);
#endif
#if !defined(GTA3) || SKYUI_IS_LCS
            currentX += strWidth + spacing;
#endif
            count++;
        }
    }
