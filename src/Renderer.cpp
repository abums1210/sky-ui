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

static float GetSARowWidth(CMenuManager* _this, int32_t firstVisible, int32_t wantedCount) {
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
                width += ScaleY(Settings::tabLayout.spacing); // SKYUI_V268_UNIFORM_TAB_SPACING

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

template <typename T, size_t N>
static constexpr size_t ArrayCount(const T (&)[N]) {
    return N;
}

#ifdef GTASA
static constexpr float kSAControllerRowY[9] = { -64.1f, -48.4f, -32.8f, -17.2f, -0.8f, 14.1f, 30.5f, 46.1f, 61.7f };

static void DrawSAControllerColumns(float x, float y) {
    const int layout = SkyUI::configLayout;
    const bool inCar = SkyUI::prefsDisplayOnFootInCar;
    const char* leftKeys[9] = {};
    const char* rightKeys[9] = {};
    int i = 0;

    if (SkyUI::prefsConfigSetup == 0 && inCar) {
        leftKeys[0] = layout ? "FEC_LL" : "FEC_RL"; leftKeys[1] = "FEC_CAW"; leftKeys[2] = "FEC_TSK";
        leftKeys[3] = "FEC_RSC"; leftKeys[4] = "FEC_NA"; leftKeys[5] = "FEC_RSP";
        leftKeys[6] = "FEC_VES"; leftKeys[7] = layout ? "FEC_HOR" : "FEC_HOV"; leftKeys[8] = "FEC_CAM";

        rightKeys[0] = layout ? "FEC_LL" : "FEC_RR"; rightKeys[1] = "FEC_HAB";
        rightKeys[2] = layout ? "FEC_BRA" : "FEC_REV"; rightKeys[3] = "FEC_EXV";
        rightKeys[4] = layout ? "FEC_FWE" : "FEC_ALW";
        rightKeys[5] = layout == 2 ? "FEC_THR" : layout == 1 ? "FEC_HCA" : "FEC_ACC";
        rightKeys[6] = layout ? "FEC_TUC" : "FEC_MCA"; rightKeys[7] = layout ? "FEC_SM3" : "FEC_GER";
        rightKeys[8] = "FEC_PAU";
    } else if (SkyUI::prefsConfigSetup == 0) {
        leftKeys[0] = layout ? "FEC_CWL" : "FEC_ZSO"; leftKeys[1] = "FEC_FWT"; leftKeys[2] = "FEC_TKP";
        leftKeys[3] = "FEC_GAM"; leftKeys[4] = "FEC_TKN"; leftKeys[5] = "FEC_GPM";
        leftKeys[6] = layout ? "FEC_MOV" : "FEC_STR"; leftKeys[7] = layout ? "FEC_CR3" : "FEC_DK3";
        leftKeys[8] = "FEC_CAM";

        rightKeys[0] = layout ? "FEC_CWR" : "FEC_ZSI"; rightKeys[1] = "FEC_TAR"; rightKeys[2] = "FEC_JMP";
        rightKeys[3] = layout == 2 ? "FEC_ENV" : layout == 1 ? "FEC_PKU" : "FEC_USE";
        rightKeys[4] = layout == 2 ? "FEC_DUW" : layout == 1 ? "FEC_ATT" : "FEC_FWE";
        rightKeys[5] = layout ? "FEC_SWF" : "FEC_RN2"; rightKeys[6] = layout ? "FEC_MCA" : "FEC_MSC";
        rightKeys[7] = "FEC_LB4"; rightKeys[8] = "FEC_PAU";
    } else if (SkyUI::prefsConfigSetup == 1 && inCar) {
        leftKeys[0] = layout ? "FEC_BRA" : "FEC_REV"; leftKeys[1] = "FEC_LL"; leftKeys[2] = "FEC_TSK";
        leftKeys[3] = "FEC_RSC"; leftKeys[4] = "FEC_NA"; leftKeys[5] = "FEC_RSP";
        leftKeys[6] = "FEC_VES"; leftKeys[7] = "FEC_HOV"; leftKeys[8] = layout ? "FEC_TRP" : "FEC_CAM";

        rightKeys[0] = "FEC_ACC"; rightKeys[1] = "FEC_LR"; rightKeys[2] = "FEC_NA";
        rightKeys[3] = "FEC_EXV"; rightKeys[4] = "FEC_ALW"; rightKeys[5] = "FEC_HCA";
        rightKeys[6] = "FEC_MCA"; rightKeys[7] = "FEC_GER"; rightKeys[8] = "FEC_PAU";
    } else if (SkyUI::prefsConfigSetup == 1) {
        leftKeys[0] = "FEC_TAR"; leftKeys[1] = "FEC_USE"; leftKeys[2] = "FEC_CWR";
        leftKeys[3] = "FEC_NA"; leftKeys[4] = "FEC_CWL"; leftKeys[5] = "FEC_NA";
        leftKeys[6] = "FEC_MOV"; leftKeys[7] = "FEC_CR3"; leftKeys[8] = layout ? "FEC_TRP" : "FEC_CAM";

        rightKeys[0] = "FEC_FWE"; rightKeys[1] = "FEC_NA"; rightKeys[2] = "FEC_JMP";
        rightKeys[3] = "FEC_ENV";
        rightKeys[4] = layout == 2 ? "FEC_DUW" : layout == 1 ? "FEC_ATT" : "FEC_FWE";
        rightKeys[5] = layout ? "FEC_SWF" : "FEC_RN2"; rightKeys[6] = "FEC_MCA";
        rightKeys[7] = "FEC_LB4"; rightKeys[8] = "FEC_PAU";
    } else {
        return;
    }

    CFont::SetOrientation(ALIGN_RIGHT);
    for (i = 0; i < 9; ++i)
        CFont::PrintString(x + ScaleX(Settings::controllerScreenLayout.labelColumnX.x), y + ScaleY(kSAControllerRowY[i]), GXTConfig::Get(leftKeys[i]));

    CFont::SetOrientation(ALIGN_LEFT);
    for (i = 0; i < 9; ++i)
        CFont::PrintString(x + ScaleX(Settings::controllerScreenLayout.labelColumnX.y), y + ScaleY(kSAControllerRowY[i]), GXTConfig::Get(rightKeys[i]));
}
#else
static constexpr ControllerScreenLabel kClassicSetup0Car[] = {
    { CTRL_SLOT_SHL_L, "FEC_LOL" }, { CTRL_SLOT_L_TOP_CAR, "FEC_RSC" }, { CTRL_SLOT_L_MID, "FEC_VES" }, { CTRL_SLOT_L_LOW, "FEC_VES" },
    { CTRL_SLOT_CENTER, "FEC_LB" }, { CTRL_SLOT_HORN, "FEC_HO3" }, { CTRL_SLOT_CAM, "FEC_CAM" }, { CTRL_SLOT_PAUSE, "FEC_PAU" },
    { CTRL_SLOT_SHL_R, "FEC_LOR" }, { CTRL_SLOT_R_TOP, "FEC_HND" }, { CTRL_SLOT_BRAKE, "FEC_BRA" },
    { CTRL_SLOT_R_Y1, "FEC_EXV" }, { CTRL_SLOT_R_Y2, "FEC_CAW" }, { CTRL_SLOT_R_Y3, "FEC_ACC" },
    { CTRL_SLOT_R_Y4, "FEC_TUC" }, { CTRL_SLOT_R_Y5, "FEC_SMT" }, { CTRL_SLOT_R_Y6, "FEC_R3" },
};
static constexpr ControllerScreenLabel kClassicSetup0Foot[] = {
    { CTRL_SLOT_SHL_L, "FEC_CWL" }, { CTRL_SLOT_L_TOP_FOOT, "FEC_LOF" }, { CTRL_SLOT_L_MID, "FEC_MOV" }, { CTRL_SLOT_L_LOW, "FEC_MOV" },
    { CTRL_SLOT_CAM, "FEC_CAM" }, { CTRL_SLOT_PAUSE, "FEC_PAU" }, { CTRL_SLOT_SHL_R, "FEC_CWR" },
    { CTRL_SLOT_R_TOP, "FEC_TAR" }, { CTRL_SLOT_JUMP, "FEC_JUM" },
    { CTRL_SLOT_R_Y1, "FEC_ENV" }, { CTRL_SLOT_R_Y2, "FEC_ATT" }, { CTRL_SLOT_R_Y3, "FEC_RUN" },
    { CTRL_SLOT_R_Y4, "FEC_FPC" }, { CTRL_SLOT_R_Y5, "FEC_LB3" }, { CTRL_SLOT_R_Y6, "FEC_R3" },
};
static constexpr ControllerScreenLabel kClassicSetup1Car[] = {
    { CTRL_SLOT_SHL_L, "FEC_LOL" }, { CTRL_SLOT_L_TOP_CAR, "FEC_HRN" }, { CTRL_SLOT_L_MID, "FEC_CAM" }, { CTRL_SLOT_L_LOW, "FEC_VES" },
    { CTRL_SLOT_CENTER, "FEC_LB" }, { CTRL_SLOT_HORN, "FEC_NA" }, { CTRL_SLOT_CAM, "FEC_RSC" }, { CTRL_SLOT_PAUSE, "FEC_PAU" },
    { CTRL_SLOT_SHL_R, "FEC_LOR" }, { CTRL_SLOT_R_TOP, "FEC_HND" }, { CTRL_SLOT_BRAKE, "FEC_BRA" },
    { CTRL_SLOT_R_Y1, "FEC_EXV" }, { CTRL_SLOT_R_Y2, "FEC_CAW" }, { CTRL_SLOT_R_Y3, "FEC_ACC" },
    { CTRL_SLOT_R_Y4, "FEC_TUC" }, { CTRL_SLOT_R_Y5, "FEC_SMT" }, { CTRL_SLOT_R_Y6, "FEC_R3" },
};
static constexpr ControllerScreenLabel kClassicSetup1Foot[] = {
    { CTRL_SLOT_SHL_L, "FEC_CWL" }, { CTRL_SLOT_L_TOP_FOOT, "FEC_LOF" }, { CTRL_SLOT_L_MID, "FEC_CAM" }, { CTRL_SLOT_L_LOW, "FEC_MOV" },
    { CTRL_SLOT_CAM, "FEC_NA" }, { CTRL_SLOT_PAUSE, "FEC_PAU" }, { CTRL_SLOT_SHL_R, "FEC_CWR" },
    { CTRL_SLOT_R_TOP, "FEC_TAR" }, { CTRL_SLOT_JUMP, "FEC_JUM" },
    { CTRL_SLOT_R_Y1, "FEC_ENV" }, { CTRL_SLOT_R_Y2, "FEC_ATT" }, { CTRL_SLOT_R_Y3, "FEC_RUN" },
    { CTRL_SLOT_R_Y4, "FEC_FPC" }, { CTRL_SLOT_R_Y5, "FEC_LB3" }, { CTRL_SLOT_R_Y6, "FEC_R3" },
};
static constexpr ControllerScreenLabel kClassicSetup2Car[] = {
    { CTRL_SLOT_SHL_L, "FEC_LOL" }, { CTRL_SLOT_L_TOP_CAR, "FEC_EXV" }, { CTRL_SLOT_L_MID, "FEC_VES" }, { CTRL_SLOT_L_LOW, "FEC_VES" },
    { CTRL_SLOT_CENTER, "FEC_LB" }, { CTRL_SLOT_HORN, "FEC_RS3" }, { CTRL_SLOT_CAM, "FEC_CAM" }, { CTRL_SLOT_PAUSE, "FEC_PAU" },
    { CTRL_SLOT_SHL_R, "FEC_LOR" }, { CTRL_SLOT_R_TOP, "FEC_HRN" }, { CTRL_SLOT_BRAKE, "FEC_BRA" },
    { CTRL_SLOT_R_Y1, "FEC_HND" }, { CTRL_SLOT_R_Y2, "FEC_CAW" }, { CTRL_SLOT_R_Y3, "FEC_ACC" },
    { CTRL_SLOT_R_Y4, "FEC_TUC" }, { CTRL_SLOT_R_Y5, "FEC_SMT" }, { CTRL_SLOT_R_Y6, "FEC_R3" },
};
static constexpr ControllerScreenLabel kClassicSetup2Foot[] = {
    { CTRL_SLOT_SHL_L, "FEC_CWL" }, { CTRL_SLOT_L_TOP_FOOT, "FEC_ENV" }, { CTRL_SLOT_L_MID, "FEC_MOV" }, { CTRL_SLOT_L_LOW, "FEC_MOV" },
    { CTRL_SLOT_CAM, "FEC_CAM" }, { CTRL_SLOT_PAUSE, "FEC_PAU" }, { CTRL_SLOT_SHL_R, "FEC_CWR" },
    { CTRL_SLOT_R_TOP, "FEC_TAR" }, { CTRL_SLOT_JUMP, "FEC_JUM" },
    { CTRL_SLOT_R_Y1, "FEC_LOF" }, { CTRL_SLOT_R_Y2, "FEC_RUN" }, { CTRL_SLOT_R_Y3, "FEC_ATT" },
    { CTRL_SLOT_R_Y4, "FEC_FPC" }, { CTRL_SLOT_R_Y5, "FEC_LB3" }, { CTRL_SLOT_R_Y6, "FEC_R3" },
};
static constexpr ControllerScreenLabel kClassicSetup3Car[] = {
    { CTRL_SLOT_SHL_L, "FEC_LOL" }, { CTRL_SLOT_L_TOP_CAR, "FEC_HAB" }, { CTRL_SLOT_L_MID, "FEC_TUC" }, { CTRL_SLOT_L_LOW, "FEC_VES" },
    { CTRL_SLOT_CENTER, "FEC_LB" }, { CTRL_SLOT_HORN, "FEC_HO3" }, { CTRL_SLOT_CAM, "FEC_CAM" }, { CTRL_SLOT_PAUSE, "FEC_PAU" },
    { CTRL_SLOT_SHL_R, "FEC_LOR" }, { CTRL_SLOT_R_TOP, "FEC_CAW" }, { CTRL_SLOT_BRAKE, "FEC_SMT" },
    { CTRL_SLOT_R_Y1, "FEC_EXV" }, { CTRL_SLOT_R_Y2, "FEC_RSC" }, { CTRL_SLOT_R_Y3, "FEC_NA" },
    { CTRL_SLOT_R_Y4, "FEC_ACC" }, { CTRL_SLOT_R_Y5, "FEC_BRA" },
};
static constexpr ControllerScreenLabel kClassicSetup3Foot[] = {
    { CTRL_SLOT_SHL_L, "FEC_CWL" }, { CTRL_SLOT_L_TOP_FOOT, "FEC_TAR" }, { CTRL_SLOT_L_MID, "FEC_NA" }, { CTRL_SLOT_L_LOW, "FEC_MOV" },
    { CTRL_SLOT_CAM, "FEC_CAM" }, { CTRL_SLOT_PAUSE, "FEC_PAU" }, { CTRL_SLOT_SHL_R, "FEC_CWR" },
    { CTRL_SLOT_R_TOP, "FEC_ATT" }, { CTRL_SLOT_JUMP, "FEC_JUM" },
    { CTRL_SLOT_R_Y1, "FEC_ENV" }, { CTRL_SLOT_R_Y2, "FEC_LOF" }, { CTRL_SLOT_R_Y3, "FEC_RUN" },
    { CTRL_SLOT_R_Y4, "FEC_FPC" }, { CTRL_SLOT_R_Y5, "FEC_LB3" }, { CTRL_SLOT_R_Y6, "FEC_R3" },
};
static constexpr ControllerScreenLabel kClassicSetup4Car[] = {
    { CTRL_SLOT_SHL_L, "FEC_BRA" }, { CTRL_SLOT_L_TOP_CAR, "FEC_CAW" }, { CTRL_SLOT_L_MID_RS, "FEC_RS" }, { CTRL_SLOT_L_LOW, "FEC_VES" },
    { CTRL_SLOT_CAM_CENTER, "FEC_CRE" }, { CTRL_SLOT_CENTER, "FEC_NA" }, { CTRL_SLOT_HORN, "FEC_HO3" },
    { CTRL_SLOT_PAUSE, "FEC_PAU" }, { CTRL_SLOT_SHL_R, "FEC_ACC" }, { CTRL_SLOT_R_TOP, "FEC_LOC" }, { CTRL_SLOT_JUMP, "FEC_NA" },
    { CTRL_SLOT_R_Y1, "FEC_EXV" }, { CTRL_SLOT_R_Y2, "FEC_NA" }, { CTRL_SLOT_R_Y3, "FEC_HND" },
    { CTRL_SLOT_R_Y4, "FEC_TUC" }, { CTRL_SLOT_R_Y5, "FEC_SMT" }, { CTRL_SLOT_R_Y6, "FEC_R3" },
};
static constexpr ControllerScreenLabel kClassicSetup4Foot[] = {
    { CTRL_SLOT_SHL_L, "FEC_TAR" }, { CTRL_SLOT_L_TOP_FOOT, "FEC_NA" }, { CTRL_SLOT_L_MID, "FEC_CWE" }, { CTRL_SLOT_L_LOW, "FEC_MOV" },
    { CTRL_SLOT_CAM_CENTER, "FEC_CRE" }, { CTRL_SLOT_PAUSE, "FEC_PAU" }, { CTRL_SLOT_SHL_R, "FEC_ATT" },
    { CTRL_SLOT_R_TOP, "FEC_CEN" }, { CTRL_SLOT_JUMP, "FEC_JUM" },
    { CTRL_SLOT_R_Y1, "FEC_ENV" }, { CTRL_SLOT_R_Y2, "FEC_ATT" }, { CTRL_SLOT_R_Y3, "FEC_RUN" },
    { CTRL_SLOT_R_Y4, "FEC_FPC" }, { CTRL_SLOT_R_Y5, "FEC_LB3" }, { CTRL_SLOT_R_Y6, "FEC_R3" },
};

static void DrawClassicControllerLabels(float x, float y, int setup, bool inCar, int& arrowIndex) {
    const auto& cfg = Settings::controllerScreenLayout;
    const ControllerScreenLabel* labels = nullptr;
    size_t count = 0, i = 0;
    float ox = 0.0f, oy = 0.0f;
    eFontAlignment align = ALIGN_LEFT;

    switch (setup * 2 + (inCar ? 0 : 1)) {
        case 0: labels = kClassicSetup0Car;  count = ArrayCount(kClassicSetup0Car);  arrowIndex = 1; break;
        case 1: labels = kClassicSetup0Foot; count = ArrayCount(kClassicSetup0Foot); arrowIndex = 0; break;
        case 2: labels = kClassicSetup1Car;  count = ArrayCount(kClassicSetup1Car);  arrowIndex = 3; break;
        case 3: labels = kClassicSetup1Foot; count = ArrayCount(kClassicSetup1Foot); arrowIndex = 2; break;
        case 4: labels = kClassicSetup2Car;  count = ArrayCount(kClassicSetup2Car);  arrowIndex = 1; break;
        case 5: labels = kClassicSetup2Foot; count = ArrayCount(kClassicSetup2Foot); arrowIndex = 0; break;
        case 6: labels = kClassicSetup3Car;  count = ArrayCount(kClassicSetup3Car);  arrowIndex = 1; break;
        case 7: labels = kClassicSetup3Foot; count = ArrayCount(kClassicSetup3Foot); arrowIndex = 0; break;
        case 8: labels = kClassicSetup4Car;  count = ArrayCount(kClassicSetup4Car);  arrowIndex = 1; break;
        case 9: labels = kClassicSetup4Foot; count = ArrayCount(kClassicSetup4Foot); arrowIndex = 0; break;
        default: return;
    }

    for (i = 0; i < count; ++i) {
        align = ALIGN_LEFT;
        switch (labels[i].slot) {
            case CTRL_SLOT_SHL_L: align = ALIGN_RIGHT; ox = -cfg.shoulderLabelOffset.x; oy = cfg.shoulderLabelOffset.y; break;
            case CTRL_SLOT_SHL_R: align = ALIGN_LEFT; ox = cfg.shoulderLabelOffset.x; oy = cfg.shoulderLabelOffset.y; break;
            case CTRL_SLOT_L_TOP_CAR: align = ALIGN_RIGHT; ox = cfg.labelColumnX.x; oy = -60.0f; break;
            case CTRL_SLOT_L_TOP_FOOT: align = ALIGN_RIGHT; ox = cfg.labelColumnX.x; oy = -64.0f; break;
            case CTRL_SLOT_L_MID_RS: align = ALIGN_RIGHT; ox = cfg.labelColumnX.x; oy = -30.0f; break;
            case CTRL_SLOT_L_MID: align = ALIGN_RIGHT; ox = cfg.labelColumnX.x; oy = -24.0f; break;
            case CTRL_SLOT_L_LOW: align = ALIGN_RIGHT; ox = cfg.labelColumnX.x; oy = 10.0f; break;
            case CTRL_SLOT_CENTER: align = ALIGN_CENTER; ox = cfg.centerLabelOffset.x; oy = cfg.centerLabelOffset.y; break;
            case CTRL_SLOT_HORN: align = ALIGN_LEFT; ox = cfg.hornLabelOffset.x; oy = cfg.hornLabelOffset.y; break;
            case CTRL_SLOT_CAM: align = ALIGN_LEFT; ox = cfg.camLabelOffset.x; oy = cfg.camLabelOffset.y; break;
            case CTRL_SLOT_CAM_CENTER: align = ALIGN_CENTER; ox = cfg.camLabelOffset.x; oy = cfg.camLabelOffset.y; break;
            case CTRL_SLOT_PAUSE: align = ALIGN_LEFT; ox = cfg.pauseLabelOffset.x; oy = cfg.pauseLabelOffset.y; break;
            case CTRL_SLOT_R_TOP: align = ALIGN_LEFT; ox = cfg.labelColumnX.y; oy = -64.0f; break;
            case CTRL_SLOT_JUMP: align = ALIGN_RIGHT; ox = cfg.jumpLabelOffset.x; oy = cfg.jumpLabelOffset.y; break;
            case CTRL_SLOT_BRAKE: align = ALIGN_RIGHT; ox = cfg.brakeLabelOffset.x; oy = cfg.brakeLabelOffset.y; break;
            case CTRL_SLOT_R_Y1: align = ALIGN_LEFT; ox = cfg.labelColumnX.y; oy = -34.0f; break;
            case CTRL_SLOT_R_Y2: align = ALIGN_LEFT; ox = cfg.labelColumnX.y; oy = -22.0f; break;
            case CTRL_SLOT_R_Y3: align = ALIGN_LEFT; ox = cfg.labelColumnX.y; oy = -8.0f; break;
            case CTRL_SLOT_R_Y4: align = ALIGN_LEFT; ox = cfg.labelColumnX.y; oy = 10.0f; break;
            case CTRL_SLOT_R_Y5: align = ALIGN_LEFT; ox = cfg.labelColumnX.y; oy = 20.0f; break;
            case CTRL_SLOT_R_Y6: align = ALIGN_LEFT; ox = cfg.labelColumnX.y; oy = 30.0f; break;
        }
        CFont::SetOrientation(align);
        CFont::PrintString(x + ScaleX(ox), y + ScaleY(oy), GXTConfig::Get(labels[i].key));
    }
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
        CFont::SetScale(ScaleX(Settings::headerLayout.scale.x), ScaleY(Settings::headerLayout.scale.y));
        CFont::PrintString(ScaleX(Settings::headerLayout.position.x + SkyUI::GetMenuOffsetX()), ScaleY(Settings::headerLayout.position.y), UpperCase(GXTConfig::Get(SkyUI::tabs.at(SkyUI::currentTab).str)));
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
            CFont::SetScale(ScaleX(Settings::headerLayout.scale.x), ScaleY(Settings::headerLayout.scale.y));
            CFont::PrintString(SCREEN_WIDTH - ScaleX(Settings::headerLayout.position.x + SkyUI::GetMenuOffsetX()), ScaleY(Settings::headerLayout.position.y), UpperCase(GXTConfig::Get(SkyUI::tabs.at(SkyUI::currentTab).str)));
        }
        else {
            CFont::SetScale(ScaleX(Settings::headerLayout.scale.x), ScaleY(Settings::headerLayout.scale.y));
            CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::headerLayout.position.x + SkyUI::GetMenuOffsetX()), ScaleY(Settings::headerLayout.position.y), UpperCase(GXTConfig::Get(SkyUI::tabs.at(SkyUI::currentTab).str)));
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
            CFont::SetScale(ScaleY(Settings::headerLayout.scale.x),
                            ScaleY(Settings::headerLayout.scale.y));
            headerX = ScaleX(Settings::headerLayout.position.x);
            headerY = ScaleY(Settings::headerLayout.position.y);
            // SKYUI_GALLERY_V57_HEADER: only the redefine page gets its own heading.
            // Gallery stays Gallery; Delete Photo remains inside its confirmation.
            headerText =
                (NativePages::IsDeletePage(_this) || NativePages::IsCameraSuccessPage(_this) || NativePages::IsPhotoRemovedPage(_this))
                    ? NativePages::DeletePageText("FEP_QUI")
                    : (_this->m_nCurrentMenuPage == MENUPAGE_REDEFINE_CONTROLS
                        ? GXTConfig::Get("FEC_RED")
                        : GXTConfig::Get(aScreens[_this->m_nCurrentMenuPage].m_ScreenName));

            // SKYUI_V25_HEADER_RENDER
            thickness = Settings::headerLayout.outlineThickness;
            spacing = ScaleX(Settings::headerLayout.letterSpacing);

            if (!_this->m_bGameNotLoaded &&
                Settings::headerLayout.outlineEnabled && thickness > 0.0f) {
                CFont::SetColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));

                PrintHeaderTracked(headerX - thickness, headerY, headerText, spacing, Settings::headerLayout.wordSpacing);
                PrintHeaderTracked(headerX + thickness, headerY, headerText, spacing, Settings::headerLayout.wordSpacing);
                PrintHeaderTracked(headerX, headerY - thickness, headerText, spacing, Settings::headerLayout.wordSpacing);
                PrintHeaderTracked(headerX, headerY + thickness, headerText, spacing, Settings::headerLayout.wordSpacing);
            }

            CFont::SetColor(CRGBA(172, 203, 241, SkyUI::GetAlpha()));
            PrintHeaderTracked(headerX, headerY, headerText, spacing, Settings::headerLayout.wordSpacing);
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
        CFont::SetScale(ScaleX(CONSOLE_MENU_SCALE_X * Settings::statsLayout.scale), ScaleY(CONSOLE_MENU_SCALE_Y * Settings::statsLayout.scale));

        spacing = Settings::statsLayout.rowSpacing;
        crimRaY = Settings::statsLayout.crimRaY;
        startY = crimRaY + 24.0f;
        endY = DEFAULT_SCREEN_HEIGHT - (startY + (spacing * 2));

        for (i = 1; i < numLines; i++) {
            _this->CostructStatLine(i);

            y = (startY + SkyUI::statsScrollY) + spacing * i;
            alpha = CalculateAlpha(y, startY, endY);

            CFont::SetColor(CRGBA(225, 225, 225, SkyUI::GetAlpha(255 * alpha)));
            CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha(255 * alpha)));

            CFont::SetOrientation(ALIGN_LEFT);
            CFont::PrintString(ScaleXKeepCentered(Settings::statsLayout.marginX + SkyUI::GetMenuOffsetX()), ScaleY(y), gUString);

            CFont::SetOrientation(ALIGN_RIGHT);
            CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::statsLayout.marginX + SkyUI::GetMenuOffsetX()), ScaleY(y), gUString2);
        }

        CFont::SetColor(CRGBA(225, 225, 225, SkyUI::GetAlpha(255)));
        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha(255)));

