#pragma once
#include <plugin.h>
#include <string>
#include <cstdint>

struct SettingsMain {
    bool enabled;
};

struct SettingsHeaderLayout {
    CVector2D position;
    CVector2D scale;
    bool outlineEnabled;
    float outlineThickness;
    float letterSpacing;
    float wordSpacing;
};

struct SettingsTabLayout {
    bool originalTab;
    bool hoverScaleEnabled;
    CVector2D hoverScale;
    float spacing;
    float row1Y;
    float initialRow1Y;
    float row2Y;
    float maxRowWidth;
    float tracking;
    CVector2D scale;
    CRGBA normalColor;
    CRGBA selectedColor;
    CRGBA hoverColor;
};

struct SettingsHelperPromptLayout {
    CVector2D offset;
    CVector2D spriteScale;
    CVector2D spriteOffset;
    float spriteGap;
    float spriteTextGap;
    CVector2D textScale;
    float columnWidth;
    bool promptRight;
};

struct SettingsControllerScreenLayout {
    CVector2D diagramPos;
    CVector2D diagramHalfSize;
    CVector2D hintPos;
    CVector2D hintScale;
    CVector2D labelColumnX;
#ifndef GTASA
    CVector2D shoulderLabelOffset;
    CVector2D centerLabelOffset;
    CVector2D camLabelOffset;
    CVector2D pauseLabelOffset;
    CVector2D jumpLabelOffset;
    CVector2D brakeLabelOffset;
    CVector2D hornLabelOffset;
#endif
};

struct SettingsStatsLayout {
    float rowSpacing;
    float crimRaY;
    float marginX;
    float scale;
};

struct SettingsRadioLayout {
    CVector2D startPos;
    float iconSize;
    float iconGap;
};

struct SettingsSkinsLayout {
    CVector2D listPos;
    float listWidth;
    float rowHeight;
    CVector2D headerScale;
    CVector2D itemScale;
    float previewOffsetX;
    float previewWidth;
    float previewBottomMargin;
};

struct SettingsLoadingScreenLayout {
    CVector2D logoPos;
    CVector2D logoSize;
    CVector2D barPos;
    CVector2D barSize;
    CRGBA barFillColor;
    CRGBA barBgColor;
};

struct SettingsUI {
    int promptMode; // 0 automatic, 1 keyboard/mouse, 2 controller
    float tabScale;
    float helpScale;
    bool displayAspect;
    float aspectOverride;
    bool showGInputHint;
    bool reduceMotion;
    float animationSpeed;
    bool ps2TripSkip;
};

struct SettingsMap {
    bool borderEnabled;
    bool legendFix;
    bool removeBorder;
    CRGBA borderColor;

    bool dragEnabled;
    float dragScale;

    bool zoomEnabled;
    float zoomMax;
    float zoomMin;
    bool zoomOwnInput;
    float zoomStep;
    bool zoomToCursor;
    bool zoomDebug;
    bool zoomWatch;
    bool zoomWatchReads;
    bool zoomDumpCode;
    int zoomUnhookWsf;
    bool lockPosition;
    bool zoomSmooth;
    float zoomSmoothSpeed;
    float zoomPadSpeed;
    float padScrollSpeed;
    float padScrollRefZoom;
    float padScrollGlide;
    bool edgeStop;
    float edgeMargin;
    bool gridSnap;
    float gridThickness;
    bool gridFollowCursor;
};

struct SettingsController {
    int32_t configSetup;
    bool displayOnFootInCar;
    bool vibration;
    bool playStationButtons;
    bool leftStickNavigationInMenu;
    int deadZoneThreshold;

    bool helperEnabled;
    CVector2D helperLeftOffset;
    CVector2D helperRightOffset;
    float helperRowSpacing;
};

struct SettingsGallery {
    bool tileGallery;
    CVector2D statusOffset;
    bool helperEnabled;
    CVector2D helperOffset;

    CVector2D savePhotoQuestionOffset;
    CVector2D savePhotoYesOffset;
    CVector2D savePhotoNoOffset;
    float savePhotoHelperSpreadX;

