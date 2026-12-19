#include "plugin.h"
#include "Settings.h"
#include "ConfigHelper.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

#pragma init_seg(lib)

std::string Settings::iniPath;
SettingsMain Settings::main;
SettingsUI Settings::ui;
SettingsMap Settings::map;
SettingsController Settings::controller;
SettingsGallery Settings::gallery;

SettingsHeaderLayout Settings::headerLayout;
SettingsHeaderLayout Settings::modloaderHeaderLayout;
SettingsTabLayout Settings::tabLayout;
SettingsHelperPromptLayout Settings::helperLayout;
SettingsHelperPromptLayout Settings::modloaderHelperLayout;
SettingsHelperPromptLayout Settings::bigMapHelperLayout;
SettingsControllerScreenLayout Settings::controllerScreenLayout;
SettingsStatsLayout Settings::statsLayout;
SettingsRadioLayout Settings::radioLayout;
SettingsSkinsLayout Settings::skinsLayout;
SettingsLoadingScreenLayout Settings::loadingScreenLayout;
#ifdef GTAVC
SettingsTrapezoidLayout Settings::trapezoidLayout;
#endif
SettingsMenuHooksLayout Settings::menuHooksLayout;

float Settings::helperLeftX = 39.5f;
float Settings::helperRightMargin = 38.0f;
float Settings::helperStartY = 405.0f;
float Settings::helperRowSpacing = 17.0f;
float Settings::bigMapLeftX = 39.5f;
float Settings::bigMapMiddleX = 360.5f;
float Settings::bigMapRightMargin = 38.0f;
float Settings::bigMapStartY = 422.0f;
float Settings::bigMapRowSpacing = 17.0f;
CVector2D Settings::bigMapLeftOffset(0.0f, 0.0f);
CVector2D Settings::bigMapMiddleOffset(20.0f, 0.0f);
CVector2D Settings::bigMapRightOffset(0.0f, 0.0f);

static CVector2D ClampVec(CVector2D v, float minX, float maxX, float minY, float maxY) {
    v.x = std::clamp(v.x, minX, maxX);
    v.y = std::clamp(v.y, minY, maxY);
    return v;
}

static void LoadHeaderLayoutSection(ConfigHelper& cfg, const char* section, SettingsHeaderLayout& layout) {
    layout.position = ClampVec(cfg.ReadVec(section, "Position", layout.position), -640.0f, 1280.0f, -480.0f, 960.0f);
    layout.scale = ClampVec(cfg.ReadVec(section, "Scale", layout.scale), 0.20f, 5.0f, 0.20f, 5.0f);
    layout.outlineEnabled = cfg.ReadBool(section, "OutlineEnabled", layout.outlineEnabled);
    layout.outlineThickness = cfg.ReadClampedFloat(section, "OutlineThickness", layout.outlineThickness, 0.0f, 5.0f);
    layout.letterSpacing = cfg.ReadClampedFloat(section, "LetterSpacing", layout.letterSpacing, -10.0f, 20.0f);
    layout.wordSpacing = cfg.ReadClampedFloat(section, "WordSpacing", layout.wordSpacing, 0.0f, 5.0f);
}

static void LoadTabLayoutSection(ConfigHelper& cfg, SettingsTabLayout& layout) {
    layout.spacing = cfg.ReadClampedFloat("TAB_LAYOUT", "Spacing", layout.spacing, 0.0f, 100.0f);
    layout.row1Y = cfg.ReadClampedFloat("TAB_LAYOUT", "Row1Y", layout.row1Y, 0.0f, 480.0f);
#ifdef GTASA
    layout.initialRow1Y = cfg.ReadClampedFloat("TAB_LAYOUT", "InitialRow1Y", layout.initialRow1Y, 0.0f, 480.0f);
    layout.row2Y = cfg.ReadClampedFloat("TAB_LAYOUT", "Row2Y", layout.row2Y, 0.0f, 480.0f);
    layout.maxRowWidth = cfg.ReadClampedFloat("TAB_LAYOUT", "MaxRowWidth", layout.maxRowWidth, 20.0f, 1280.0f);
#endif
    layout.tracking = cfg.ReadClampedFloat("TAB_LAYOUT", "Tracking", layout.tracking, -20.0f, 20.0f);
    layout.scale = ClampVec(cfg.ReadVec("TAB_LAYOUT", "Scale", layout.scale), 0.10f, 4.0f, 0.10f, 4.0f);
    layout.normalColor = cfg.ReadRGBA("TAB_LAYOUT", "NormalColor", layout.normalColor);
    layout.selectedColor = cfg.ReadRGBA("TAB_LAYOUT", "SelectedColor", layout.selectedColor);
    layout.hoverColor = cfg.ReadRGBA("TAB_LAYOUT", "HoverColor", layout.hoverColor);
}

static void LoadPromptLayoutSection(ConfigHelper& cfg, const char* section, SettingsHelperPromptLayout& layout) {
    layout.offset = ClampVec(cfg.ReadVec(section, "Offset", layout.offset), -320.0f, 320.0f, -240.0f, 240.0f);
    layout.spriteScale = ClampVec(cfg.ReadVec(section, "SpriteScale", layout.spriteScale), 0.20f, 4.0f, 0.20f, 4.0f);
    layout.spriteOffset = ClampVec(cfg.ReadVec(section, "SpriteOffset", layout.spriteOffset), -80.0f, 80.0f, -80.0f, 80.0f);
    layout.spriteGap = cfg.ReadClampedFloat(section, "SpriteGap", layout.spriteGap, 0.0f, 80.0f);
    layout.spriteTextGap = cfg.ReadClampedFloat(section, "SpriteTextGap", layout.spriteTextGap, 0.0f, 80.0f);
    layout.textScale = ClampVec(cfg.ReadVec(section, "TextScale", layout.textScale), 0.10f, 2.0f, 0.10f, 3.0f);
    layout.columnWidth = cfg.ReadClampedFloat(section, "ColumnWidth", layout.columnWidth, 40.0f, 400.0f);
}

static void WriteHeaderLayoutSection(ConfigHelper& cfg, const char* section, const SettingsHeaderLayout& layout) {
    cfg.WriteVec(section, "Position", layout.position);
    cfg.WriteVec(section, "Scale", layout.scale);
    cfg.WriteInt(section, "OutlineEnabled", layout.outlineEnabled ? 1 : 0);
    cfg.WriteFloat(section, "OutlineThickness", layout.outlineThickness);
    cfg.WriteFloat(section, "LetterSpacing", layout.letterSpacing);
    cfg.WriteFloat(section, "WordSpacing", layout.wordSpacing);
}

static void WriteTabLayoutSection(ConfigHelper& cfg, const SettingsTabLayout& layout) {
    cfg.WriteFloat("TAB_LAYOUT", "Spacing", layout.spacing);
    cfg.WriteFloat("TAB_LAYOUT", "Row1Y", layout.row1Y);
#ifdef GTASA
    cfg.WriteFloat("TAB_LAYOUT", "InitialRow1Y", layout.initialRow1Y);
    cfg.WriteFloat("TAB_LAYOUT", "Row2Y", layout.row2Y);
    cfg.WriteFloat("TAB_LAYOUT", "MaxRowWidth", layout.maxRowWidth);
#endif
    cfg.WriteFloat("TAB_LAYOUT", "Tracking", layout.tracking);
    cfg.WriteVec("TAB_LAYOUT", "Scale", layout.scale);
    cfg.WriteRGBA("TAB_LAYOUT", "NormalColor", layout.normalColor);
    cfg.WriteRGBA("TAB_LAYOUT", "SelectedColor", layout.selectedColor);
    cfg.WriteRGBA("TAB_LAYOUT", "HoverColor", layout.hoverColor);
}

static void WritePromptLayoutSection(ConfigHelper& cfg, const char* section, const SettingsHelperPromptLayout& layout) {
    cfg.WriteVec(section, "Offset", layout.offset);
    cfg.WriteVec(section, "SpriteScale", layout.spriteScale);
    cfg.WriteVec(section, "SpriteOffset", layout.spriteOffset);
    cfg.WriteFloat(section, "SpriteGap", layout.spriteGap);
    cfg.WriteFloat(section, "SpriteTextGap", layout.spriteTextGap);
    cfg.WriteVec(section, "TextScale", layout.textScale);
    cfg.WriteFloat(section, "ColumnWidth", layout.columnWidth);
}