#if SKYUI_IS_LCS
        Skins::SetLCSFontStyle(false);
#endif

        CFont::SetOrientation(ALIGN_LEFT);
        CFont::PrintString(ScaleXKeepCentered(Settings::statsLayout.marginX + SkyUI::GetMenuOffsetX()), ScaleY(crimRaY), TheText.Get("CRIMRA"));

        CFont::SetOrientation(ALIGN_RIGHT);
        CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::statsLayout.marginX + SkyUI::GetMenuOffsetX()), ScaleY(crimRaY), plugin::FormatStatic(L"%ls (%d)", CStats::FindCriminalRatingString(), CStats::FindCriminalRatingNumber()));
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
        CFont::SetScale(ScaleX(Settings::controllerScreenLayout.hintScale.x), ScaleY(Settings::controllerScreenLayout.hintScale.y));
        CFont::SetColor(CRGBA(225, 225, 225, SkyUI::GetAlpha()));
        if (Settings::ui.showGInputHint) Renderer::PrintPlain(ScaleXKeepCentered(Settings::controllerScreenLayout.hintPos.x), ScaleY(Settings::controllerScreenLayout.hintPos.y), Input::ShowControllerPrompts() ?
            "Back/Select: Controller settings" : "F6 / click here: Controller settings");

        #ifdef GTASA
        x = ScaleXKeepCentered(Settings::controllerScreenLayout.diagramPos.x);
        // V276: Reserve room above the diagram for the fourth settings row.
        y = ScaleY(Settings::controllerScreenLayout.diagramPos.y);
