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

struct SettingsHelperPromptLayout {
    CVector2D offset;
    CVector2D spriteScale;
    CVector2D spriteOffset;
    float spriteGap;
    float spriteTextGap;
    CVector2D textScale;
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
    bool menuTabScaleEnabled;
    CVector2D menuTabHoverScale;
    bool ogTab;
    bool modloaderPromptRight;
};

struct SettingsHud {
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
};

class Settings {
public:
    static std::string iniPath;
    static SettingsMain main;
    static SettingsUI ui;
    static SettingsHud hud;
    static SettingsMap map;
    static SettingsController controller;
    static SettingsGallery gallery;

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