static void InitPlatformLayoutDefaults(
    SettingsHeaderLayout& headerLayout,
    SettingsHeaderLayout& modloaderHeaderLayout,
    SettingsTabLayout& tabLayout,
    SettingsHelperPromptLayout& helperLayout,
    SettingsControllerScreenLayout& controllerScreenLayout,
    SettingsStatsLayout& statsLayout,
    SettingsRadioLayout& radioLayout,
    SettingsSkinsLayout& skinsLayout,
    SettingsLoadingScreenLayout& loadingScreenLayout,
    float& helperLeftX,
    float& helperRightMargin,
    float& helperStartY,
    float& helperRowSpacing
) {
#if defined(GTA3)
#if SKYUI_IS_LCS
    headerLayout = { CVector2D(26.0f, 18.0f), CVector2D(1.0f, 1.8f), false, 0.0f, 0.0f, 1.0f };
    tabLayout = { false, false, CVector2D(1.10f, 1.10f), 20.0f, 410.0f, 410.0f, 432.0f, 560.0f, 0.0f, CVector2D(0.5f, 1.0f), CRGBA(210, 150, 25, 255), CRGBA(219, 36, 38, 255), CRGBA(205, 205, 205, 255) };
    helperLeftX = 26.0f;
    helperRightMargin = 40.0f;
    helperStartY = 406.0f;
    helperRowSpacing = 24.0f;
    helperLayout = { CVector2D(0.0f, 0.0f), CVector2D(1.0f, 1.0f), CVector2D(0.0f, 1.0f), 2.0f, 3.0f, CVector2D(0.40f, 0.90f), 110.0f, false };
    controllerScreenLayout = {
        CVector2D(288.0f, 188.0f), CVector2D(118.0f, 94.0f), CVector2D(40.0f, 364.0f), CVector2D(0.30f, 0.62f),
        CVector2D(-122.0f, 122.0f), CVector2D(68.0f, -108.0f), CVector2D(0.0f, -100.0f), CVector2D(-14.0f, 58.0f),
        CVector2D(14.0f, 44.0f), CVector2D(26.0f, -74.0f), CVector2D(40.0f, -74.0f), CVector2D(-32.0f, 80.0f)
    };
#else
    headerLayout = { CVector2D(44.0f, 406.0f), CVector2D(0.8f, 1.2f), false, 0.0f, 0.0f, 1.0f };
    tabLayout = { false, false, CVector2D(1.10f, 1.10f), 20.0f, 410.0f, 410.0f, 432.0f, 58.0f, 0.0f, CVector2D(0.28f, 0.54f), CRGBA(0, 0, 0, 255), CRGBA(0, 0, 0, 255), CRGBA(205, 205, 205, 255) };
    helperLeftX = 50.0f;
    helperRightMargin = 50.0f;
    helperStartY = 386.0f;
    helperRowSpacing = 16.0f;
    helperLayout = { CVector2D(0.0f, 0.0f), CVector2D(1.0f, 1.0f), CVector2D(0.0f, 1.0f), 2.0f, 3.0f, CVector2D(0.38f, 0.64f), 110.0f, false };
    controllerScreenLayout = {
        CVector2D(288.0f, 188.0f), CVector2D(118.0f, 94.0f), CVector2D(40.0f, 364.0f), CVector2D(0.30f, 0.62f),
        CVector2D(-122.0f, 122.0f), CVector2D(68.0f, -108.0f), CVector2D(0.0f, -100.0f), CVector2D(-14.0f, 58.0f),
        CVector2D(14.0f, 44.0f), CVector2D(26.0f, -74.0f), CVector2D(40.0f, -74.0f), CVector2D(-32.0f, 80.0f)
    };
#endif
#elif defined(GTAVC)
    headerLayout = { CVector2D(40.0f, 30.0f), CVector2D(1.30f, 2.25f), false, 0.0f, 0.0f, 1.0f };
    tabLayout = { false, false, CVector2D(1.10f, 1.10f), 20.0f, 410.0f, 410.0f, 432.0f, 560.0f, 0.0f, CVector2D(0.64f, 1.0f), CRGBA(225, 225, 225, 255), CRGBA(225, 225, 225, 255), CRGBA(25, 130, 70, 255) };
    helperLeftX = 544.0f;
    helperRightMargin = 96.0f;
    helperStartY = 332.0f;
    helperRowSpacing = 16.0f;
    helperLayout = { CVector2D(0.0f, 0.0f), CVector2D(1.0f, 1.0f), CVector2D(0.0f, 1.0f), 2.0f, 8.0f, CVector2D(0.40f, 0.78f), 110.0f, false };
    controllerScreenLayout = {
        CVector2D(288.0f, 278.0f), CVector2D(118.0f, 94.0f), CVector2D(40.0f, 364.0f), CVector2D(0.30f, 0.62f),
        CVector2D(-122.0f, 122.0f), CVector2D(68.0f, -108.0f), CVector2D(0.0f, -100.0f), CVector2D(-14.0f, 58.0f),
        CVector2D(14.0f, 44.0f), CVector2D(26.0f, -74.0f), CVector2D(40.0f, -74.0f), CVector2D(-32.0f, 80.0f)
    };
#else
    headerLayout = { CVector2D(40.0f, 30.0f), CVector2D(1.30f, 2.25f), true, 2.5f, 1.3f, 1.0f };
    tabLayout = { false, false, CVector2D(1.10f, 1.10f), 20.0f, 410.0f, 421.0f, 432.0f, 560.0f, 0.0f, CVector2D(0.5f, 1.0f), CRGBA(215, 146, 24, 255), CRGBA(255, 255, 255, 255), CRGBA(226, 192, 99, 255) };
    helperLeftX = 39.5f;
    helperRightMargin = 38.0f;
    helperStartY = 405.0f;
    helperRowSpacing = 17.0f;
    helperLayout = { CVector2D(0.0f, -2.0f), CVector2D(1.0f, 1.0f), CVector2D(2.0f, 0.4f), 1.3f, 4.7f, CVector2D(0.33f, 0.95f), 110.0f, false };
    controllerScreenLayout = { CVector2D(320.0f, 272.0f), CVector2D(104.0f, 100.0f), CVector2D(40.0f, 364.0f), CVector2D(0.30f, 0.62f), CVector2D(-112.0f, 112.0f) };
#endif
    statsLayout = { 20.0f, 64.0f, 40.0f, 0.9f };
    radioLayout = { CVector2D(144.0f, 218.0f), 70.0f, 2.0f };
    skinsLayout = { CVector2D(96.0f, 96.0f), 256.0f, 12.0f, CVector2D(0.4f, 0.8f), CVector2D(0.3f, 0.6f), 38.0f, 160.0f, 90.25f };
    loadingScreenLayout = { CVector2D(20.0f, 248.0f), CVector2D(226.0f, 226.0f), CVector2D(44.0f, 56.0f), CVector2D(172.0f, 10.0f), CRGBA(219, 36, 38, 255), CRGBA(96, 96, 96, 255) };
    modloaderHeaderLayout = headerLayout;
}

void Settings::InitDefaults() {
    // [MAIN]
    main.enabled = true;

    // [UI]
    ui.promptMode = 0;
    ui.tabScale = 1.0f;
    ui.helpScale = 1.0f;
    ui.displayAspect = true;
    ui.aspectOverride = 0.0f;
    ui.showGInputHint = true;
    ui.reduceMotion = false;
    ui.animationSpeed = 1.0f;
    ui.ps2TripSkip = true;

    // [MAP]
    map.borderEnabled = false;
    map.legendFix = true;
    map.removeBorder = true;
    map.borderColor = CRGBA(0, 0, 0, 255);
    map.dragEnabled = true;
    map.dragScale = 1.0f;
    map.zoomEnabled = true;
    map.zoomMax = 1100.0f;
    map.zoomMin = 140.0f;
    map.zoomOwnInput = true;
    map.zoomStep = 20.0f;
    map.zoomToCursor = true;
    map.zoomDebug = false;
    map.zoomWatch = false;
    map.zoomWatchReads = false;
    map.zoomDumpCode = false;
    map.zoomUnhookWsf = 0;
    map.lockPosition = true;
    map.zoomSmooth = true;
    map.zoomSmoothSpeed = 14.0f;
    map.zoomPadSpeed = 6.0f;
    map.padScrollSpeed = 2.0f;
    map.padScrollRefZoom = 700.0f;
    map.padScrollGlide = 10.0f;
    map.edgeStop = true;
    map.edgeMargin = 0.0f;
    map.gridSnap = true;
    map.gridThickness = 0.0f;
    map.gridFollowCursor = true;

    // [CONTROLLER]
    controller.configSetup = 0;
    controller.displayOnFootInCar = false;
    controller.vibration = false;
    controller.playStationButtons = false;
    controller.leftStickNavigationInMenu = false;
    controller.deadZoneThreshold = 64;
    controller.helperEnabled = true;
    controller.helperLeftOffset = CVector2D(0.0f, 0.0f);
    controller.helperRightOffset = CVector2D(0.0f, 0.0f);
    controller.helperRowSpacing = 17.0f;

    // [GALLERY]
    gallery.tileGallery = true;
    gallery.statusOffset = CVector2D(0.0f, 0.0f);
    gallery.helperEnabled = true;
    gallery.helperOffset = CVector2D(0.0f, 0.0f);
    gallery.savePhotoQuestionOffset = CVector2D(0.0f, 0.0f);
    gallery.savePhotoYesOffset = CVector2D(0.0f, 0.0f);
    gallery.savePhotoNoOffset = CVector2D(0.0f, 0.0f);
    gallery.savePhotoHelperSpreadX = 0.0f;
    gallery.fullView2LeftOffset = CVector2D(0.0f, 0.0f);
    gallery.fullView2CenterOffset = CVector2D(0.0f, 0.0f);
    gallery.fullView2RightOffset = CVector2D(0.0f, 0.0f);
    gallery.fullView2RowSpacing = 0.0f;
    gallery.deleteCursorOffset = CVector2D(0.0f, 0.0f);
    gallery.deleteCursorSize = CVector2D(22.0f, 36.0f);
    gallery.topStatusOffset = CVector2D(-200.0f, 0.0f);
    gallery.topSaveOffset = CVector2D(0.0f, 0.0f);
    gallery.topTextScale = CVector2D(0.30f, 0.70f);
    gallery.topTextColor = CRGBA(225, 225, 225, 255);
    gallery.showSaveHelper = false;
    gallery.showStatus = false;
    gallery.gridTileSize = CVector2D(168.0f, 108.0f);
    gallery.gridStep = CVector2D(178.0f, 122.0f);
    gallery.gridStartY = 190.0f;
    gallery.fullView1CenterOffset = CVector2D(0.0f, 252.0f);
    gallery.fullView1MaxWidth = 528.0f;
    gallery.fullView1TopLimit = 120.0f;
    gallery.fullView1BottomLimit = 384.0f;
    gallery.fullView1CounterOffset = CVector2D(33.0f, 37.0f);
    gallery.saveSuccessTitlePos = CVector2D(38.0f, 42.0f);
    gallery.saveSuccessMsgPos = CVector2D(38.0f, 106.0f);
    gallery.saveSuccessOkY = 284.0f;
    gallery.saveSuccessArrowOffset = CVector2D(-53.0f, 2.0f);
    gallery.saveSuccessHelperPos = CVector2D(14.0f, 38.0f);

    // Layout defaults
    InitPlatformLayoutDefaults(
        headerLayout,
        modloaderHeaderLayout,
        tabLayout,
        helperLayout,
        controllerScreenLayout,
        statsLayout,
        radioLayout,
        skinsLayout,
        loadingScreenLayout,
        helperLeftX,
        helperRightMargin,
        helperStartY,
        helperRowSpacing);
    modloaderHelperLayout = { CVector2D(0.0f, -19.0f), CVector2D(1.0f, 1.0f), CVector2D(0.0f, 0.0f), 2.0f, 8.0f, CVector2D(0.35f, 0.95f), 110.0f, false };

    bigMapLeftX = 39.5f;
    bigMapMiddleX = 360.5f;
    bigMapRightMargin = 38.0f;
    bigMapStartY = 422.0f;
    bigMapRowSpacing = 17.0f;
    bigMapLeftOffset = CVector2D(0.0f, 0.0f);
    bigMapMiddleOffset = CVector2D(20.0f, 0.0f);
    bigMapRightOffset = CVector2D(0.0f, 0.0f);
    bigMapHelperLayout = helperLayout;

#ifdef GTAVC
    trapezoidLayout = {
        CVector2D(434.0f, 332.0f), CVector2D(614.0f, 322.0f),
        CVector2D(440.0f, 394.0f), CVector2D(628.0f, 404.0f),
        4.0f, CRGBA(25, 130, 70, 255)
    };
#endif

#if defined(GTA3)
    menuHooksLayout = { 64.0f, CVector2D(64.0f, 64.0f), CVector2D(52.0f, 38.0f), 52.0f, 16.0f, 30.0f, CVector2D(14.0f, 34.0f), 38.0f };
#elif defined(GTAVC)
    menuHooksLayout = {
        CVector2D(30.0f, 32.0f), CVector2D(36.0f, 36.0f), CVector2D(1.0f, 2.2f),
        CVector2D(92.0f, 92.0f), 64.0f, 84.0f, 110.0f, CVector2D(0.43f, 0.75f), 92.0f, 82.0f
    };
#else
    menuHooksLayout = {
        3.0f, CVector2D(0.40f, 0.60f), 100.0f, CVector2D(225.0f, 290.0f),
        398.0f, CVector2D(4.0f, 5.0f), CVector2D(403.0f, 463.0f)
    };
#endif
}

