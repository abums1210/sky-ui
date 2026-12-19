#pragma once
#include "BuildConfig.h"
#include "plugin.h"
#include "TextLoader.h"
#include "CMenuManager.h"
#include "CSprite2d.h"
#include "Settings.h"
#include "ImgLoader.h"
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

enum eHelpAlign {
    HELP_ALIGN_LEFT,
    HELP_ALIGN_MIDDLE,
    HELP_ALIGN_RIGHT
};

enum eHelpPageId {
    HELP_PAGE_TAB_BAR = -100,
    HELP_PAGE_GALLERY_TILED = -101,
    HELP_PAGE_GALLERY_FULLVIEW1 = -102,
    HELP_PAGE_GALLERY_FULLVIEW2 = -103,
    HELP_PAGE_GALLERY_DELETE = -104,
    HELP_PAGE_CAMERA_PREVIEW = -105,
    HELP_PAGE_NATIVE_DELETE = -106,
    HELP_PAGE_CAMERA_SUCCESS = -107
};

enum ePromptDevice {
    PROMPT_KEYBOARD,
    PROMPT_CONTROLLER
};

struct HelpPromptItem {
    eHelpAlign align = HELP_ALIGN_LEFT;
    int32_t pcBtn = -1;
    int32_t ctrBtn = -1;
    std::string desc;
    std::string inputKey;
};

struct PromptSpriteDef {
    const char* key;
    int32_t sprites[4];
    int32_t count;
    bool useGxtLabel;
};

class HelpPrompts {
public:
    using ePcButtonSprite = ImgLoader::ePcButtonSprite;
    using eControllerButtonSprite = ImgLoader::eControllerButtonSprite;
    using enum ImgLoader::ePcButtonSprite;
    using enum ImgLoader::eControllerButtonSprite;

    static inline std::unordered_map<int32_t, std::vector<HelpPromptItem>> pagePrompts = {};

    static inline bool controllerPlayStationButtons = false;

    static constexpr float SKY_HELPER_SPRITE_SIZE = 16.4f;
    static constexpr float SKY_HELPER_SPRITE_GAP = 2.0f;
    static constexpr float SKY_HELPER_TEXT_GAP = 2.0f;
    static constexpr float SKY_HELPER_LABEL_LEAD_SPACES = 1.0f;
    static constexpr float SKY_HELPER_LABEL_SPACE_FALLBACK = 4.0f;

    static void ClearHelpPrompts(int32_t pageId);
    static void AddHelpPrompts(int32_t pageId, eHelpAlign align, int32_t pcBtn, int32_t ctrBtn, const char* desc, const char* inputKey = nullptr);
    static void AddHelpPrompts(int32_t pageId, eHelpAlign align, int32_t buttonCode, const char* desc);
    static void AddHelpPrompts(int32_t pageId, eHelpAlign align, const char* key, const char* inputKey = nullptr);
    static void DisplayHelpPrompts(CMenuManager* _this);
#if defined(GTAVC)
    static void DrawTrapezoid();
#endif
    static float VisibleTextGap();
    static int32_t GetLiveControllerLayout();
    static const plugin::char_t* GetHelpPrompt(const std::string& key);
    static const plugin::char_t* GetHelperText(const std::string& key);
    static void DrawHelperSprite(CSprite2d& sprite, float x, float y, float width, float height, const SettingsHelperPromptLayout& layout);
    static bool ShouldDrawControllerPrompt(const std::string& key, bool controllerMode);
    static bool DrawButtonPrompts(ePromptDevice device, const std::string& key, float anchorX, float y, bool orientRight, bool drawLabel = true);
};
