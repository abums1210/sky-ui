#include "MenuOptions.h"
#include "ConfigHelper.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

SkyMenuOptions skyMenuOptions;

SkyMenuOptions::SkyMenuOptions() {
    controlsHelperEnabled = true;
    controlsHelperLeftOffsetX = 0.0f;
    controlsHelperLeftOffsetY = 0.0f;
    controlsHelperRightOffsetX = 0.0f;
    controlsHelperRightOffsetY = 0.0f;
    controlsHelperRowSpacing = 17.0f;

    galleryStatusOffsetX = 0.0f;
    galleryStatusOffsetY = 0.0f;
    galleryHelperEnabled = true;
    galleryHelperOffsetX = 0.0f;
    galleryHelperOffsetY = 0.0f;
    tileGallery = true;

    bigMapHelperLayout = { 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 2.0f, 2.0f, 0.35f, 0.95f };
    bigMapLeftX = 39.5f;
    bigMapMiddleX = 320.0f;
    bigMapRightMargin = 38.0f;
    bigMapStartY = 405.0f;
    bigMapRowSpacing = 17.0f;
    bigMapLeftOffsetX = 0.0f;
    bigMapLeftOffsetY = 0.0f;
    bigMapMiddleOffsetX = 20.0f;
    bigMapMiddleOffsetY = 25.0f;
    bigMapRightOffsetX = 50.0f;
    bigMapRightOffsetY = 0.0f;

    headerLayout = { 40.0f, 30.0f, 1.245f, 2.225f, true, 1.5f, 0.0f, 1.0f };
    modloaderHeaderLayout = { 40.0f, 30.0f, 1.30f, 2.30f, true, 1.5f, 0.0f, 1.0f };
    helperLayout = { 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 2.0f, 2.0f, 0.35f, 0.95f };
    modConfigLayout = { 0.0f, -19.0f, 1.0f, 1.0f, 0.0f, 0.0f, 2.0f, 8.0f, 0.35f, 0.95f };

    helperLeftX = 41.5f;
    helperRightMargin = 32.0f;
    helperStartY = 404.0f;
    helperRowSpacing = 18.0f;

    enabled = true;
    displayAspect = true;
    showGInputHint = true;
    ps2TripSkip = true;
    reduceMotion = false;

    mapBorderEnabled = false;
    mapLegendFix = true;
    mapRemoveBorder = true;
    mapBorderR = 0;
    mapBorderG = 0;
    mapBorderB = 0;
    mapBorderA = 255;
    modloaderPromptRight = false;
    promptMode = 0;
    aspectOverride = 0.0f;
    animationSpeed = 1.0f;
    tabScale = 1.0f;

    menuTabScaleEnabled = false;
    menuTabHoverScaleX = 1.10f;
    menuTabHoverScaleY = 1.10f;
    helpScale = 1.0f;
}

const HelperPromptLayout& SkyMenuOptions::PromptLayout(bool modConfig) const {
    return modConfig ? modConfigLayout : helperLayout;
}

float SkyMenuOptions::LayoutFloat(const char* section, const char* key, float fallback, float low, float high) const {
    ConfigHelper cfg(path);
    return cfg.ReadClampedFloat(section, key, fallback, low, high);
}

void SkyMenuOptions::LoadHeaderLayout(const char* section, HeaderLayout& layout) {
    ConfigHelper cfg(path);
    layout.positionX = cfg.ReadClampedFloat(section, "PositionX", layout.positionX, -640.0f, 1280.0f);
    layout.positionY = cfg.ReadClampedFloat(section, "PositionY", layout.positionY, -480.0f, 960.0f);
    layout.scaleX = cfg.ReadClampedFloat(section, "ScaleX", layout.scaleX, 0.20f, 5.0f);
    layout.scaleY = cfg.ReadClampedFloat(section, "ScaleY", layout.scaleY, 0.20f, 5.0f);
    layout.outlineEnabled = cfg.ReadBool(section, "OutlineEnabled", layout.outlineEnabled);
    layout.outlineThickness = cfg.ReadClampedFloat(section, "OutlineThickness", layout.outlineThickness, 0.0f, 5.0f);
    layout.letterSpacing = cfg.ReadClampedFloat(section, "LetterSpacing", layout.letterSpacing, -10.0f, 20.0f);
    layout.wordSpacing = cfg.ReadClampedFloat("HEADER_SPACING", "WordSpacing", 1.0f, 0.0f, 5.0f);
}