#else
        x = ScaleXKeepCentered(Settings::controllerScreenLayout.diagramPos.x + SkyUI::GetMenuOffsetX());
        y = ScaleY(Settings::controllerScreenLayout.diagramPos.y);
#endif
        halfw = ScaleX(Settings::controllerScreenLayout.diagramHalfSize.x);
        halfh = ScaleY(Settings::controllerScreenLayout.diagramHalfSize.y);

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
        DrawSAControllerColumns(x, y);
#else
        DrawClassicControllerLabels(x, y, SkyUI::prefsConfigSetup, SkyUI::prefsDisplayOnFootInCar, arrowIndex);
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
            start = ScaleXKeepCentered(Settings::radioLayout.startPos.x + SkyUI::GetMenuOffsetX());
            x = start;
            y = ScaleY(Settings::radioLayout.startPos.y);
            scale = ScaleY(Settings::radioLayout.iconSize);
            scaling = scale + ScaleX(Settings::radioLayout.iconGap);
            mp3 = DMAudio.IsMP3RadioChannelAvailable();

            for (radioIdx = 0; radioIdx < 10; radioIdx++) {
                if (radioIdx == 9 && !mp3)
                    break;

                Renderer::DrawRadioIcon(_this, radioIdx, x, y, scale);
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
                Renderer::DrawSlider(_this, x, ScaleY(92.0f), _this->m_nPrefsBrightness / 512.0f, action);
                break;
            case MENUACTION_DRAWDIST:
                Renderer::DrawSlider(_this, x, ScaleY(92.0f + 22.0f), (_this->m_fPrefsLOD - 0.8f) * 1.0f, action);
                break;
            case MENUACTION_MUSICVOLUME:
                Renderer::DrawSlider(_this, x, ScaleY(92.0f), _this->m_nPrefsMusicVolume / 128.0f, action);
                break;
            case MENUACTION_SFXVOLUME:
                Renderer::DrawSlider(_this, x, ScaleY(92.0f + 22.0f), _this->m_nPrefsSfxVolume / 128.0f,  action);
                break;
            case MENUACTION_MOUSESENS:
                Renderer::DrawSlider(_this, x, ScaleY(92.0f), TheCamera.m_fMouseAccelHorzntal * 200.0f, action);
                break;
            }
