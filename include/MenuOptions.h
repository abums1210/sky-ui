#pragma once
#include "Settings.h"
#include <string>

struct HeaderLayout {
    float positionX;
    float positionY;
    float scaleX;
    float scaleY;
    bool outlineEnabled;
    float outlineThickness;
    float letterSpacing;
    float wordSpacing;
};

struct HelperPromptLayout {
    float offsetX;
    float offsetY;
    float spriteScaleX;
    float spriteScaleY;
    float spriteOffsetX;
    float spriteOffsetY;
    float spriteGap;
    float spriteTextGap;
    float textScaleX;
    float textScaleY;
};

struct SkyMenuOptions {
    using HeaderLayout = ::HeaderLayout;
    using HelperPromptLayout = ::HelperPromptLayout;

    bool controlsHelperEnabled;
    float controlsHelperLeftOffsetX;
    float controlsHelperLeftOffsetY;
    float controlsHelperRightOffsetX;
    float controlsHelperRightOffsetY;
    float controlsHelperRowSpacing;

    float galleryStatusOffsetX;
    float galleryStatusOffsetY;
    bool galleryHelperEnabled;
    float galleryHelperOffsetX;
    float galleryHelperOffsetY;
    bool tileGallery;

    HelperPromptLayout bigMapHelperLayout;
    float bigMapLeftX;
    float bigMapMiddleX;
    float bigMapRightMargin;
    float bigMapStartY;
    float bigMapRowSpacing;
    float bigMapLeftOffsetX;
    float bigMapLeftOffsetY;
    float bigMapMiddleOffsetX;
    float bigMapMiddleOffsetY;
    float bigMapRightOffsetX;
    float bigMapRightOffsetY;

    HeaderLayout headerLayout;
    HeaderLayout modloaderHeaderLayout;
    HelperPromptLayout helperLayout;
    HelperPromptLayout modConfigLayout;

    float helperLeftX;
    float helperRightMargin;
    float helperStartY;
    float helperRowSpacing;

    bool enabled;
    bool displayAspect;
    bool showGInputHint;
    bool ps2TripSkip;
    bool reduceMotion;

    bool mapBorderEnabled;
    bool mapLegendFix;
    bool mapRemoveBorder;
    int mapBorderR;
    int mapBorderG;
    int mapBorderB;
    int mapBorderA;
    bool modloaderPromptRight;
    int promptMode;
    float aspectOverride;
    float animationSpeed;
    float tabScale;

    bool menuTabScaleEnabled;
    float menuTabHoverScaleX;
    float menuTabHoverScaleY;
    float helpScale;
    std::string path;

    SkyMenuOptions();

    const HelperPromptLayout& PromptLayout(bool modConfig) const;
    float LayoutFloat(const char* section, const char* key, float fallback, float low, float high) const;
    void LoadHeaderLayout(const char* section, HeaderLayout& layout);
    void LoadPromptLayout(const char* section, HelperPromptLayout& layout);
    static float Number(const char* text, float fallback, float low, float high);
    static float ScaleValue(const char* text);
    bool ControllerPrompts(bool active) const;
    float Aspect(float width, float height, float game) const;
    float Blend(unsigned elapsed, float rate = 0.02f) const;
    void ReloadLayoutOnly();
    void Load(const std::string& filename);
    void SyncFromSettings();
};

extern SkyMenuOptions skyMenuOptions;
