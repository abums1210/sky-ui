#include "plugin.h"
#include "Settings.h"
#include "ConfigHelper.h"
#include <algorithm>
#include <cstdio>

std::string Settings::iniPath;
SettingsMain Settings::main;
SettingsUI Settings::ui;
SettingsHud Settings::hud;
SettingsMap Settings::map;
SettingsController Settings::controller;
SettingsGallery Settings::gallery;

static CVector2D ClampVec(CVector2D v, float minX, float maxX, float minY, float maxY) {
    v.x = std::clamp(v.x, minX, maxX);
    v.y = std::clamp(v.y, minY, maxY);
    return v;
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
    ui.menuTabScaleEnabled = false;
    ui.menuTabHoverScale = CVector2D(1.10f, 1.10f);
    ui.ogTab = false;
    ui.modloaderPromptRight = false;

    // [HUD]
    hud.ps2TripSkip = true;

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
    map.zoomUnhookWsf = 2;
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
    cfg.WriteInt("UI", "ReduceMotion", ui.reduceMotion ? 1 : 0);
    cfg.WriteFloat("UI", "AnimationSpeed", ui.animationSpeed);
    cfg.WriteFloat("UI", "TabTextScale", ui.tabScale);
    cfg.WriteFloat("UI", "HelpTextScale", ui.helpScale);

    // [Menu] & [MODLOADER]
    cfg.WriteInt("Menu", "OGTab", ui.ogTab ? 1 : 0);
    cfg.WriteInt("MODLOADER", "ModloaderPrompt", ui.modloaderPromptRight ? 1 : 0);

    // [menu_tab_scale]
    cfg.WriteInt("menu_tab_scale", "Enabled", ui.menuTabScaleEnabled ? 1 : 0);
    cfg.WriteVec("menu_tab_scale", "Scale", ui.menuTabHoverScale, "Tab hover scale (X Y)");

    // [HUD]
    cfg.WriteInt("HUD", "PS2TripSkip", hud.ps2TripSkip ? 1 : 0);

    // [MAP]
    cfg.WriteInt("MAP", "Enabled", map.borderEnabled ? 1 : 0);
    cfg.WriteInt("MAP", "MapLegendFix", map.legendFix ? 1 : 0);
    cfg.WriteInt("MAP", "RemoveBorder", map.removeBorder ? 1 : 0);
    cfg.WriteRGBA("MAP", "BorderColor", map.borderColor, "Map border color (R G B A)");

    // [MAP_DRAG]
    cfg.WriteInt("MAP_DRAG", "DragEnabled", map.dragEnabled ? 1 : 0);
    cfg.WriteFloat("MAP_DRAG", "DragScale", map.dragScale);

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
    cfg.WriteInt("MAP_ZOOM", "MapEdgeStop", map.edgeStop ? 1 : 0);
    cfg.WriteFloat("MAP_ZOOM", "MapEdgeMargin", map.edgeMargin);
    cfg.WriteInt("MAP_ZOOM", "GridSnap", map.gridSnap ? 1 : 0);
    cfg.WriteFloat("MAP_ZOOM", "GridThickness", map.gridThickness);
    cfg.WriteInt("MAP_ZOOM", "GridFollowCursor", map.gridFollowCursor ? 1 : 0);

    // [CONTROLLER]
    cfg.WriteInt("CONTROLLER", "PrefsConfigSetup", controller.configSetup);
    cfg.WriteInt("CONTROLLER", "PrefsVibration", controller.vibration ? 1 : 0);
    cfg.WriteInt("CONTROLLER", "ControllerType", controller.playStationButtons ? 1 : 0);

    // [CONTROLS_HELPER]
    cfg.WriteInt("CONTROLS_HELPER", "Enabled", controller.helperEnabled ? 1 : 0);
    cfg.WriteVec("CONTROLS_HELPER", "LeftOffset", controller.helperLeftOffset);
    cfg.WriteVec("CONTROLS_HELPER", "RightOffset", controller.helperRightOffset);
    cfg.WriteFloat("CONTROLS_HELPER", "RowSpacing", controller.helperRowSpacing);

    // [GALLERY] & [GALLERY_HELPER]
    cfg.WriteInt("GALLERY", "TileGallery", gallery.tileGallery ? 1 : 0);
    cfg.WriteVec("GALLERY", "StatusOffset", gallery.statusOffset);
    cfg.WriteInt("GALLERY_HELPER", "Enabled", gallery.helperEnabled ? 1 : 0);
    cfg.WriteVec("GALLERY_HELPER", "Offset", gallery.helperOffset);

    // [SAVE_PHOTO_LAYOUT]
    cfg.WriteVec("SAVE_PHOTO_LAYOUT", "QuestionOffset", gallery.savePhotoQuestionOffset);
    cfg.WriteVec("SAVE_PHOTO_LAYOUT", "YesOffset", gallery.savePhotoYesOffset);
    cfg.WriteVec("SAVE_PHOTO_LAYOUT", "NoOffset", gallery.savePhotoNoOffset);
    cfg.WriteFloat("SAVE_PHOTO_LAYOUT", "HelperSpreadX", gallery.savePhotoHelperSpreadX);

    // [GALLERY_FULLVIEW2_LAYOUT]
    cfg.WriteVec("GALLERY_FULLVIEW2_LAYOUT", "LeftOffset", gallery.fullView2LeftOffset);
    cfg.WriteVec("GALLERY_FULLVIEW2_LAYOUT", "CenterOffset", gallery.fullView2CenterOffset);
    cfg.WriteVec("GALLERY_FULLVIEW2_LAYOUT", "RightOffset", gallery.fullView2RightOffset);
    cfg.WriteFloat("GALLERY_FULLVIEW2_LAYOUT", "RowSpacingAdjust", gallery.fullView2RowSpacing);

    // [GALLERY_DELETE]
    cfg.WriteVec("GALLERY_DELETE", "CursorOffset", gallery.deleteCursorOffset);
    cfg.WriteVec("GALLERY_DELETE", "CursorSize", gallery.deleteCursorSize);

    // [GALLERY_TOP_ROW]
    cfg.WriteVec("GALLERY_TOP_ROW", "StatusOffset", gallery.topStatusOffset);
    cfg.WriteVec("GALLERY_TOP_ROW", "SaveOffset", gallery.topSaveOffset);
    cfg.WriteVec("GALLERY_TOP_ROW", "TextScale", gallery.topTextScale);
    cfg.WriteRGBA("GALLERY_TOP_ROW", "TextColor", gallery.topTextColor);
    cfg.WriteInt("GALLERY_TOP_ROW", "ShowSaveHelper", gallery.showSaveHelper ? 1 : 0);
    cfg.WriteInt("GALLERY_TOP_ROW", "ShowStatus", gallery.showStatus ? 1 : 0);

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
    ui.reduceMotion = cfg.ReadBool("UI", "ReduceMotion", ui.reduceMotion);
    ui.animationSpeed = cfg.ReadClampedFloat("UI", "AnimationSpeed", ui.animationSpeed, 0.25f, 4.0f);
    ui.tabScale = cfg.ReadClampedFloat("UI", "TabTextScale", ui.tabScale, 0.65f, 1.25f);
    ui.helpScale = cfg.ReadClampedFloat("UI", "HelpTextScale", ui.helpScale, 0.65f, 1.25f);

    // [HUD]
    hud.ps2TripSkip = cfg.ReadBool("HUD", "PS2TripSkip", hud.ps2TripSkip);

    // [MAP]
    map.borderEnabled = cfg.ReadBool("MAP", "Enabled", map.borderEnabled);
    map.legendFix = cfg.ReadBool("MAP", "MapLegendFix", map.legendFix);
    map.removeBorder = cfg.ReadBool("MAP", "RemoveBorder", map.removeBorder);
    map.borderColor = cfg.ReadRGBA("MAP", "BorderColor", map.borderColor);

    // [CONTROLS_HELPER]
    controller.helperEnabled = cfg.ReadBool("CONTROLS_HELPER", "Enabled", controller.helperEnabled);
    controller.helperLeftOffset = ClampVec(cfg.ReadVec("CONTROLS_HELPER", "LeftOffset", controller.helperLeftOffset), -300.0f, 300.0f, -300.0f, 300.0f);
    controller.helperRightOffset = ClampVec(cfg.ReadVec("CONTROLS_HELPER", "RightOffset", controller.helperRightOffset), -300.0f, 300.0f, -300.0f, 300.0f);
    controller.helperRowSpacing = cfg.ReadClampedFloat("CONTROLS_HELPER", "RowSpacing", controller.helperRowSpacing, 5.0f, 60.0f);

    // [GALLERY] & [GALLERY_HELPER]
    gallery.tileGallery = cfg.ReadBool("GALLERY", "TileGallery", gallery.tileGallery);
    gallery.statusOffset = ClampVec(cfg.ReadVec("GALLERY", "StatusOffset", gallery.statusOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.helperEnabled = cfg.ReadBool("GALLERY_HELPER", "Enabled", gallery.helperEnabled);
    gallery.helperOffset = ClampVec(cfg.ReadVec("GALLERY_HELPER", "Offset", gallery.helperOffset), -500.0f, 500.0f, -500.0f, 500.0f);

    ReloadGalleryAndMap();
}

void Settings::ReloadLayoutOnly() {
    ConfigHelper cfg(iniPath);

    ui.modloaderPromptRight = cfg.ReadBool("MODLOADER", "ModloaderPrompt", ui.modloaderPromptRight);
    ui.helpScale = cfg.ReadClampedFloat("UI", "HelpTextScale", ui.helpScale, 0.65f, 1.25f);
    ui.menuTabScaleEnabled = cfg.ReadBool("menu_tab_scale", "Enabled", ui.menuTabScaleEnabled);
    ui.menuTabHoverScale = ClampVec(cfg.ReadVec("menu_tab_scale", "Scale", ui.menuTabHoverScale), 0.50f, 2.00f, 0.50f, 2.00f);
}

void Settings::ReloadGalleryAndMap() {
    ConfigHelper cfg(iniPath);

    if (iniPath.empty()) return;

    // [SAVE_PHOTO_LAYOUT]
    gallery.savePhotoQuestionOffset = ClampVec(cfg.ReadVec("SAVE_PHOTO_LAYOUT", "QuestionOffset", gallery.savePhotoQuestionOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.savePhotoYesOffset = ClampVec(cfg.ReadVec("SAVE_PHOTO_LAYOUT", "YesOffset", gallery.savePhotoYesOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.savePhotoNoOffset = ClampVec(cfg.ReadVec("SAVE_PHOTO_LAYOUT", "NoOffset", gallery.savePhotoNoOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.savePhotoHelperSpreadX = cfg.ReadClampedFloat("SAVE_PHOTO_LAYOUT", "HelperSpreadX", gallery.savePhotoHelperSpreadX, -500.0f, 500.0f);

    // [GALLERY_FULLVIEW2_LAYOUT]
    gallery.fullView2LeftOffset = ClampVec(cfg.ReadVec("GALLERY_FULLVIEW2_LAYOUT", "LeftOffset", gallery.fullView2LeftOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.fullView2CenterOffset = ClampVec(cfg.ReadVec("GALLERY_FULLVIEW2_LAYOUT", "CenterOffset", gallery.fullView2CenterOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.fullView2RightOffset = ClampVec(cfg.ReadVec("GALLERY_FULLVIEW2_LAYOUT", "RightOffset", gallery.fullView2RightOffset), -500.0f, 500.0f, -500.0f, 500.0f);
    gallery.fullView2RowSpacing = cfg.ReadClampedFloat("GALLERY_FULLVIEW2_LAYOUT", "RowSpacingAdjust", gallery.fullView2RowSpacing, -500.0f, 500.0f);

    // [GALLERY_DELETE]
    gallery.deleteCursorOffset = ClampVec(cfg.ReadVec("GALLERY_DELETE", "CursorOffset", gallery.deleteCursorOffset), -200.0f, 200.0f, -120.0f, 120.0f);
    gallery.deleteCursorSize = ClampVec(cfg.ReadVec("GALLERY_DELETE", "CursorSize", gallery.deleteCursorSize), 8.0f, 80.0f, 12.0f, 100.0f);

    // [GALLERY_TOP_ROW]
    gallery.topStatusOffset = ClampVec(cfg.ReadVec("GALLERY_TOP_ROW", "StatusOffset", gallery.topStatusOffset), -1000.0f, 1000.0f, -500.0f, 500.0f);
    gallery.topSaveOffset = ClampVec(cfg.ReadVec("GALLERY_TOP_ROW", "SaveOffset", gallery.topSaveOffset), -1000.0f, 1000.0f, -500.0f, 500.0f);
    gallery.topTextScale = ClampVec(cfg.ReadVec("GALLERY_TOP_ROW", "TextScale", gallery.topTextScale), 0.05f, 2.0f, 0.05f, 2.0f);
    gallery.topTextColor = cfg.ReadRGBA("GALLERY_TOP_ROW", "TextColor", gallery.topTextColor);
    gallery.showSaveHelper = cfg.ReadBool("GALLERY_TOP_ROW", "ShowSaveHelper", gallery.showSaveHelper);
    gallery.showStatus = cfg.ReadBool("GALLERY_TOP_ROW", "ShowStatus", gallery.showStatus);

    // [MAP_DRAG]
    map.dragEnabled = cfg.ReadBool("MAP_DRAG", "DragEnabled", map.dragEnabled);
    map.dragScale = cfg.ReadClampedFloat("MAP_DRAG", "DragScale", map.dragScale, -500.0f, 500.0f);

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
    map.edgeStop = cfg.ReadBool("MAP_ZOOM", "MapEdgeStop", map.edgeStop);
    map.edgeMargin = cfg.ReadClampedFloat("MAP_ZOOM", "MapEdgeMargin", map.edgeMargin, -200.0f, 200.0f);
    map.gridSnap = cfg.ReadBool("MAP_ZOOM", "GridSnap", map.gridSnap);
    map.gridThickness = cfg.ReadClampedFloat("MAP_ZOOM", "GridThickness", map.gridThickness, 0.0f, 10.0f);
    map.gridFollowCursor = cfg.ReadBool("MAP_ZOOM", "GridFollowCursor", map.gridFollowCursor);
}

void Settings::LoadControllerProfile(int maxConfigSetup) {
    plugin::config_file legacyConfig(true, false);
    ConfigHelper cfg(iniPath);

    controller.configSetup = std::clamp(static_cast<int>(legacyConfig["PrefsConfigSetup"].asInt(0)), 0, maxConfigSetup);
    controller.vibration = legacyConfig["PrefsVibration"].asBool(false);

    controller.configSetup = cfg.ReadClampedInt("CONTROLLER", "PrefsConfigSetup", controller.configSetup, 0, maxConfigSetup);
    controller.vibration = cfg.ReadBool("CONTROLLER", "PrefsVibration", controller.vibration);
    controller.playStationButtons = cfg.ReadBool("CONTROLLER", "ControllerType", controller.playStationButtons);
    ui.ogTab = cfg.ReadBool("Menu", "OGTab", ui.ogTab);
}

void Settings::SaveControllerProfile() {
    ConfigHelper cfg(iniPath);

    cfg.WriteInt("CONTROLLER", "PrefsConfigSetup", controller.configSetup);
    cfg.WriteInt("CONTROLLER", "PrefsVibration", controller.vibration ? 1 : 0);
#ifdef GTASA
    cfg.WriteInt("CONTROLLER", "ControllerType", controller.playStationButtons ? 1 : 0);
#endif
}

bool Settings::WriteUIOption(const char* key, const char* valueText) {
    ConfigHelper cfg(iniPath);
    return cfg.WriteRaw("UI", key, valueText);
}