void SkyMenuOptions::LoadPromptLayout(const char* section, HelperPromptLayout& layout) {
    layout.offsetX = LayoutFloat(section, "OffsetX", layout.offsetX, -320.0f, 320.0f);
    layout.offsetY = LayoutFloat(section, "OffsetY", layout.offsetY, -240.0f, 240.0f);
    layout.spriteScaleX = LayoutFloat(section, "SpriteScaleX", layout.spriteScaleX, 0.20f, 4.0f);
    layout.spriteScaleY = LayoutFloat(section, "SpriteScaleY", layout.spriteScaleY, 0.20f, 4.0f);
    layout.spriteOffsetX = LayoutFloat(section, "SpriteOffsetX", layout.spriteOffsetX, -80.0f, 80.0f);
    layout.spriteOffsetY = LayoutFloat(section, "SpriteOffsetY", layout.spriteOffsetY, -80.0f, 80.0f);
    layout.spriteGap = LayoutFloat(section, "SpriteGap", layout.spriteGap, 0.0f, 80.0f);
    layout.spriteTextGap = LayoutFloat(section, "SpriteTextGap", layout.spriteTextGap, 0.0f, 80.0f);
    layout.textScaleX = LayoutFloat(section, "TextScaleX", layout.textScaleX, 0.10f, 2.0f);
    layout.textScaleY = LayoutFloat(section, "TextScaleY", layout.textScaleY, 0.10f, 3.0f);
}

float SkyMenuOptions::Number(const char* text, float fallback, float low, float high) {
    char* end = nullptr;
    float value = std::strtof(text, &end);
    if (end == text || !std::isfinite(value)) return fallback;
    while (*end == ' ' || *end == '\t') ++end;
    if (*end && *end != ';') return fallback;
    return std::clamp(value, low, high);
}

float SkyMenuOptions::ScaleValue(const char* text) {
    return Number(text, 1.0f, 0.65f, 1.25f);
}

bool SkyMenuOptions::ControllerPrompts(bool active) const {
    return promptMode == 2 || (promptMode == 0 && active);
}

float SkyMenuOptions::Aspect(float width, float height, float game) const {
    const float display = width > 0 && height > 0 ? width / height : 4.0f / 3.0f;
    if (aspectOverride > 0) return aspectOverride;
    return std::max(4.0f / 3.0f, displayAspect || !std::isfinite(game) || game <= 0 ? display : game);
}

float SkyMenuOptions::Blend(unsigned elapsed, float rate) const {
    if (reduceMotion) return 1.0f;
    return std::clamp(elapsed * rate * animationSpeed, 0.0f, 1.0f);
}