#elif defined(GTAVC)
            y = (aScreens[_this->m_nCurrentMenuPage].m_aEntries[i].m_nY * DEFAULT_SCREEN_HEIGHT / 448.0f) + 16.0f;

            switch (action) {
            case MENUACTION_BRIGHTNESS:
                Renderer::DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), _this->m_nPrefsBrightness / 384.0f, action);
                break;
            case MENUACTION_DRAWDIST:
                Renderer::DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), (_this->m_fPrefsLOD - 0.925f) / 0.875f, action);
                break;
            case MENUACTION_MUSICVOLUME:
                Renderer::DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), _this->m_nPrefsMusicVolume / 64.0f, action);
                break;
            case MENUACTION_SFXVOLUME:
                Renderer::DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), _this->m_nPrefsSfxVolume / 64.0f, action);
                break;
            case MENUACTION_MOUSESENS:
                Renderer::DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), TheCamera.m_fMouseAccelHorzntal * 200.0f, action);
                break;

#ifdef GTAVC
            case MENUACTION_MP3VOLUMEBOOST:
                if (_this->m_nPrefsAudio3DProviderIndex != -3 && DMAudio.IsMP3RadioChannelAvailable())
                    Renderer::DrawSlider(_this, ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 196.0f + SkyUI::GetMenuOffsetX()), ScaleY(y), _this->m_nPrefsMP3BoostVolume / 64.0f, action);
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
            width += ScaleX(letterSpacing - Settings::tabLayout.tracking * Settings::ui.tabScale) *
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

        tracking = ScaleX(Settings::tabLayout.tracking * Settings::ui.tabScale - letterSpacing);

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

        spacing = ScaleX(Settings::tabLayout.spacing);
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

        if (!Settings::tabLayout.hoverScaleEnabled) {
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
        CRGBA c(Settings::tabLayout.normalColor.r, Settings::tabLayout.normalColor.g, Settings::tabLayout.normalColor.b, SkyUI::GetAlpha());
        float tabHoverProgress = 0.0f, scaleFactorX = 1.0f, scaleFactorY = 1.0f;
        float baseScaleX = 0.0f, baseScaleY = 0.0f, animatedX = 0.0f;

        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));

        // Keyboard/controller focus: white.
        // Mouse hover: pale yellow.
        if (tabKeyboardHover || selectedTab) {
            c = CRGBA(Settings::tabLayout.selectedColor.r, Settings::tabLayout.selectedColor.g, Settings::tabLayout.selectedColor.b, SkyUI::GetAlpha());
        } else if (mouseHover) {
            c = CRGBA(Settings::tabLayout.hoverColor.r, Settings::tabLayout.hoverColor.g, Settings::tabLayout.hoverColor.b, SkyUI::GetAlpha());
        }
        CFont::SetColor(c);

        tabHoverProgress = GetSkyTabHoverProgress(tab, tabHovered);
        scaleFactorX = 1.0f + (Settings::tabLayout.hoverScale.x - 1.0f) * tabHoverProgress;
        scaleFactorY = 1.0f + (Settings::tabLayout.hoverScale.y - 1.0f) * tabHoverProgress;
        baseScaleX = ScaleY(Settings::tabLayout.scale.x * Settings::ui.tabScale);
        baseScaleY = ScaleY(Settings::tabLayout.scale.y * Settings::ui.tabScale);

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

