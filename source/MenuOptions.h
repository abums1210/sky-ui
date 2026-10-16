#pragma once
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>

struct SkyMenuOptions {
    // SKYUI_CONTROLS_HELPER_STAGE1_V1
    bool controlsHelperEnabled = true;
    float controlsHelperLeftOffsetX = 0.0f;
    float controlsHelperLeftOffsetY = 0.0f;
    float controlsHelperRightOffsetX = 0.0f;
    float controlsHelperRightOffsetY = 0.0f;
    float controlsHelperRowSpacing = 17.0f;
    // SKYUI_GALLERY_STATUS_LEFT_V36
    float galleryStatusOffsetX = 0.0f;
    float galleryStatusOffsetY = 0.0f;
    // SKYUI_GALLERY_HELPER_CONFIG_V35
    bool galleryHelperEnabled = true;
    float galleryHelperOffsetX = 0.0f;
    float galleryHelperOffsetY = 0.0f;
    // SKYUI_GALLERY_CONFIG_V33
    bool tileGallery = true;
    // SKYUI_CONFIGURABLE_LAYOUT_V1
    // Values match the uploaded SkyUI 1.4 layout when INI keys are omitted.
    struct HeaderLayout {
        float positionX = 40.0f;
        float positionY = 30.0f;
        float scaleX = 1.245f;
        float scaleY = 2.225f;
        // SKYUI_V25_HEADER_CONFIG
        bool outlineEnabled = true;
        float outlineThickness = 1.5f;
        float letterSpacing = 0.0f;
        float wordSpacing = 1.0f;
    };

    struct HelperPromptLayout {
        // Group offsets in 640x480-style virtual UI units, applied to
        // the whole sprite + label group (including right-anchored groups).
        float offsetX = 0.0f;
        float offsetY = 0.0f;
        // Multipliers on the existing 16.4-height sprite.
        float spriteScaleX = 1.0f;
        float spriteScaleY = 1.0f;
        // Additional fine offsets relative to SkyUI's existing +2px X
        // and +ScaleY(1.5) Y sprite baseline.
        float spriteOffsetX = 0.0f;
        float spriteOffsetY = 0.0f;
        float spriteGap = 2.0f;
        float spriteTextGap = 2.0f;
        // Absolute font factors, still multiplied once by fHelpTextScale.
        float textScaleX = 0.35f;
        float textScaleY = 0.95f;
    };

    // SKYUI_BIG_MAP_HELPER_CONFIG_V1
    // Independent layout for the GTA SA Big Map page.
    HelperPromptLayout bigMapHelperLayout;

    float bigMapLeftX = 39.5f;
    float bigMapMiddleX = 320.0f;
    float bigMapRightMargin = 38.0f;
    float bigMapStartY = 405.0f;
    float bigMapRowSpacing = 17.0f;

    float bigMapLeftOffsetX = 0.0f;
    float bigMapLeftOffsetY = 0.0f;
    float bigMapMiddleOffsetX = 20.0f;
    float bigMapMiddleOffsetY = 25.0f;
    float bigMapRightOffsetX = 50.0f;
    float bigMapRightOffsetY = 0.0f;

    HeaderLayout headerLayout;
    HeaderLayout modloaderHeaderLayout = {40.0f, 30.0f, 1.30f, 2.30f};
    HelperPromptLayout helperLayout;
    HelperPromptLayout modConfigLayout = {0.0f, -19.0f, 1.0f, 1.0f, 0.0f, 0.0f, 2.0f, 8.0f, 0.35f, 0.95f};

    float helperLeftX = 41.5f;
    float helperRightMargin = 32.0f;
    float helperStartY = 404.0f;
    float helperRowSpacing = 18.0f;

    const HelperPromptLayout& PromptLayout(bool modConfig) const {
        return modConfig ? modConfigLayout : helperLayout;
    }

    float LayoutFloat(const char* section, const char* key,
                      float fallback, float low, float high) const {
        char value[64] = {};
        GetPrivateProfileStringA(section, key, "", value, sizeof(value), path.c_str());
        return value[0] ? Number(value, fallback, low, high) : fallback;
    }