void SkyMenuOptions::ReloadLayoutOnly() {
    headerLayout = { 40.0f, 30.0f, 1.30f, 2.25f, true, 2.5f, 1.3f, 1.0f };
    headerLayout.wordSpacing = LayoutFloat("HEADER_SPACING", "word_spacing", 1.0f, 0.0f, 5.0f);
    modloaderHeaderLayout = headerLayout;

    helperLeftX = 39.5f;
    helperRightMargin = 38.0f;
    helperStartY = 405.0f;
    helperRowSpacing = 17.0f;
    helperLayout = { 0.0f, -2.0f, 1.0f, 1.0f, 2.0f, 0.4f, 1.3f, 4.7f, 0.33f, 0.95f };

    modConfigLayout = { 0.0f, -19.0f, 1.0f, 1.0f, 0.0f, 0.0f, 2.0f, 8.0f, 0.35f, 0.95f };
    LoadPromptLayout("MOD_CONFIG_PROMPT", modConfigLayout);

    bigMapLeftX = 39.5f;
    bigMapMiddleX = 360.5f;
    bigMapRightMargin = 38.0f;
    bigMapStartY = 422.0f;
    bigMapRowSpacing = 17.0f;
    bigMapLeftOffsetX = 0.0f;
    bigMapLeftOffsetY = 0.0f;
    bigMapMiddleOffsetX = 20.0f;
    bigMapMiddleOffsetY = 0.0f;
    bigMapRightOffsetX = 0.0f;
    bigMapRightOffsetY = 0.0f;
    bigMapHelperLayout = { 0.0f, -2.0f, 1.0f, 1.0f, 2.0f, 0.4f, 1.3f, 4.7f, 0.33f, 0.95f };

    Settings::iniPath = path;
    Settings::ReloadLayoutOnly();
    modloaderPromptRight = Settings::ui.modloaderPromptRight;
    helpScale = Settings::ui.helpScale;
    menuTabScaleEnabled = Settings::ui.menuTabScaleEnabled;
    menuTabHoverScaleX = Settings::ui.menuTabHoverScale.x;
    menuTabHoverScaleY = Settings::ui.menuTabHoverScale.y;
}

void SkyMenuOptions::Load(const std::string& filename) {
    path = filename;
    Settings::Load(filename);
    SyncFromSettings();
}

void SkyMenuOptions::SyncFromSettings() {
    enabled = Settings::main.enabled;

    promptMode = Settings::ui.promptMode;
    tabScale = Settings::ui.tabScale;
    helpScale = Settings::ui.helpScale;
    displayAspect = Settings::ui.displayAspect;
    aspectOverride = Settings::ui.aspectOverride;
    showGInputHint = Settings::ui.showGInputHint;
    reduceMotion = Settings::ui.reduceMotion;
    animationSpeed = Settings::ui.animationSpeed;
    menuTabScaleEnabled = Settings::ui.menuTabScaleEnabled;
    menuTabHoverScaleX = Settings::ui.menuTabHoverScale.x;
    menuTabHoverScaleY = Settings::ui.menuTabHoverScale.y;
    modloaderPromptRight = Settings::ui.modloaderPromptRight;

    ps2TripSkip = Settings::hud.ps2TripSkip;

    mapBorderEnabled = Settings::map.borderEnabled;
    mapLegendFix = Settings::map.legendFix;
    mapRemoveBorder = Settings::map.removeBorder;
    mapBorderR = Settings::map.borderColor.r;
    mapBorderG = Settings::map.borderColor.g;
    mapBorderB = Settings::map.borderColor.b;
    mapBorderA = Settings::map.borderColor.a;

    controlsHelperEnabled = Settings::controller.helperEnabled;
    controlsHelperLeftOffsetX = Settings::controller.helperLeftOffset.x;
    controlsHelperLeftOffsetY = Settings::controller.helperLeftOffset.y;
    controlsHelperRightOffsetX = Settings::controller.helperRightOffset.x;
    controlsHelperRightOffsetY = Settings::controller.helperRightOffset.y;
    controlsHelperRowSpacing = Settings::controller.helperRowSpacing;

    tileGallery = Settings::gallery.tileGallery;
    galleryStatusOffsetX = Settings::gallery.statusOffset.x;
    galleryStatusOffsetY = Settings::gallery.statusOffset.y;
    galleryHelperEnabled = Settings::gallery.helperEnabled;
    galleryHelperOffsetX = Settings::gallery.helperOffset.x;
    galleryHelperOffsetY = Settings::gallery.helperOffset.y;
}