#ifdef GTAVC
        if (i == SkyUI::currentTab && SkyUI::currentInput == SkyUI::INPUT_TAB)
            Renderer::UpdateItemPoly(_this, x + strWidth / 2, y + ScaleY(10.0f), ScaleX(4.0f) + strWidth / 2, ScaleY(10.0f));
#endif

        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void*)rwFILTERNEAREST);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);

        rect.left = x + ScaleX(-4.0f);
        rect.top = y + ScaleY(-3.5f);
        rect.right = rect.left + ScaleX(130.0f);
        rect.bottom = rect.top + ScaleY(36.5f);

#ifdef GTA3
        c = CRGBA(Settings::tabLayout.normalColor.r, Settings::tabLayout.normalColor.g, Settings::tabLayout.normalColor.b, SkyUI::GetAlpha());
#elif defined(GTAVC)
        c = CRGBA(Settings::tabLayout.normalColor.r, Settings::tabLayout.normalColor.g, Settings::tabLayout.normalColor.b, SkyUI::GetAlpha());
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
                c = CRGBA(Settings::tabLayout.selectedColor.r, Settings::tabLayout.selectedColor.g, Settings::tabLayout.selectedColor.b, SkyUI::GetAlpha());
#endif

#ifdef GTASA
            if (SkyUI::currentTab == i)
                c = HudColour.GetRGB(HUD_COLOUR_WHITE, SkyUI::GetAlpha());