    void LoadHeaderLayout(const char* section, HeaderLayout& layout) {
        layout.positionX = LayoutFloat(section, "position_x", layout.positionX, -640.0f, 1280.0f);
        layout.positionY = LayoutFloat(section, "position_y", layout.positionY, -480.0f, 960.0f);
        layout.scaleX = LayoutFloat(section, "scale_x", layout.scaleX, 0.20f, 5.0f);
        layout.scaleY = LayoutFloat(section, "scale_y", layout.scaleY, 0.20f, 5.0f);
        layout.outlineEnabled =
            GetPrivateProfileIntA(section, "OutlineEnabled",
                                  layout.outlineEnabled ? 1 : 0,
                                  path.c_str()) != 0;
        layout.outlineThickness =
            LayoutFloat(section, "OutlineThickness",
                        layout.outlineThickness, 0.0f, 5.0f);
        layout.letterSpacing =
            LayoutFloat(section, "LetterSpacing",
                        layout.letterSpacing, -10.0f, 20.0f);
        layout.wordSpacing =
            LayoutFloat("HEADER_SPACING", "word_spacing",
                        1.0f, 0.0f, 5.0f);
    }

    void LoadPromptLayout(const char* section, HelperPromptLayout& layout) {
        layout.offsetX = LayoutFloat(section, "offset_x", layout.offsetX, -320.0f, 320.0f);
        layout.offsetY = LayoutFloat(section, "offset_y", layout.offsetY, -240.0f, 240.0f);
        layout.spriteScaleX = LayoutFloat(section, "sprite_scale_x", layout.spriteScaleX, 0.20f, 4.0f);
        layout.spriteScaleY = LayoutFloat(section, "sprite_scale_y", layout.spriteScaleY, 0.20f, 4.0f);
        layout.spriteOffsetX = LayoutFloat(section, "sprite_offset_x", layout.spriteOffsetX, -80.0f, 80.0f);
        layout.spriteOffsetY = LayoutFloat(section, "sprite_offset_y", layout.spriteOffsetY, -80.0f, 80.0f);
        layout.spriteGap = LayoutFloat(section, "sprite_gap", layout.spriteGap, 0.0f, 80.0f);
        layout.spriteTextGap = LayoutFloat(section, "sprite_text_gap", layout.spriteTextGap, 0.0f, 80.0f);
        layout.textScaleX = LayoutFloat(section, "text_scale_x", layout.textScaleX, 0.10f, 2.0f);
        layout.textScaleY = LayoutFloat(section, "text_scale_y", layout.textScaleY, 0.10f, 3.0f);
    }
    bool enabled = true;
    bool displayAspect = true;
    bool showGInputHint = true;
    bool ps2TripSkip = true;
    bool reduceMotion = false;

    // SA map border
    bool mapBorderEnabled = false;
    bool mapLegendFix = true;
    bool mapRemoveBorder = true;
    int mapBorderR = 0;
    int mapBorderG = 0;
    int mapBorderB = 0;
    int mapBorderA = 255;
    bool modloaderPromptRight = false;
    int promptMode = 0; // 0 automatic, 1 keyboard/mouse, 2 controller (visual only)
    float aspectOverride = 0.0f;
    float animationSpeed = 1.0f;
    float tabScale = 1.0f;