const SettingsHelperPromptLayout& Settings::PromptLayout(bool modConfig) {
    return modConfig ? modloaderHelperLayout : helperLayout;
}

bool Settings::ControllerPrompts(bool active) {
    return ui.promptMode == 2 || (ui.promptMode == 0 && active);
}

float Settings::Aspect(float width, float height, float game) {
    const float display = width > 0 && height > 0 ? width / height : 4.0f / 3.0f;

    if (ui.aspectOverride > 0) return ui.aspectOverride;
    return (std::max)(4.0f / 3.0f, ui.displayAspect || !std::isfinite(game) || game <= 0 ? display : game);
}

float Settings::Blend(unsigned elapsed, float rate) {
    if (ui.reduceMotion) return 1.0f;
    return std::clamp(elapsed * rate * ui.animationSpeed, 0.0f, 1.0f);
}

void Settings::Write() {
    ConfigHelper cfg(iniPath);

    if (iniPath.empty()) return;

    // [MAIN]
    cfg.WriteInt("MAIN", "Enable", main.enabled ? 1 : 0, "Enable or disable SkyUI");

    // [UI]
    cfg.WriteInt("UI", "PromptMode", ui.promptMode, "0 = Automatic, 1 = Keyboard/Mouse, 2 = Controller");
    cfg.WriteFloat("UI", "ForceFixedAspectRatio", ui.displayAspect ? 1.0f : 0.0f);
    cfg.WriteFloat("UI", "MenuAspectRatio", ui.aspectOverride, "0 = Automatic, or custom aspect ratio (e.g. 1.777778)");
    cfg.WriteInt("UI", "ShowGInputHint", ui.showGInputHint ? 1 : 0);
#ifndef GTASA
    cfg.WriteInt("UI", "ReduceMotion", ui.reduceMotion ? 1 : 0);
    cfg.WriteFloat("UI", "AnimationSpeed", ui.animationSpeed);
#endif
    cfg.WriteFloat("UI", "TabTextScale", ui.tabScale);
    cfg.WriteFloat("UI", "HelpTextScale", ui.helpScale);
#ifdef GTASA
    cfg.WriteInt("UI", "PS2TripSkip", ui.ps2TripSkip ? 1 : 0);

    // [MAP]
    cfg.WriteInt("MAP", "BorderEnabled", map.borderEnabled ? 1 : 0);
    cfg.WriteInt("MAP", "LegendFix", map.legendFix ? 1 : 0);
    cfg.WriteInt("MAP", "RemoveBorder", map.removeBorder ? 1 : 0);
    cfg.WriteRGBA("MAP", "BorderColor", map.borderColor, "Map border color (R G B A)");
    cfg.WriteInt("MAP", "DragEnabled", map.dragEnabled ? 1 : 0);
    cfg.WriteFloat("MAP", "DragScale", map.dragScale);

    // [MAP_ZOOM]
    cfg.WriteInt("MAP_ZOOM", "Enabled", map.zoomEnabled ? 1 : 0);
    cfg.WriteFloat("MAP_ZOOM", "ZoomInMax", map.zoomMax);
    cfg.WriteFloat("MAP_ZOOM", "ZoomOutMin", map.zoomMin);
    cfg.WriteInt("MAP_ZOOM", "OwnInput", map.zoomOwnInput ? 1 : 0);
    cfg.WriteFloat("MAP_ZOOM", "ZoomStep", map.zoomStep);
    cfg.WriteInt("MAP_ZOOM", "ZoomToCursor", map.zoomToCursor ? 1 : 0);
    cfg.WriteInt("MAP_ZOOM", "LockPosition", map.lockPosition ? 1 : 0);
    cfg.WriteInt("MAP_ZOOM", "ZoomSmooth", map.zoomSmooth ? 1 : 0);
    cfg.WriteFloat("MAP_ZOOM", "ZoomSmoothSpeed", map.zoomSmoothSpeed);
    cfg.WriteFloat("MAP_ZOOM", "ZoomPadSpeed", map.zoomPadSpeed);
    cfg.WriteFloat("MAP_ZOOM", "PadScrollSpeed", map.padScrollSpeed);
    cfg.WriteFloat("MAP_ZOOM", "PadScrollRefZoom", map.padScrollRefZoom);
    cfg.WriteFloat("MAP_ZOOM", "PadScrollGlide", map.padScrollGlide);
    cfg.WriteInt("MAP_ZOOM", "EdgeStop", map.edgeStop ? 1 : 0);
    cfg.WriteFloat("MAP_ZOOM", "EdgeMargin", map.edgeMargin);
    cfg.WriteInt("MAP_ZOOM", "GridSnap", map.gridSnap ? 1 : 0);
    cfg.WriteFloat("MAP_ZOOM", "GridThickness", map.gridThickness);
    cfg.WriteInt("MAP_ZOOM", "GridFollowCursor", map.gridFollowCursor ? 1 : 0);
#endif

    // [CONTROLLER]
    cfg.WriteInt("CONTROLLER", "ConfigSetup", controller.configSetup);
    cfg.WriteInt("CONTROLLER", "Vibration", controller.vibration ? 1 : 0);
#ifdef GTASA
    cfg.WriteInt("CONTROLLER", "ControllerType", controller.playStationButtons ? 1 : 0);
#endif
    cfg.WriteInt("CONTROLLER", "LeftStickNavigationInMenu", controller.leftStickNavigationInMenu ? 1 : 0);
    cfg.WriteInt("CONTROLLER", "DeadZoneThreshold", controller.deadZoneThreshold);

#ifdef GTASA
    // [CONTROLLER_HELPER_LAYOUT]
    cfg.WriteInt("CONTROLLER_HELPER_LAYOUT", "Enabled", controller.helperEnabled ? 1 : 0);
    cfg.WriteVec("CONTROLLER_HELPER_LAYOUT", "LeftOffset", controller.helperLeftOffset);
    cfg.WriteVec("CONTROLLER_HELPER_LAYOUT", "RightOffset", controller.helperRightOffset);
    cfg.WriteFloat("CONTROLLER_HELPER_LAYOUT", "RowSpacing", controller.helperRowSpacing);

    // [GALLERY]
    cfg.WriteInt("GALLERY", "TileGallery", gallery.tileGallery ? 1 : 0);
    cfg.WriteVec("GALLERY", "StatusOffset", gallery.statusOffset);
    cfg.WriteInt("GALLERY", "HelperEnabled", gallery.helperEnabled ? 1 : 0);
    cfg.WriteVec("GALLERY", "HelperOffset", gallery.helperOffset);
    cfg.WriteVec("GALLERY", "DeleteCursorOffset", gallery.deleteCursorOffset);
    cfg.WriteVec("GALLERY", "DeleteCursorSize", gallery.deleteCursorSize);

    // [GALLERY_SAVE_CONFIRM]
    cfg.WriteVec("GALLERY_SAVE_CONFIRM", "QuestionOffset", gallery.savePhotoQuestionOffset);
    cfg.WriteVec("GALLERY_SAVE_CONFIRM", "YesOffset", gallery.savePhotoYesOffset);
    cfg.WriteVec("GALLERY_SAVE_CONFIRM", "NoOffset", gallery.savePhotoNoOffset);
    cfg.WriteFloat("GALLERY_SAVE_CONFIRM", "HelperSpreadX", gallery.savePhotoHelperSpreadX);

    // [GALLERY_FULLVIEW2]
    cfg.WriteVec("GALLERY_FULLVIEW2", "LeftOffset", gallery.fullView2LeftOffset);
    cfg.WriteVec("GALLERY_FULLVIEW2", "CenterOffset", gallery.fullView2CenterOffset);
    cfg.WriteVec("GALLERY_FULLVIEW2", "RightOffset", gallery.fullView2RightOffset);
    cfg.WriteFloat("GALLERY_FULLVIEW2", "RowSpacing", gallery.fullView2RowSpacing);

    // [GALLERY_TOP_ROW]
    cfg.WriteVec("GALLERY_TOP_ROW", "StatusOffset", gallery.topStatusOffset);
    cfg.WriteVec("GALLERY_TOP_ROW", "SaveOffset", gallery.topSaveOffset);
    cfg.WriteVec("GALLERY_TOP_ROW", "TextScale", gallery.topTextScale);
    cfg.WriteRGBA("GALLERY_TOP_ROW", "TextColor", gallery.topTextColor);
    cfg.WriteInt("GALLERY_TOP_ROW", "ShowSaveHelper", gallery.showSaveHelper ? 1 : 0);
    cfg.WriteInt("GALLERY_TOP_ROW", "ShowStatus", gallery.showStatus ? 1 : 0);

    // [GALLERY_GRID]
    cfg.WriteVec("GALLERY_GRID", "TileSize", gallery.gridTileSize);
    cfg.WriteVec("GALLERY_GRID", "Step", gallery.gridStep);
    cfg.WriteFloat("GALLERY_GRID", "StartY", gallery.gridStartY);

    // [GALLERY_FULLVIEW1]
    cfg.WriteVec("GALLERY_FULLVIEW1", "CenterOffset", gallery.fullView1CenterOffset);
    cfg.WriteFloat("GALLERY_FULLVIEW1", "MaxWidth", gallery.fullView1MaxWidth);
    cfg.WriteFloat("GALLERY_FULLVIEW1", "TopLimit", gallery.fullView1TopLimit);
    cfg.WriteFloat("GALLERY_FULLVIEW1", "BottomLimit", gallery.fullView1BottomLimit);
    cfg.WriteVec("GALLERY_FULLVIEW1", "CounterOffset", gallery.fullView1CounterOffset);

    // [GALLERY_SAVE_SUCCESS]
    cfg.WriteVec("GALLERY_SAVE_SUCCESS", "TitlePos", gallery.saveSuccessTitlePos);
    cfg.WriteVec("GALLERY_SAVE_SUCCESS", "MessagePos", gallery.saveSuccessMsgPos);
    cfg.WriteFloat("GALLERY_SAVE_SUCCESS", "OkY", gallery.saveSuccessOkY);
    cfg.WriteVec("GALLERY_SAVE_SUCCESS", "ArrowOffset", gallery.saveSuccessArrowOffset);
    cfg.WriteVec("GALLERY_SAVE_SUCCESS", "HelperPos", gallery.saveSuccessHelperPos);
#endif

    // [HEADER_LAYOUT], [MODLOADER_HEADER_LAYOUT], [TAB_LAYOUT]
    WriteHeaderLayoutSection(cfg, "HEADER_LAYOUT", headerLayout);
#ifdef GTASA
    WriteHeaderLayoutSection(cfg, "MODLOADER_HEADER_LAYOUT", modloaderHeaderLayout);
#endif
    WriteTabLayoutSection(cfg, tabLayout);
#ifdef GTASA
    cfg.WriteInt("TAB_LAYOUT", "OriginalTab", tabLayout.originalTab ? 1 : 0);
    cfg.WriteInt("TAB_LAYOUT", "HoverScaleEnabled", tabLayout.hoverScaleEnabled ? 1 : 0);
    cfg.WriteVec("TAB_LAYOUT", "HoverScale", tabLayout.hoverScale, "Tab hover scale (X Y)");
#endif

    // [HELPER_LAYOUT], [MODLOADER_HELPER_LAYOUT]
    WritePromptLayoutSection(cfg, "HELPER_LAYOUT", helperLayout);
    cfg.WriteFloat("HELPER_LAYOUT", "LeftX", helperLeftX);
    cfg.WriteFloat("HELPER_LAYOUT", "RightMargin", helperRightMargin);
    cfg.WriteFloat("HELPER_LAYOUT", "StartY", helperStartY);
    cfg.WriteFloat("HELPER_LAYOUT", "RowSpacing", helperRowSpacing);
#ifdef GTASA
    WritePromptLayoutSection(cfg, "MODLOADER_HELPER_LAYOUT", modloaderHelperLayout);
    cfg.WriteInt("MODLOADER_HELPER_LAYOUT", "PromptRight", modloaderHelperLayout.promptRight ? 1 : 0);
#endif

    // [CONTROLLER_SCREEN], [STATS_LAYOUT], [RADIO_LAYOUT]
    cfg.WriteVec("CONTROLLER_SCREEN", "DiagramPos", controllerScreenLayout.diagramPos);
    cfg.WriteVec("CONTROLLER_SCREEN", "DiagramHalfSize", controllerScreenLayout.diagramHalfSize);
    cfg.WriteVec("CONTROLLER_SCREEN", "HintPos", controllerScreenLayout.hintPos);
    cfg.WriteVec("CONTROLLER_SCREEN", "HintScale", controllerScreenLayout.hintScale);
    cfg.WriteVec("CONTROLLER_SCREEN", "LabelColumnX", controllerScreenLayout.labelColumnX);
#ifndef GTASA
    cfg.WriteVec("CONTROLLER_SCREEN", "ShoulderLabelOffset", controllerScreenLayout.shoulderLabelOffset);
    cfg.WriteVec("CONTROLLER_SCREEN", "CenterLabelOffset", controllerScreenLayout.centerLabelOffset);
    cfg.WriteVec("CONTROLLER_SCREEN", "CamLabelOffset", controllerScreenLayout.camLabelOffset);
    cfg.WriteVec("CONTROLLER_SCREEN", "PauseLabelOffset", controllerScreenLayout.pauseLabelOffset);
    cfg.WriteVec("CONTROLLER_SCREEN", "JumpLabelOffset", controllerScreenLayout.jumpLabelOffset);
    cfg.WriteVec("CONTROLLER_SCREEN", "BrakeLabelOffset", controllerScreenLayout.brakeLabelOffset);
    cfg.WriteVec("CONTROLLER_SCREEN", "HornLabelOffset", controllerScreenLayout.hornLabelOffset);
#endif

#ifdef GTA3
    cfg.WriteFloat("STATS_LAYOUT", "RowSpacing", statsLayout.rowSpacing);
    cfg.WriteFloat("STATS_LAYOUT", "CrimRaY", statsLayout.crimRaY);
    cfg.WriteFloat("STATS_LAYOUT", "MarginX", statsLayout.marginX);
    cfg.WriteFloat("STATS_LAYOUT", "Scale", statsLayout.scale);

    cfg.WriteVec("RADIO_LAYOUT", "StartPos", radioLayout.startPos);
    cfg.WriteFloat("RADIO_LAYOUT", "IconSize", radioLayout.iconSize);
    cfg.WriteFloat("RADIO_LAYOUT", "IconGap", radioLayout.iconGap);
#endif

#if SKYUI_IS_LCS
    // [SKINS_LAYOUT], [LOADING_SCREEN]
    cfg.WriteVec("SKINS_LAYOUT", "ListPos", skinsLayout.listPos);
    cfg.WriteFloat("SKINS_LAYOUT", "ListWidth", skinsLayout.listWidth);
    cfg.WriteFloat("SKINS_LAYOUT", "RowHeight", skinsLayout.rowHeight);
    cfg.WriteVec("SKINS_LAYOUT", "HeaderScale", skinsLayout.headerScale);
    cfg.WriteVec("SKINS_LAYOUT", "ItemScale", skinsLayout.itemScale);
    cfg.WriteFloat("SKINS_LAYOUT", "PreviewOffsetX", skinsLayout.previewOffsetX);
    cfg.WriteFloat("SKINS_LAYOUT", "PreviewWidth", skinsLayout.previewWidth);
    cfg.WriteFloat("SKINS_LAYOUT", "PreviewBottomMargin", skinsLayout.previewBottomMargin);

    cfg.WriteVec("LOADING_SCREEN", "LogoPos", loadingScreenLayout.logoPos);
    cfg.WriteVec("LOADING_SCREEN", "LogoSize", loadingScreenLayout.logoSize);
    cfg.WriteVec("LOADING_SCREEN", "BarPos", loadingScreenLayout.barPos);
    cfg.WriteVec("LOADING_SCREEN", "BarSize", loadingScreenLayout.barSize);
    cfg.WriteRGBA("LOADING_SCREEN", "BarFillColor", loadingScreenLayout.barFillColor);
    cfg.WriteRGBA("LOADING_SCREEN", "BarBgColor", loadingScreenLayout.barBgColor);
#endif

#ifdef GTAVC
    cfg.WriteVec("TRAPEZOID_LAYOUT", "TopLeft", trapezoidLayout.topLeft);
    cfg.WriteVec("TRAPEZOID_LAYOUT", "TopRight", trapezoidLayout.topRight);
    cfg.WriteVec("TRAPEZOID_LAYOUT", "BottomLeft", trapezoidLayout.bottomLeft);
    cfg.WriteVec("TRAPEZOID_LAYOUT", "BottomRight", trapezoidLayout.bottomRight);
    cfg.WriteFloat("TRAPEZOID_LAYOUT", "BorderScale", trapezoidLayout.borderScale);
    cfg.WriteRGBA("TRAPEZOID_LAYOUT", "FillColor", trapezoidLayout.fillColor);
#endif

#if defined(GTA3)
    cfg.WriteFloat("MENU_HOOKS", "MarginX", menuHooksLayout.marginX);
    cfg.WriteVec("MENU_HOOKS", "ActionPos", menuHooksLayout.actionPos);
    cfg.WriteVec("MENU_HOOKS", "BriefsOffset", menuHooksLayout.briefsOffset);
    cfg.WriteFloat("MENU_HOOKS", "CrimRateY", menuHooksLayout.crimRateY);
    cfg.WriteFloat("MENU_HOOKS", "RateGapX", menuHooksLayout.rateGapX);
    cfg.WriteFloat("MENU_HOOKS", "StatOffsetY", menuHooksLayout.statOffsetY);
    cfg.WriteVec("MENU_HOOKS", "RedefineRectMargin", menuHooksLayout.redefineRectMargin);
    cfg.WriteFloat("MENU_HOOKS", "RedefineRectBottomMargin", menuHooksLayout.redefineRectBottomMargin);
#elif defined(GTAVC)
    cfg.WriteVec("MENU_HOOKS", "HeaderPos", menuHooksLayout.headerPos);
    cfg.WriteVec("MENU_HOOKS", "HeaderShadowPos", menuHooksLayout.headerShadowPos);
    cfg.WriteVec("MENU_HOOKS", "HeaderScale", menuHooksLayout.headerScale);
    cfg.WriteVec("MENU_HOOKS", "ActionPos", menuHooksLayout.actionPos);
    cfg.WriteFloat("MENU_HOOKS", "ActionWrapMargin", menuHooksLayout.actionWrapMargin);
    cfg.WriteFloat("MENU_HOOKS", "RightStringMargin", menuHooksLayout.rightStringMargin);
    cfg.WriteFloat("MENU_HOOKS", "StatMarginX", menuHooksLayout.statMarginX);
    cfg.WriteVec("MENU_HOOKS", "StatScale", menuHooksLayout.statScale);
    cfg.WriteFloat("MENU_HOOKS", "BriefsX", menuHooksLayout.briefsX);
    cfg.WriteFloat("MENU_HOOKS", "BriefsWrapMargin", menuHooksLayout.briefsWrapMargin);
#else
    cfg.WriteFloat("MENU_HOOKS", "ControlsRowPaddingY", menuHooksLayout.controlsRowPaddingY);
    cfg.WriteVec("MENU_HOOKS", "ControlsRowLabelScale", menuHooksLayout.controlsRowLabelScale);
    cfg.WriteFloat("MENU_HOOKS", "DialogOkHalfWidth", menuHooksLayout.dialogOkHalfWidth);
    cfg.WriteVec("MENU_HOOKS", "DialogOkYRange", menuHooksLayout.dialogOkYRange);
    cfg.WriteFloat("MENU_HOOKS", "FooterGuardY", menuHooksLayout.footerGuardY);
    cfg.WriteVec("MENU_HOOKS", "SaveTabHitMargin", menuHooksLayout.saveTabHitMargin);
    cfg.WriteVec("MENU_HOOKS", "SaveFooterYRange", menuHooksLayout.saveFooterYRange);
#endif

    cfg.Format("; SkyUI.ini - SkyUI Configuration\n"
               "; Generated automatically if missing.\n");
}