    CVector2D fullView2LeftOffset;
    CVector2D fullView2CenterOffset;
    CVector2D fullView2RightOffset;
    float fullView2RowSpacing;

    CVector2D deleteCursorOffset;
    CVector2D deleteCursorSize;

    CVector2D topStatusOffset;
    CVector2D topSaveOffset;
    CVector2D topTextScale;
    CRGBA topTextColor;
    bool showSaveHelper;
    bool showStatus;

    CVector2D gridTileSize;
    CVector2D gridStep;
    float gridStartY;

    CVector2D fullView1CenterOffset;
    float fullView1MaxWidth;
    float fullView1TopLimit;
    float fullView1BottomLimit;
    CVector2D fullView1CounterOffset;

    CVector2D saveSuccessTitlePos;
    CVector2D saveSuccessMsgPos;
    float saveSuccessOkY;
    CVector2D saveSuccessArrowOffset;
    CVector2D saveSuccessHelperPos;
};

#ifdef GTAVC
struct SettingsTrapezoidLayout {
    CVector2D topLeft;
    CVector2D topRight;
    CVector2D bottomLeft;
    CVector2D bottomRight;
    float borderScale;
    CRGBA fillColor;
};
#endif

struct SettingsMenuHooksLayout {
#if defined(GTA3)
    float marginX;
    CVector2D actionPos;
    CVector2D briefsOffset;
    float crimRateY;
    float rateGapX;
    float statOffsetY;
    CVector2D redefineRectMargin;
    float redefineRectBottomMargin;
#elif defined(GTAVC)
    CVector2D headerPos;
    CVector2D headerShadowPos;
    CVector2D headerScale;
    CVector2D actionPos;
    float actionWrapMargin;
    float rightStringMargin;
    float statMarginX;
    CVector2D statScale;
    float briefsX;
    float briefsWrapMargin;
#else
    float controlsRowPaddingY;
    CVector2D controlsRowLabelScale;
    float dialogOkHalfWidth;
    CVector2D dialogOkYRange;
    float footerGuardY;
    CVector2D saveTabHitMargin;
    CVector2D saveFooterYRange;
#endif
};

class Settings {
public:
    static std::string iniPath;
    static SettingsMain main;
    static SettingsUI ui;
    static SettingsMap map;
    static SettingsController controller;
    static SettingsGallery gallery;

    static SettingsHeaderLayout headerLayout;
    static SettingsHeaderLayout modloaderHeaderLayout;
    static SettingsTabLayout tabLayout;
    static SettingsHelperPromptLayout helperLayout;
    static SettingsHelperPromptLayout modloaderHelperLayout;
    static SettingsHelperPromptLayout bigMapHelperLayout;
    static SettingsControllerScreenLayout controllerScreenLayout;
    static SettingsStatsLayout statsLayout;
    static SettingsRadioLayout radioLayout;
    static SettingsSkinsLayout skinsLayout;
    static SettingsLoadingScreenLayout loadingScreenLayout;
#ifdef GTAVC
    static SettingsTrapezoidLayout trapezoidLayout;
#endif
    static SettingsMenuHooksLayout menuHooksLayout;

    static float helperLeftX;
    static float helperRightMargin;
    static float helperStartY;
    static float helperRowSpacing;
    static float bigMapLeftX;
    static float bigMapMiddleX;
    static float bigMapRightMargin;
    static float bigMapStartY;
    static float bigMapRowSpacing;
    static CVector2D bigMapLeftOffset;
    static CVector2D bigMapMiddleOffset;
    static CVector2D bigMapRightOffset;

    static const SettingsHelperPromptLayout& PromptLayout(bool modConfig);
    static bool ControllerPrompts(bool active);
    static float Aspect(float width, float height, float game);
    static float Blend(unsigned elapsed, float rate = 0.02f);

    static void InitDefaults();
    static void GenerateDefault();
    static void Write();
    static void Load(const std::string& path);
    static void ReloadLayoutOnly();
    static void ReloadGalleryAndMap();
    static void LoadControllerProfile(int maxConfigSetup);
    static void SaveControllerProfile();
    static bool WriteUIOption(const char* key, const char* valueText);

    // Legacy entry point kept for compatibility
    void Read();
};