    // SKYUI_MENU_TAB_HOVER_SCALE_V1
    bool menuTabScaleEnabled = false;
    float menuTabHoverScaleX = 1.10f;
    float menuTabHoverScaleY = 1.10f;
    float helpScale = 1.0f;
    std::string path;
    static float Number(const char* text, float fallback, float low, float high) {
        char* end = nullptr;
        float value = std::strtof(text, &end);
        if (end == text || !std::isfinite(value)) return fallback;
        while (*end == ' ' || *end == '\t') ++end;
        if (*end && *end != ';') return fallback;
        return std::clamp(value, low, high);
    }
    static float ScaleValue(const char* text) { return Number(text, 1.0f, 0.65f, 1.25f); }
    bool ControllerPrompts(bool active) const { return promptMode == 2 || (promptMode == 0 && active); }
    float Aspect(float width, float height, float game) const {
        const float display = width > 0 && height > 0 ? width / height : 4.0f / 3.0f;
        if (aspectOverride > 0) return aspectOverride;
        // A height-scaled 4:3 canvas otherwise extends outside 5:4/portrait displays.
        return std::max(4.0f / 3.0f, displayAspect || !std::isfinite(game) || game <= 0 ? display : game);
    }
    float Blend(unsigned elapsed, float rate = 0.02f) const {
        if (reduceMotion) return 1.0f;
        return std::clamp(elapsed * rate * animationSpeed, 0.0f, 1.0f);
    }
    // SKYUI_LAYOUT_AUTO_RELOAD_V2
    // Re-read only draw-time layout settings. Never reload startup-only patches,
    // textures, input initialization, language state, or the entire menu setup.
    // Invoked on the game/menu thread; no partial values are drawn mid-call.
    void ReloadLayoutOnly() {
        // Layout settings: reset defaults on each Load before reading the INI.
        // SKYUI_HARDCODED_LAYOUTS_V1
        // These five layouts are compiled defaults.
        // They are no longer overridden by their former INI sections.

        // [HEADER]
        headerLayout = HeaderLayout{};
        headerLayout.positionX = 40.0f;
        headerLayout.positionY = 30.0f;
        headerLayout.scaleX = 1.30f;
        headerLayout.scaleY = 2.25f;
        headerLayout.outlineEnabled = true;
        headerLayout.outlineThickness = 2.5f;
        headerLayout.letterSpacing = 1.3f;

        // [MODLOADER_HEADER]
        // Shared between initial menu and pause game menu.
        headerLayout.wordSpacing =
            LayoutFloat("HEADER_SPACING", "word_spacing",
                        1.0f, 0.0f, 5.0f);
        modloaderHeaderLayout = headerLayout;

        // [HELPER_PROMPT]
        helperLayout = HelperPromptLayout{};
        helperLeftX = 39.5f;
        helperRightMargin = 38.0f;
        helperStartY = 405.0f;
        helperRowSpacing = 17.0f;

        helperLayout.offsetX = 0.0f;
        helperLayout.offsetY = -2.0f;
        helperLayout.spriteScaleX = 1.0f;
        helperLayout.spriteScaleY = 1.0f;
        helperLayout.spriteOffsetX = 2.0f;
        helperLayout.spriteOffsetY = 0.4f;
        helperLayout.spriteGap = 1.3f;
        helperLayout.spriteTextGap = 4.7f;
        helperLayout.textScaleX = 0.33f;
        helperLayout.textScaleY = 0.95f;

        // [MOD_CONFIG_PROMPT]
        modConfigLayout = HelperPromptLayout{};
        modConfigLayout.offsetX = 0.0f;
        modConfigLayout.offsetY = -19.0f;
        modConfigLayout.spriteScaleX = 1.0f;
        modConfigLayout.spriteScaleY = 1.0f;
        modConfigLayout.spriteOffsetX = 0.0f;
        modConfigLayout.spriteOffsetY = 0.0f;
        modConfigLayout.spriteGap = 2.0f;
        modConfigLayout.spriteTextGap = 8.0f;
        modConfigLayout.textScaleX = 0.35f;
        modConfigLayout.textScaleY = 0.95f;

        // SKYUI_MODCONFIG_INI_AND_FLICKER_FIX_V1
        // Read Mod Config layout once during normal startup.
        // Automatic INI hot reload remains disabled.
        LoadPromptLayout("MOD_CONFIG_PROMPT", modConfigLayout);

        // [BigMapHelper]
        bigMapHelperLayout = HelperPromptLayout{};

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

        bigMapHelperLayout.offsetX = 0.0f;
        bigMapHelperLayout.offsetY = -2.0f;
        bigMapHelperLayout.spriteScaleX = 1.0f;
        bigMapHelperLayout.spriteScaleY = 1.0f;
        bigMapHelperLayout.spriteOffsetX = 2.0f;
        bigMapHelperLayout.spriteOffsetY = 0.4f;
        bigMapHelperLayout.spriteGap = 1.3f;
        bigMapHelperLayout.spriteTextGap = 4.7f;
        bigMapHelperLayout.textScaleX = 0.33f;
        bigMapHelperLayout.textScaleY = 0.95f;
        // SKYUI_MODLOADER_PROMPT_INI_V1
        // 0 = original position
        // 1 = bottom-right, below MOVE
        modloaderPromptRight =
            GetPrivateProfileIntA(
                "MODLOADER", "modloader_prompt", 0, path.c_str()) != 0;
        char text[64];
        GetPrivateProfileStringA("UI", "fHelpTextScale", "1.0", text, sizeof(text), path.c_str());
        helpScale = ScaleValue(text);

        menuTabScaleEnabled =
            GetPrivateProfileIntA(
                "menu_tab_scale", "enabled", 0, path.c_str()) != 0;

        menuTabHoverScaleX =
            LayoutFloat("menu_tab_scale", "scale_x", 1.10f, 0.50f, 2.00f);

        menuTabHoverScaleY =
            LayoutFloat("menu_tab_scale", "scale_y", 1.10f, 0.50f, 2.00f);
    }