void Settings::GenerateDefault() {
    ConfigHelper cfg(iniPath);
    if (iniPath.empty()) return;
    if (!cfg.Exists()) {
        InitDefaults();
        Write();
    }
}

void Settings::Read() {
    Load(PLUGIN_PATH("SkyUI.ini"));
}

void Settings::Load(const std::string& path) {
    ConfigHelper cfg(path);

    iniPath = path;
    InitDefaults();
    GenerateDefault();
    ReloadLayoutOnly();

    // [MAIN]
    main.enabled = cfg.ReadBool("MAIN", "Enable", main.enabled);

    // [UI]
    ui.promptMode = cfg.ReadClampedInt("UI", "PromptMode", ui.promptMode, 0, 2);
    ui.displayAspect = cfg.ReadBool("UI", "ForceFixedAspectRatio", ui.displayAspect);
    ui.aspectOverride = cfg.ReadClampedFloat("UI", "MenuAspectRatio", ui.aspectOverride, 0.0f, 4.0f);
    if (ui.aspectOverride > 0.0f) ui.aspectOverride = (std::max)(ui.aspectOverride, 1.0f);
    ui.showGInputHint = cfg.ReadBool("UI", "ShowGInputHint", ui.showGInputHint);
#ifndef GTASA
    ui.reduceMotion = cfg.ReadBool("UI", "ReduceMotion", ui.reduceMotion);
    ui.animationSpeed = cfg.ReadClampedFloat("UI", "AnimationSpeed", ui.animationSpeed, 0.25f, 4.0f);
#endif
    ui.tabScale = cfg.ReadClampedFloat("UI", "TabTextScale", ui.tabScale, 0.65f, 1.25f);
    ui.helpScale = cfg.ReadClampedFloat("UI", "HelpTextScale", ui.helpScale, 0.65f, 1.25f);
#ifdef GTASA
    ui.ps2TripSkip = cfg.ReadBool("UI", "PS2TripSkip", ui.ps2TripSkip);

    // [MAP]
    map.borderEnabled = cfg.ReadBool("MAP", "BorderEnabled", map.borderEnabled);
    map.legendFix = cfg.ReadBool("MAP", "LegendFix", map.legendFix);
    map.removeBorder = cfg.ReadBool("MAP", "RemoveBorder", map.removeBorder);
    map.borderColor = cfg.ReadRGBA("MAP", "BorderColor", map.borderColor);
#endif

    // [CONTROLLER]
    controller.leftStickNavigationInMenu = cfg.ReadBool("CONTROLLER", "LeftStickNavigationInMenu", controller.leftStickNavigationInMenu);
    controller.deadZoneThreshold = cfg.ReadClampedInt("CONTROLLER", "DeadZoneThreshold", controller.deadZoneThreshold, 1, 127);

#ifdef GTASA
    // [CONTROLLER_HELPER_LAYOUT]
    controller.helperEnabled = cfg.ReadBool("CONTROLLER_HELPER_LAYOUT", "Enabled", controller.helperEnabled);
    controller.helperLeftOffset = ClampVec(cfg.ReadVec("CONTROLLER_HELPER_LAYOUT", "LeftOffset", controller.helperLeftOffset), -300.0f, 300.0f, -300.0f, 300.0f);
    controller.helperRightOffset = ClampVec(cfg.ReadVec("CONTROLLER_HELPER_LAYOUT", "RightOffset", controller.helperRightOffset), -300.0f, 300.0f, -300.0f, 300.0f);
    controller.helperRowSpacing = cfg.ReadClampedFloat("CONTROLLER_HELPER_LAYOUT", "RowSpacing", controller.helperRowSpacing, 5.0f, 60.0f);

    // [GALLERY]
    gallery.tileGallery = cfg.ReadBool("GALLERY", "TileGallery", gallery.tileGallery);
    gallery.statusOffset = ClampVec(cfg.ReadVec("GALLERY", "StatusOffset", gallery.statusOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.helperEnabled = cfg.ReadBool("GALLERY", "HelperEnabled", gallery.helperEnabled);
    gallery.helperOffset = ClampVec(cfg.ReadVec("GALLERY", "HelperOffset", gallery.helperOffset), -500.0f, 500.0f, -500.0f, 500.0f);
#endif

    ReloadGalleryAndMap();
}

void Settings::ReloadLayoutOnly() {
    ConfigHelper cfg(iniPath);

    InitPlatformLayoutDefaults(
        headerLayout,
        modloaderHeaderLayout,
        tabLayout,
        helperLayout,
        controllerScreenLayout,
        statsLayout,
        radioLayout,
        skinsLayout,
        loadingScreenLayout,
        helperLeftX,
        helperRightMargin,
        helperStartY,
        helperRowSpacing);
    LoadHeaderLayoutSection(cfg, "HEADER_LAYOUT", headerLayout);
#ifdef GTASA
    modloaderHeaderLayout = headerLayout;
    LoadHeaderLayoutSection(cfg, "MODLOADER_HEADER_LAYOUT", modloaderHeaderLayout);
#endif
    LoadTabLayoutSection(cfg, tabLayout);
#ifdef GTASA
    tabLayout.originalTab = cfg.ReadBool("TAB_LAYOUT", "OriginalTab", tabLayout.originalTab);
    tabLayout.hoverScaleEnabled = cfg.ReadBool("TAB_LAYOUT", "HoverScaleEnabled", tabLayout.hoverScaleEnabled);
    tabLayout.hoverScale = ClampVec(cfg.ReadVec("TAB_LAYOUT", "HoverScale", tabLayout.hoverScale), 0.50f, 2.00f, 0.50f, 2.00f);
#endif

    LoadPromptLayoutSection(cfg, "HELPER_LAYOUT", helperLayout);
    helperLeftX = cfg.ReadClampedFloat("HELPER_LAYOUT", "LeftX", helperLeftX, -640.0f, 1280.0f);
    helperRightMargin = cfg.ReadClampedFloat("HELPER_LAYOUT", "RightMargin", helperRightMargin, -640.0f, 1280.0f);
    helperStartY = cfg.ReadClampedFloat("HELPER_LAYOUT", "StartY", helperStartY, -480.0f, 960.0f);
    helperRowSpacing = cfg.ReadClampedFloat("HELPER_LAYOUT", "RowSpacing", helperRowSpacing, 4.0f, 100.0f);
#ifdef GTASA
    modloaderHelperLayout = { CVector2D(0.0f, -19.0f), CVector2D(1.0f, 1.0f), CVector2D(0.0f, 0.0f), 2.0f, 8.0f, CVector2D(0.35f, 0.95f), 110.0f, false };
    LoadPromptLayoutSection(cfg, "MODLOADER_HELPER_LAYOUT", modloaderHelperLayout);
    modloaderHelperLayout.promptRight = cfg.ReadBool("MODLOADER_HELPER_LAYOUT", "PromptRight", modloaderHelperLayout.promptRight);
#endif

    controllerScreenLayout.diagramPos = ClampVec(cfg.ReadVec("CONTROLLER_SCREEN", "DiagramPos", controllerScreenLayout.diagramPos), -640.0f, 1280.0f, -480.0f, 960.0f);
    controllerScreenLayout.diagramHalfSize = ClampVec(cfg.ReadVec("CONTROLLER_SCREEN", "DiagramHalfSize", controllerScreenLayout.diagramHalfSize), 10.0f, 640.0f, 10.0f, 480.0f);
    controllerScreenLayout.hintPos = ClampVec(cfg.ReadVec("CONTROLLER_SCREEN", "HintPos", controllerScreenLayout.hintPos), -640.0f, 1280.0f, -480.0f, 960.0f);
    controllerScreenLayout.hintScale = ClampVec(cfg.ReadVec("CONTROLLER_SCREEN", "HintScale", controllerScreenLayout.hintScale), 0.10f, 3.0f, 0.10f, 3.0f);
    controllerScreenLayout.labelColumnX = ClampVec(cfg.ReadVec("CONTROLLER_SCREEN", "LabelColumnX", controllerScreenLayout.labelColumnX), -400.0f, 400.0f, -400.0f, 400.0f);
#ifndef GTASA
    controllerScreenLayout.shoulderLabelOffset = ClampVec(cfg.ReadVec("CONTROLLER_SCREEN", "ShoulderLabelOffset", controllerScreenLayout.shoulderLabelOffset), -400.0f, 400.0f, -400.0f, 400.0f);
    controllerScreenLayout.centerLabelOffset = ClampVec(cfg.ReadVec("CONTROLLER_SCREEN", "CenterLabelOffset", controllerScreenLayout.centerLabelOffset), -400.0f, 400.0f, -400.0f, 400.0f);
    controllerScreenLayout.camLabelOffset = ClampVec(cfg.ReadVec("CONTROLLER_SCREEN", "CamLabelOffset", controllerScreenLayout.camLabelOffset), -400.0f, 400.0f, -400.0f, 400.0f);
    controllerScreenLayout.pauseLabelOffset = ClampVec(cfg.ReadVec("CONTROLLER_SCREEN", "PauseLabelOffset", controllerScreenLayout.pauseLabelOffset), -400.0f, 400.0f, -400.0f, 400.0f);
    controllerScreenLayout.jumpLabelOffset = ClampVec(cfg.ReadVec("CONTROLLER_SCREEN", "JumpLabelOffset", controllerScreenLayout.jumpLabelOffset), -400.0f, 400.0f, -400.0f, 400.0f);
    controllerScreenLayout.brakeLabelOffset = ClampVec(cfg.ReadVec("CONTROLLER_SCREEN", "BrakeLabelOffset", controllerScreenLayout.brakeLabelOffset), -400.0f, 400.0f, -400.0f, 400.0f);
    controllerScreenLayout.hornLabelOffset = ClampVec(cfg.ReadVec("CONTROLLER_SCREEN", "HornLabelOffset", controllerScreenLayout.hornLabelOffset), -400.0f, 400.0f, -400.0f, 400.0f);
#endif

#ifdef GTA3
    statsLayout.rowSpacing = cfg.ReadClampedFloat("STATS_LAYOUT", "RowSpacing", statsLayout.rowSpacing, 4.0f, 100.0f);
    statsLayout.crimRaY = cfg.ReadClampedFloat("STATS_LAYOUT", "CrimRaY", statsLayout.crimRaY, 0.0f, 480.0f);
    statsLayout.marginX = cfg.ReadClampedFloat("STATS_LAYOUT", "MarginX", statsLayout.marginX, 0.0f, 320.0f);
    statsLayout.scale = cfg.ReadClampedFloat("STATS_LAYOUT", "Scale", statsLayout.scale, 0.10f, 3.0f);

    radioLayout.startPos = ClampVec(cfg.ReadVec("RADIO_LAYOUT", "StartPos", radioLayout.startPos), -640.0f, 1280.0f, -480.0f, 960.0f);
    radioLayout.iconSize = cfg.ReadClampedFloat("RADIO_LAYOUT", "IconSize", radioLayout.iconSize, 8.0f, 300.0f);
    radioLayout.iconGap = cfg.ReadClampedFloat("RADIO_LAYOUT", "IconGap", radioLayout.iconGap, -20.0f, 100.0f);
#endif

#if SKYUI_IS_LCS
    skinsLayout.listPos = ClampVec(cfg.ReadVec("SKINS_LAYOUT", "ListPos", skinsLayout.listPos), -640.0f, 1280.0f, -480.0f, 960.0f);
    skinsLayout.listWidth = cfg.ReadClampedFloat("SKINS_LAYOUT", "ListWidth", skinsLayout.listWidth, 40.0f, 640.0f);
    skinsLayout.rowHeight = cfg.ReadClampedFloat("SKINS_LAYOUT", "RowHeight", skinsLayout.rowHeight, 4.0f, 60.0f);
    skinsLayout.headerScale = ClampVec(cfg.ReadVec("SKINS_LAYOUT", "HeaderScale", skinsLayout.headerScale), 0.10f, 3.0f, 0.10f, 3.0f);
    skinsLayout.itemScale = ClampVec(cfg.ReadVec("SKINS_LAYOUT", "ItemScale", skinsLayout.itemScale), 0.10f, 3.0f, 0.10f, 3.0f);
    skinsLayout.previewOffsetX = cfg.ReadClampedFloat("SKINS_LAYOUT", "PreviewOffsetX", skinsLayout.previewOffsetX, -320.0f, 640.0f);
    skinsLayout.previewWidth = cfg.ReadClampedFloat("SKINS_LAYOUT", "PreviewWidth", skinsLayout.previewWidth, 20.0f, 640.0f);
    skinsLayout.previewBottomMargin = cfg.ReadClampedFloat("SKINS_LAYOUT", "PreviewBottomMargin", skinsLayout.previewBottomMargin, 0.0f, 480.0f);

    loadingScreenLayout.logoPos = ClampVec(cfg.ReadVec("LOADING_SCREEN", "LogoPos", loadingScreenLayout.logoPos), -640.0f, 1280.0f, -480.0f, 960.0f);
    loadingScreenLayout.logoSize = ClampVec(cfg.ReadVec("LOADING_SCREEN", "LogoSize", loadingScreenLayout.logoSize), 10.0f, 1280.0f, 10.0f, 960.0f);
    loadingScreenLayout.barPos = ClampVec(cfg.ReadVec("LOADING_SCREEN", "BarPos", loadingScreenLayout.barPos), -640.0f, 1280.0f, -480.0f, 960.0f);
    loadingScreenLayout.barSize = ClampVec(cfg.ReadVec("LOADING_SCREEN", "BarSize", loadingScreenLayout.barSize), 10.0f, 1280.0f, 2.0f, 200.0f);
    loadingScreenLayout.barFillColor = cfg.ReadRGBA("LOADING_SCREEN", "BarFillColor", loadingScreenLayout.barFillColor);
    loadingScreenLayout.barBgColor = cfg.ReadRGBA("LOADING_SCREEN", "BarBgColor", loadingScreenLayout.barBgColor);
#endif

#ifdef GTAVC
    trapezoidLayout.topLeft = ClampVec(cfg.ReadVec("TRAPEZOID_LAYOUT", "TopLeft", trapezoidLayout.topLeft), -640.0f, 1280.0f, -480.0f, 960.0f);
    trapezoidLayout.topRight = ClampVec(cfg.ReadVec("TRAPEZOID_LAYOUT", "TopRight", trapezoidLayout.topRight), -640.0f, 1280.0f, -480.0f, 960.0f);
    trapezoidLayout.bottomLeft = ClampVec(cfg.ReadVec("TRAPEZOID_LAYOUT", "BottomLeft", trapezoidLayout.bottomLeft), -640.0f, 1280.0f, -480.0f, 960.0f);
    trapezoidLayout.bottomRight = ClampVec(cfg.ReadVec("TRAPEZOID_LAYOUT", "BottomRight", trapezoidLayout.bottomRight), -640.0f, 1280.0f, -480.0f, 960.0f);
    trapezoidLayout.borderScale = cfg.ReadClampedFloat("TRAPEZOID_LAYOUT", "BorderScale", trapezoidLayout.borderScale, 0.0f, 32.0f);
    trapezoidLayout.fillColor = cfg.ReadRGBA("TRAPEZOID_LAYOUT", "FillColor", trapezoidLayout.fillColor);
#endif

#if defined(GTA3)
    menuHooksLayout.marginX = cfg.ReadClampedFloat("MENU_HOOKS", "MarginX", menuHooksLayout.marginX, 0.0f, 320.0f);
    menuHooksLayout.actionPos = ClampVec(cfg.ReadVec("MENU_HOOKS", "ActionPos", menuHooksLayout.actionPos), -640.0f, 1280.0f, -480.0f, 960.0f);
    menuHooksLayout.briefsOffset = ClampVec(cfg.ReadVec("MENU_HOOKS", "BriefsOffset", menuHooksLayout.briefsOffset), -320.0f, 320.0f, -240.0f, 240.0f);
    menuHooksLayout.crimRateY = cfg.ReadClampedFloat("MENU_HOOKS", "CrimRateY", menuHooksLayout.crimRateY, 0.0f, 480.0f);
    menuHooksLayout.rateGapX = cfg.ReadClampedFloat("MENU_HOOKS", "RateGapX", menuHooksLayout.rateGapX, 0.0f, 200.0f);
    menuHooksLayout.statOffsetY = cfg.ReadClampedFloat("MENU_HOOKS", "StatOffsetY", menuHooksLayout.statOffsetY, -240.0f, 240.0f);
    menuHooksLayout.redefineRectMargin = ClampVec(cfg.ReadVec("MENU_HOOKS", "RedefineRectMargin", menuHooksLayout.redefineRectMargin), 0.0f, 320.0f, 0.0f, 240.0f);
    menuHooksLayout.redefineRectBottomMargin = cfg.ReadClampedFloat("MENU_HOOKS", "RedefineRectBottomMargin", menuHooksLayout.redefineRectBottomMargin, 0.0f, 240.0f);
#elif defined(GTAVC)
    menuHooksLayout.headerPos = ClampVec(cfg.ReadVec("MENU_HOOKS", "HeaderPos", menuHooksLayout.headerPos), -320.0f, 320.0f, -240.0f, 240.0f);
    menuHooksLayout.headerShadowPos = ClampVec(cfg.ReadVec("MENU_HOOKS", "HeaderShadowPos", menuHooksLayout.headerShadowPos), -320.0f, 320.0f, -240.0f, 240.0f);
    menuHooksLayout.headerScale = ClampVec(cfg.ReadVec("MENU_HOOKS", "HeaderScale", menuHooksLayout.headerScale), 0.10f, 4.0f, 0.10f, 5.0f);
    menuHooksLayout.actionPos = ClampVec(cfg.ReadVec("MENU_HOOKS", "ActionPos", menuHooksLayout.actionPos), -640.0f, 1280.0f, -480.0f, 960.0f);
    menuHooksLayout.actionWrapMargin = cfg.ReadClampedFloat("MENU_HOOKS", "ActionWrapMargin", menuHooksLayout.actionWrapMargin, 0.0f, 320.0f);
    menuHooksLayout.rightStringMargin = cfg.ReadClampedFloat("MENU_HOOKS", "RightStringMargin", menuHooksLayout.rightStringMargin, 0.0f, 320.0f);
    menuHooksLayout.statMarginX = cfg.ReadClampedFloat("MENU_HOOKS", "StatMarginX", menuHooksLayout.statMarginX, 0.0f, 320.0f);
    menuHooksLayout.statScale = ClampVec(cfg.ReadVec("MENU_HOOKS", "StatScale", menuHooksLayout.statScale), 0.10f, 3.0f, 0.10f, 3.0f);
    menuHooksLayout.briefsX = cfg.ReadClampedFloat("MENU_HOOKS", "BriefsX", menuHooksLayout.briefsX, 0.0f, 640.0f);
    menuHooksLayout.briefsWrapMargin = cfg.ReadClampedFloat("MENU_HOOKS", "BriefsWrapMargin", menuHooksLayout.briefsWrapMargin, 0.0f, 320.0f);
#else
    menuHooksLayout.controlsRowPaddingY = cfg.ReadClampedFloat("MENU_HOOKS", "ControlsRowPaddingY", menuHooksLayout.controlsRowPaddingY, 0.0f, 30.0f);
    menuHooksLayout.controlsRowLabelScale = ClampVec(cfg.ReadVec("MENU_HOOKS", "ControlsRowLabelScale", menuHooksLayout.controlsRowLabelScale), 0.10f, 2.0f, 0.10f, 2.0f);
    menuHooksLayout.dialogOkHalfWidth = cfg.ReadClampedFloat("MENU_HOOKS", "DialogOkHalfWidth", menuHooksLayout.dialogOkHalfWidth, 10.0f, 320.0f);
    menuHooksLayout.dialogOkYRange = ClampVec(cfg.ReadVec("MENU_HOOKS", "DialogOkYRange", menuHooksLayout.dialogOkYRange), 0.0f, 480.0f, 0.0f, 480.0f);
    menuHooksLayout.footerGuardY = cfg.ReadClampedFloat("MENU_HOOKS", "FooterGuardY", menuHooksLayout.footerGuardY, 0.0f, 480.0f);
    menuHooksLayout.saveTabHitMargin = ClampVec(cfg.ReadVec("MENU_HOOKS", "SaveTabHitMargin", menuHooksLayout.saveTabHitMargin), 0.0f, 60.0f, 0.0f, 60.0f);
    menuHooksLayout.saveFooterYRange = ClampVec(cfg.ReadVec("MENU_HOOKS", "SaveFooterYRange", menuHooksLayout.saveFooterYRange), 0.0f, 480.0f, 0.0f, 480.0f);
#endif

    bigMapLeftX = 39.5f;
    bigMapMiddleX = 360.5f;
    bigMapRightMargin = 38.0f;
    bigMapStartY = 422.0f;
    bigMapRowSpacing = 17.0f;
    bigMapLeftOffset = CVector2D(0.0f, 0.0f);
    bigMapMiddleOffset = CVector2D(20.0f, 0.0f);
    bigMapRightOffset = CVector2D(0.0f, 0.0f);
    bigMapHelperLayout = helperLayout;

    ui.helpScale = cfg.ReadClampedFloat("UI", "HelpTextScale", ui.helpScale, 0.65f, 1.25f);
}

void Settings::ReloadGalleryAndMap() {
#ifdef GTASA
    ConfigHelper cfg(iniPath);

    if (iniPath.empty()) return;

    // [GALLERY_SAVE_CONFIRM]
    gallery.savePhotoQuestionOffset = ClampVec(cfg.ReadVec("GALLERY_SAVE_CONFIRM", "QuestionOffset", gallery.savePhotoQuestionOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.savePhotoYesOffset = ClampVec(cfg.ReadVec("GALLERY_SAVE_CONFIRM", "YesOffset", gallery.savePhotoYesOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.savePhotoNoOffset = ClampVec(cfg.ReadVec("GALLERY_SAVE_CONFIRM", "NoOffset", gallery.savePhotoNoOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.savePhotoHelperSpreadX = cfg.ReadClampedFloat("GALLERY_SAVE_CONFIRM", "HelperSpreadX", gallery.savePhotoHelperSpreadX, -500.0f, 500.0f);

    // [GALLERY_FULLVIEW2]
    gallery.fullView2LeftOffset = ClampVec(cfg.ReadVec("GALLERY_FULLVIEW2", "LeftOffset", gallery.fullView2LeftOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.fullView2CenterOffset = ClampVec(cfg.ReadVec("GALLERY_FULLVIEW2", "CenterOffset", gallery.fullView2CenterOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.fullView2RightOffset = ClampVec(cfg.ReadVec("GALLERY_FULLVIEW2", "RightOffset", gallery.fullView2RightOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.fullView2RowSpacing = cfg.ReadClampedFloat("GALLERY_FULLVIEW2", "RowSpacing", gallery.fullView2RowSpacing, -500.0f, 500.0f);

    // [GALLERY]
    gallery.deleteCursorOffset = ClampVec(cfg.ReadVec("GALLERY", "DeleteCursorOffset", gallery.deleteCursorOffset), -200.0f, 200.0f, -120.0f, 120.0f);
    gallery.deleteCursorSize = ClampVec(cfg.ReadVec("GALLERY", "DeleteCursorSize", gallery.deleteCursorSize), 8.0f, 80.0f, 12.0f, 100.0f);

    // [GALLERY_TOP_ROW]
    gallery.topStatusOffset = ClampVec(cfg.ReadVec("GALLERY_TOP_ROW", "StatusOffset", gallery.topStatusOffset), -1000.0f, 1000.0f, -500.0f, 500.0f);
    gallery.topSaveOffset = ClampVec(cfg.ReadVec("GALLERY_TOP_ROW", "SaveOffset", gallery.topSaveOffset), -1000.0f, 1000.0f, -500.0f, 500.0f);
    gallery.topTextScale = ClampVec(cfg.ReadVec("GALLERY_TOP_ROW", "TextScale", gallery.topTextScale), 0.05f, 2.0f, 0.05f, 2.0f);
    gallery.topTextColor = cfg.ReadRGBA("GALLERY_TOP_ROW", "TextColor", gallery.topTextColor);
    gallery.showSaveHelper = cfg.ReadBool("GALLERY_TOP_ROW", "ShowSaveHelper", gallery.showSaveHelper);
    gallery.showStatus = cfg.ReadBool("GALLERY_TOP_ROW", "ShowStatus", gallery.showStatus);

    // [GALLERY_GRID]
    gallery.gridTileSize = ClampVec(cfg.ReadVec("GALLERY_GRID", "TileSize", gallery.gridTileSize), 20.0f, 500.0f, 20.0f, 400.0f);
    gallery.gridStep = ClampVec(cfg.ReadVec("GALLERY_GRID", "Step", gallery.gridStep), 20.0f, 500.0f, 20.0f, 400.0f);
    gallery.gridStartY = cfg.ReadClampedFloat("GALLERY_GRID", "StartY", gallery.gridStartY, 0.0f, 480.0f);

    // [GALLERY_FULLVIEW1]
    gallery.fullView1CenterOffset = ClampVec(cfg.ReadVec("GALLERY_FULLVIEW1", "CenterOffset", gallery.fullView1CenterOffset), -320.0f, 320.0f, 0.0f, 480.0f);
    gallery.fullView1MaxWidth = cfg.ReadClampedFloat("GALLERY_FULLVIEW1", "MaxWidth", gallery.fullView1MaxWidth, 40.0f, 1280.0f);
    gallery.fullView1TopLimit = cfg.ReadClampedFloat("GALLERY_FULLVIEW1", "TopLimit", gallery.fullView1TopLimit, 0.0f, 480.0f);
    gallery.fullView1BottomLimit = cfg.ReadClampedFloat("GALLERY_FULLVIEW1", "BottomLimit", gallery.fullView1BottomLimit, 0.0f, 480.0f);
    gallery.fullView1CounterOffset = ClampVec(cfg.ReadVec("GALLERY_FULLVIEW1", "CounterOffset", gallery.fullView1CounterOffset), -300.0f, 300.0f, -300.0f, 300.0f);

    // [GALLERY_SAVE_SUCCESS]
    gallery.saveSuccessTitlePos = ClampVec(cfg.ReadVec("GALLERY_SAVE_SUCCESS", "TitlePos", gallery.saveSuccessTitlePos), -640.0f, 1280.0f, -480.0f, 960.0f);
    gallery.saveSuccessMsgPos = ClampVec(cfg.ReadVec("GALLERY_SAVE_SUCCESS", "MessagePos", gallery.saveSuccessMsgPos), -640.0f, 1280.0f, -480.0f, 960.0f);
    gallery.saveSuccessOkY = cfg.ReadClampedFloat("GALLERY_SAVE_SUCCESS", "OkY", gallery.saveSuccessOkY, 0.0f, 480.0f);
    gallery.saveSuccessArrowOffset = ClampVec(cfg.ReadVec("GALLERY_SAVE_SUCCESS", "ArrowOffset", gallery.saveSuccessArrowOffset), -300.0f, 300.0f, -300.0f, 300.0f);
    gallery.saveSuccessHelperPos = ClampVec(cfg.ReadVec("GALLERY_SAVE_SUCCESS", "HelperPos", gallery.saveSuccessHelperPos), -640.0f, 1280.0f, -480.0f, 960.0f);

    // [MAP]
    map.dragEnabled = cfg.ReadBool("MAP", "DragEnabled", map.dragEnabled);
    map.dragScale = cfg.ReadClampedFloat("MAP", "DragScale", map.dragScale, -500.0f, 500.0f);

    // [MAP_ZOOM]
    map.zoomEnabled = cfg.ReadBool("MAP_ZOOM", "Enabled", map.zoomEnabled);
    map.zoomMax = cfg.ReadClampedFloat("MAP_ZOOM", "ZoomInMax", map.zoomMax, 50.0f, 2000.0f);
    map.zoomMin = cfg.ReadClampedFloat("MAP_ZOOM", "ZoomOutMin", map.zoomMin, 1.0f, 1000.0f);
    if (map.zoomMax <= map.zoomMin) {
        map.zoomMax = 1100.0f;
        map.zoomMin = 140.0f;
    }
    map.zoomOwnInput = cfg.ReadBool("MAP_ZOOM", "OwnInput", map.zoomOwnInput);
    map.zoomStep = cfg.ReadClampedFloat("MAP_ZOOM", "ZoomStep", map.zoomStep, 1.0f, 100.0f);
    map.zoomToCursor = cfg.ReadBool("MAP_ZOOM", "ZoomToCursor", map.zoomToCursor);
    map.zoomDebug = cfg.ReadBool("MAP_ZOOM", "DebugLog", map.zoomDebug);
    map.zoomWatch = cfg.ReadBool("MAP_ZOOM", "WatchWrites", map.zoomWatch);
    map.zoomWatchReads = cfg.ReadBool("MAP_ZOOM", "WatchReads", map.zoomWatchReads);
    map.zoomDumpCode = cfg.ReadBool("MAP_ZOOM", "DumpCode", map.zoomDumpCode);
    map.zoomUnhookWsf = cfg.ReadClampedInt("MAP_ZOOM", "UnhookWsfMap", map.zoomUnhookWsf, 0, 2);
    map.lockPosition = cfg.ReadBool("MAP_ZOOM", "LockPosition", map.lockPosition);
    map.zoomSmooth = cfg.ReadBool("MAP_ZOOM", "ZoomSmooth", map.zoomSmooth);
    map.zoomSmoothSpeed = cfg.ReadClampedFloat("MAP_ZOOM", "ZoomSmoothSpeed", map.zoomSmoothSpeed, 1.0f, 60.0f);
    map.zoomPadSpeed = cfg.ReadClampedFloat("MAP_ZOOM", "ZoomPadSpeed", map.zoomPadSpeed, 0.0f, 40.0f);
    map.padScrollSpeed = cfg.ReadClampedFloat("MAP_ZOOM", "PadScrollSpeed", map.padScrollSpeed, 0.1f, 20.0f);
    map.padScrollRefZoom = cfg.ReadClampedFloat("MAP_ZOOM", "PadScrollRefZoom", map.padScrollRefZoom, 0.0f, 5000.0f);
    map.padScrollGlide = cfg.ReadClampedFloat("MAP_ZOOM", "PadScrollGlide", map.padScrollGlide, 0.0f, 60.0f);
    map.edgeStop = cfg.ReadBool("MAP_ZOOM", "EdgeStop", map.edgeStop);
    map.edgeMargin = cfg.ReadClampedFloat("MAP_ZOOM", "EdgeMargin", map.edgeMargin, -200.0f, 200.0f);
    map.gridSnap = cfg.ReadBool("MAP_ZOOM", "GridSnap", map.gridSnap);
    map.gridThickness = cfg.ReadClampedFloat("MAP_ZOOM", "GridThickness", map.gridThickness, 0.0f, 10.0f);
    map.gridFollowCursor = cfg.ReadBool("MAP_ZOOM", "GridFollowCursor", map.gridFollowCursor);
#endif
}

void Settings::LoadControllerProfile(int maxConfigSetup) {
    plugin::config_file legacyConfig(true, false);
    ConfigHelper cfg(iniPath);

    controller.configSetup = std::clamp(static_cast<int>(legacyConfig["PrefsConfigSetup"].asInt(0)), 0, maxConfigSetup);
    controller.vibration = legacyConfig["PrefsVibration"].asBool(false);

    controller.configSetup = cfg.ReadClampedInt("CONTROLLER", "ConfigSetup", controller.configSetup, 0, maxConfigSetup);
    controller.vibration = cfg.ReadBool("CONTROLLER", "Vibration", controller.vibration);
#ifdef GTASA
    controller.playStationButtons = cfg.ReadBool("CONTROLLER", "ControllerType", controller.playStationButtons);
    tabLayout.originalTab = cfg.ReadBool("TAB_LAYOUT", "OriginalTab", tabLayout.originalTab);
#endif
}

void Settings::SaveControllerProfile() {
    ConfigHelper cfg(iniPath);

    cfg.WriteInt("CONTROLLER", "ConfigSetup", controller.configSetup);
    cfg.WriteInt("CONTROLLER", "Vibration", controller.vibration ? 1 : 0);
#ifdef GTASA
    cfg.WriteInt("CONTROLLER", "ControllerType", controller.playStationButtons ? 1 : 0);
    cfg.WriteInt("CONTROLLER", "LeftStickNavigationInMenu", controller.leftStickNavigationInMenu ? 1 : 0);
    cfg.WriteInt("CONTROLLER", "DeadZoneThreshold", controller.deadZoneThreshold);
#endif
}

bool Settings::WriteUIOption(const char* key, const char* valueText) {
    ConfigHelper cfg(iniPath);
    return cfg.WriteRaw("UI", key, valueText);
}