#endif

            if (hover && SkyUI::currentTab != i) {
#if defined(GTA3) || defined(GTAVC)
                c = CRGBA(Settings::tabLayout.hoverColor.r, Settings::tabLayout.hoverColor.g, Settings::tabLayout.hoverColor.b, SkyUI::GetAlpha());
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
                            Gallery::ResetCameraPreviewState();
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
                    Gallery::ResetCameraPreviewState();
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
            if (Settings::controller.helperEnabled && SkyUI::currentInput == SkyUI::INPUT_STANDARD)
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
        CFont::SetScale(ScaleX(Settings::tabLayout.scale.x * Settings::ui.tabScale), ScaleY(Settings::tabLayout.scale.y * Settings::ui.tabScale));
#elif SKYUI_IS_LCS
        CFont::SetDropShadowPosition(2);
        CFont::SetRightJustifyOff();
        CFont::SetCentreOff();
        CFont::SetFontStyle(2);
        CFont::SetScale(ScaleX(Settings::tabLayout.scale.x * Settings::ui.tabScale), ScaleY(Settings::tabLayout.scale.y * Settings::ui.tabScale));

        switch (_this->m_nPrefsLanguage) {
            case 1:
            case 2:
            case 3:
            case 4:
                CFont::SetScale(ScaleX(Settings::tabLayout.scale.x * Settings::ui.tabScale) * 0.8f, ScaleY(Settings::tabLayout.scale.y * Settings::ui.tabScale));
                break;
        }
#elif defined(GTAVC)
        CFont::SetDropShadowPosition(2);
        CFont::SetRightJustifyOff();
        CFont::SetCentreOff();
        CFont::SetFontStyle(2);
        CFont::SetScale(ScaleX(Settings::tabLayout.scale.x * Settings::ui.tabScale), ScaleY(Settings::tabLayout.scale.y * Settings::ui.tabScale));

        switch (_this->m_nPrefsLanguage) {
            case 1:
            case 2:
            case 3:
            case 4:
                CFont::SetScale(ScaleX(Settings::tabLayout.scale.x * Settings::ui.tabScale) * 0.8f, ScaleY(Settings::tabLayout.scale.y * Settings::ui.tabScale));
                break;
        }
#elif defined(GTASA)
        CFont::SetEdge(0);
        CFont::SetDropShadowPosition(0);
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetFontStyle(FONT_PRICEDOWN);

        // SKYUI_V268_UNIFIED_SCALE_PHASE1
        // Same aspect-preserving font proportions on ALL SA menu SkyUI::tabs.
        skyTabFontX = ScaleY(Settings::tabLayout.scale.x * Settings::ui.tabScale);
        skyTabFontY = ScaleY(Settings::tabLayout.scale.y * Settings::ui.tabScale);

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
        saFirstRowWidth = GetSARowWidth(_this, 0, saFirstRowCount);
        saSecondRowWidth = saSecondRowCount > 0
            ? GetSARowWidth(_this, saFirstRowCount, saSecondRowCount)
            : 0.0f;

        totalWidth = saFirstRowWidth;
        startX = (SCREEN_WIDTH - totalWidth) / 2.0f;
        currentX = startX;
        spacing = ScaleY(Settings::tabLayout.spacing); // SKYUI_V290
        y = ScaleY((SkyUI::skyOgTab && _this->m_bGameNotLoaded) ? Settings::tabLayout.initialRow1Y : Settings::tabLayout.row1Y); // SKYUI_V255_INITIAL_TAB_Y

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

        reservedSpacing = ScaleX(Settings::tabLayout.spacing * 3.0f);
        rowRoom = ScaleX(Settings::tabLayout.maxRowWidth);

        if (widestRow > rowRoom && widestRow > reservedSpacing) {
            CFont::SetScale(
                ScaleX(Settings::tabLayout.scale.x * Settings::ui.tabScale) *
                (rowRoom - reservedSpacing) /
                (widestRow - reservedSpacing),
                ScaleY(Settings::tabLayout.scale.y * Settings::ui.tabScale)
            );
        }

        totalWidth = GetTotalTabsWidth(_this, 0);
        startX = (SCREEN_WIDTH - totalWidth) / 2.0f;
        currentX = startX;
        spacing = ScaleX(Settings::tabLayout.spacing);
        y = ScaleY(Settings::tabLayout.row1Y);

#else
        totalWidth = GetTotalTabsWidth(_this, 0);
        startX = (SCREEN_WIDTH - totalWidth) / 2.0f;
        currentX = startX;
        spacing = ScaleX(Settings::tabLayout.spacing);
        y = ScaleY(Settings::tabLayout.row1Y);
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
                y = ScaleY(Settings::tabLayout.row2Y);
            }