    void ApplyLayoutFrom(const SkyMenuOptions& updated) {
        headerLayout = updated.headerLayout;
        modloaderHeaderLayout = updated.modloaderHeaderLayout;
        helperLayout = updated.helperLayout;
        bigMapHelperLayout = updated.bigMapHelperLayout;

        bigMapLeftX = updated.bigMapLeftX;
        bigMapMiddleX = updated.bigMapMiddleX;
        bigMapRightMargin = updated.bigMapRightMargin;
        bigMapStartY = updated.bigMapStartY;
        bigMapRowSpacing = updated.bigMapRowSpacing;

        bigMapLeftOffsetX = updated.bigMapLeftOffsetX;
        bigMapLeftOffsetY = updated.bigMapLeftOffsetY;
        bigMapMiddleOffsetX = updated.bigMapMiddleOffsetX;
        bigMapMiddleOffsetY = updated.bigMapMiddleOffsetY;
        bigMapRightOffsetX = updated.bigMapRightOffsetX;
        bigMapRightOffsetY = updated.bigMapRightOffsetY;
        modConfigLayout = updated.modConfigLayout;
        helperLeftX = updated.helperLeftX;
        helperRightMargin = updated.helperRightMargin;
        helperStartY = updated.helperStartY;
        helperRowSpacing = updated.helperRowSpacing;
        modloaderPromptRight = updated.modloaderPromptRight;
        helpScale = updated.helpScale;

        menuTabScaleEnabled = updated.menuTabScaleEnabled;
        menuTabHoverScaleX = updated.menuTabHoverScaleX;
        menuTabHoverScaleY = updated.menuTabHoverScaleY;
    }
    void Load(const std::string& filename) {
        path = filename;
        // SKYUI_CONTROLS_HELPER_STAGE1_V1; loaded once at startup.
        controlsHelperEnabled = GetPrivateProfileIntA("CONTROLS_HELPER", "enabled", 1, path.c_str()) != 0;
        auto readControlsFloat = [&](const char* key, float fallback) {
            char value[64] = {};
            GetPrivateProfileStringA("CONTROLS_HELPER", key, "", value, sizeof(value), path.c_str());
            if (!value[0]) return fallback;
            char* end = nullptr;
            float result = std::strtof(value, &end);
            return end == value || !std::isfinite(result) ? fallback : std::clamp(result, -300.0f, 300.0f);
        };
        controlsHelperLeftOffsetX = readControlsFloat("left_offset_x", 0.0f);
        controlsHelperLeftOffsetY = readControlsFloat("left_offset_y", 0.0f);
        controlsHelperRightOffsetX = readControlsFloat("right_offset_x", 0.0f);
        controlsHelperRightOffsetY = readControlsFloat("right_offset_y", 0.0f);
        controlsHelperRowSpacing = std::clamp(readControlsFloat("row_spacing", 17.0f), 5.0f, 60.0f);
        // SKYUI_GALLERY_STATUS_LEFT_V36 (startup-only)
        char galleryStatusText[64] = {};
        GetPrivateProfileStringA("GALLERY", "status_offset_x", "0", galleryStatusText,
            sizeof(galleryStatusText), path.c_str());
        galleryStatusOffsetX = Number(galleryStatusText, 0.0f, -500.0f, 500.0f);
        GetPrivateProfileStringA("GALLERY", "status_offset_y", "0", galleryStatusText,
            sizeof(galleryStatusText), path.c_str());
        galleryStatusOffsetY = Number(galleryStatusText, 0.0f, -500.0f, 500.0f);
        // SKYUI_GALLERY_HELPER_CONFIG_V35 (read on startup only)
        galleryHelperEnabled = GetPrivateProfileIntA("GALLERY_HELPER", "enabled", 1, path.c_str()) != 0;
        char galleryHelperValue[64] = {};
        GetPrivateProfileStringA("GALLERY_HELPER", "offset_x", "0", galleryHelperValue, sizeof(galleryHelperValue), path.c_str());
        galleryHelperOffsetX = Number(galleryHelperValue, 0.0f, -500.0f, 500.0f);
        GetPrivateProfileStringA("GALLERY_HELPER", "offset_y", "0", galleryHelperValue, sizeof(galleryHelperValue), path.c_str());
        galleryHelperOffsetY = Number(galleryHelperValue, 0.0f, -500.0f, 500.0f);
        // Read Gallery display mode once at startup.
        tileGallery = GetPrivateProfileIntA(
            "GALLERY", "tile_gallery", 1, path.c_str()) != 0;
        enabled = GetPrivateProfileIntA("MAIN", "bEnable", 1, path.c_str()) != 0;
        displayAspect = GetPrivateProfileIntA("UI", "bForceFixedAspectRatio", 1, path.c_str()) != 0;
        showGInputHint = GetPrivateProfileIntA("UI", "bShowGInputHint", 1, path.c_str()) != 0;
        reduceMotion = GetPrivateProfileIntA("UI", "bReduceMotion", 0, path.c_str()) != 0;
        ps2TripSkip = GetPrivateProfileIntA("HUD", "bPS2TripSkip", 1, path.c_str()) != 0;
        // SKYUI_MAP_BORDER_INI_LOADING
        // SKYUI_MAP_BORDER_OVERRIDE_TOGGLE_V3
        // Disabled by default: preserve native map border behavior.
        mapBorderEnabled =
            GetPrivateProfileIntA("MAP", "enabled", 0, path.c_str()) != 0;
        // SKYUI_MAP_LEGEND_FIX_INI_V1
        // Independent of the map border override.
        // Default enabled to preserve SkyUI's improved legend.
        mapLegendFix =
            GetPrivateProfileIntA(
                "MAP", "map_legend_fix", 1, path.c_str()) != 0;
        mapRemoveBorder =
            GetPrivateProfileIntA("MAP", "remove_border", 1, path.c_str()) != 0;

        mapBorderR = std::clamp(int(GetPrivateProfileIntA(
            "MAP", "border_color_r", 0, path.c_str())), 0, 255);
        mapBorderG = std::clamp(int(GetPrivateProfileIntA(
            "MAP", "border_color_g", 0, path.c_str())), 0, 255);
        mapBorderB = std::clamp(int(GetPrivateProfileIntA(
            "MAP", "border_color_b", 0, path.c_str())), 0, 255);
        mapBorderA = std::clamp(int(GetPrivateProfileIntA(
            "MAP", "border_color_a", 255, path.c_str())), 0, 255);
        ReloadLayoutOnly();
        promptMode = std::clamp(int(GetPrivateProfileIntA("UI", "iPromptMode", 0, path.c_str())), 0, 2);
        char text[64];
        GetPrivateProfileStringA("UI", "fMenuAspectRatio", "0", text, sizeof(text), path.c_str());
        aspectOverride = Number(text, 0.0f, 0.0f, 4.0f);
        if (aspectOverride > 0) aspectOverride = std::max(aspectOverride, 1.0f);
        GetPrivateProfileStringA("UI", "fAnimationSpeed", "1", text, sizeof(text), path.c_str());
        animationSpeed = Number(text, 1.0f, 0.25f, 4.0f);
        GetPrivateProfileStringA("UI", "fTabTextScale", "1.0", text, sizeof(text), path.c_str());
        tabScale = ScaleValue(text);
    }
};
inline SkyMenuOptions skyMenuOptions;