#else
            if (count == 4) { // second row
                totalWidth = GetTotalTabsWidth(_this, i);
                startX = (SCREEN_WIDTH - totalWidth) / 2;
                currentX = startX;
                y = ScaleY(Settings::tabLayout.row2Y);
            }
#endif

            str = GXTConfig::Get(SkyUI::tabs.at(i).str);
#if defined(GTA3) && !SKYUI_IS_LCS
            CFont::SetScale(ScaleX(Settings::tabLayout.scale.x * Settings::ui.tabScale), ScaleY(Settings::tabLayout.scale.y * Settings::ui.tabScale));
            naturalWidth = CFont::GetStringWidth(str, false);
            availableWidth = ScaleX(Settings::tabLayout.maxRowWidth);
            if (naturalWidth > availableWidth)
                CFont::SetScale(ScaleX(Settings::tabLayout.scale.x * Settings::ui.tabScale) * availableWidth / naturalWidth, ScaleY(Settings::tabLayout.scale.y * Settings::ui.tabScale));
#endif
#ifdef GTASA
            strWidth = SkyTabWidthFor(static_cast<int32_t>(i), str);
#else
            strWidth = CFont::GetStringWidth(str, false);
#endif
            DrawOneTab(_this, i, currentX, y, str);
#if !defined(GTA3) || SKYUI_IS_LCS
            currentX += strWidth + spacing;
#endif
            count++;
        }
    }

#ifdef GTAVC
void Renderer::UpdateItemPoly(CMenuManager* _this, float x, float y, float halfw, float halfh) {
        const float me = 8.0f;

        if (!SkyUI::updateItemPoly)
            return;

        SkyUI::tempItemPoly.x1 = (x - halfw - ScaleX(plugin::RandomNumberInRange(-me / 2, me / 2)));
        SkyUI::tempItemPoly.x2 = (x + halfw + ScaleX(plugin::RandomNumberInRange(-me / 2, me / 2)));
        SkyUI::tempItemPoly.y1 = (y - halfh - ScaleY(plugin::RandomNumberInRange(-me / 2, me / 2)));
        SkyUI::tempItemPoly.y2 = (y - halfh - ScaleY(plugin::RandomNumberInRange(-me / 2, me / 2)));

        SkyUI::tempItemPoly.x3 = (x - halfw - ScaleX(plugin::RandomNumberInRange(-me / 2, me / 2)));
        SkyUI::tempItemPoly.x4 = (x + halfw + ScaleX(plugin::RandomNumberInRange(-me / 2, me / 2)));
        SkyUI::tempItemPoly.y3 = (y + halfh + ScaleY(plugin::RandomNumberInRange(-me / 2, me / 2)));
        SkyUI::tempItemPoly.y4 = (y + halfh + ScaleY(plugin::RandomNumberInRange(-me / 2, me / 2)));

        SkyUI::updateItemPoly = false;
    }
#endif

void Renderer::PrintPlain(float x, float y, const std::string& text) {
#ifdef GTASA
        CFont::PrintString(x, y, text.c_str());
#else
        std::wstring wide(text.begin(), text.end());
        CFont::PrintString(x, y, wide.c_str());
#endif
    }

void Renderer::PrintSettingsColumn(float x, float y, const std::string& text, float width) {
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

void Renderer::DrawRadioIcon(CMenuManager* _this, int8_t id, float x, float y, float scale) {
#ifdef GTA3
        uint8_t sprite = FE_RADIO1;

        if (id == 9)
            _this->m_aMenuSprites[MENUSPRITE_MP3LOGO].Draw(x, y, scale, scale, id == _this->m_nPrefsRadioStation ? CRGBA(255, 255, 255, SkyUI::GetAlpha()) : CRGBA(255, 255, 255, SkyUI::GetAlpha(55)));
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

            _this->m_aFrontEndSprites[sprite].Draw(x, y, scale, scale, id == _this->m_nPrefsRadioStation ? CRGBA(255, 255, 255, SkyUI::GetAlpha()) : CRGBA(100, 100, 100, SkyUI::GetAlpha(100)));
        }
#elif defined(GTAVC)
        _this->m_aMenuSprites[MENUSPRITE_WILDSTYLE + id].Draw(x, y, scale, scale, id == _this->m_nPrefsRadioStation ? CRGBA(255, 255, 255, SkyUI::GetAlpha()) : CRGBA(255, 255, 255, SkyUI::GetAlpha(55)));
#endif

        if (SkyUI::currentInput == SkyUI::INPUT_STANDARD && MenuNav::CheckHover(_this, x, x + scale, y, y + scale) == 2) {
            _this->m_nPrefsRadioStation = id;

#if defined(GTA3) || defined(GTAVC)
            DMAudio.PlayFrontEndTrack(_this->m_nPrefsRadioStation, 1);
#endif
        }
    }

void Renderer::DrawSlider(CMenuManager* _this, float x, float y, float progress, int type) {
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
            CSprite2d::DrawRect(CRect(_x + off, _y - _h + off, _x + _w + off, _y + off), CRGBA(0, 0, 0, SkyUI::GetAlpha()));

            CSprite2d::DrawRect(CRect(_x, _y - _h, _x + _w, _y),
#if SKYUI_IS_LCS
                CRGBA(HUD_COLOUR_LCS_GREY, SkyUI::GetAlpha())
#elif defined(GTASA)
                HudColour.GetRGB(HUD_COLOUR_BLUEDARK, SkyUI::GetAlpha())
#else
                CRGBA(20, 94, 136, SkyUI::GetAlpha())
#endif
            );

            selected = (aScreens[_this->m_nCurrentMenuPage].m_aEntries[_this->m_nCurrentMenuEntry].m_nAction == type) && SkyUI::currentInput == SkyUI::INPUT_STANDARD;
            if (current < progress)
                CSprite2d::DrawRect(CRect(_x, _y - _h, _x + _w, _y),
#if SKYUI_IS_LCS
                    selected ? CRGBA(HUD_COLOUR_WHITE, SkyUI::GetAlpha()) : CRGBA(HUD_COLOUR_LCS_MENU, SkyUI::GetAlpha())
#elif defined(GTASA)
                    HudColour.GetRGB(HUD_COLOUR_BLUELIGHT, SkyUI::GetAlpha())
#else
                    CRGBA(86, 196, 255, SkyUI::GetAlpha())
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
