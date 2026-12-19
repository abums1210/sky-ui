#include "HelpPrompts.h"
#include "SkyUI.h"

using enum ImgLoader::ePcButtonSprite;
using enum ImgLoader::eControllerButtonSprite;

#ifdef GTASA
static void StripGxtTokens(const char* text, std::string& out) {
    size_t pos = 0, close = 0;

    out = text ? text : "";
    for (pos = 0; pos < out.size();) {
        if (out[pos] == '~') {
            close = out.find('~', pos + 1);
            if (close != std::string::npos) {
                out.erase(pos, close - pos + 1);
                continue;
            }
        }
        ++pos;
    }
}
#else
static void StripInputPrefix(const wchar_t* text, std::wstring& out) {
    size_t pos = 0;

    out = text ? text : L"";
    pos = out.find(L" - ");
    if (pos != std::wstring::npos) {
        out.erase(0, pos + 3);
    } else {
        pos = out.find(L": ");
        if (pos != std::wstring::npos) {
            out.erase(0, pos + 2);
        } else {
            pos = out.find(L'-');
            if (pos != std::wstring::npos && pos <= 4) {
                out.erase(0, pos + 1);
            }
        }
    }

    while (!out.empty() && out.front() == L' ') {
        out.erase(out.begin());
    }
}
#endif

static float TextStartGap(const SettingsHelperPromptLayout& layout) {
    return HelpPrompts::VisibleTextGap() + 2.0f + ScaleX(layout.spriteOffset.x);
}

static float LabelLeadPad(const plugin::char_t* label) {
    float space = 0.0f;

    if (!label || *label == ' ') return 0.0f;
#ifdef GTASA
    space = CFont::GetStringWidth(" ", true);
#else
    space = CFont::GetStringWidth(L" ", true);
#endif
    if (space < 0.5f) space = ScaleX(HelpPrompts::SKY_HELPER_LABEL_SPACE_FALLBACK);
    return space * HelpPrompts::SKY_HELPER_LABEL_LEAD_SPACES;
}

static bool UseVerticalMoveHelper() {
    if (SkyUI::currentInput != SkyUI::INPUT_STANDARD)
        return false;
#ifdef GTASA
    if (NativePages::IsDeletePage(&FrontEndMenuManager)) return true;

    switch (FrontEndMenuManager.m_nCurrentMenuPage) {
        case MENUPAGE_NEW_GAME:
        case MENUPAGE_EXIT:
        case MENUPAGE_BRIEFS:
        case MENUPAGE_CHOOSE_LOAD_SLOT:
        case MENUPAGE_CHOOSE_DELETE_SLOT:
        case MENUPAGE_CHOOSE_SAVE_SLOT:
        case MENUPAGE_CONTROLLER_PC:
        case MENUPAGE_REDEFINE_CONTROLS:
        case MENUPAGE_KEYBOARD_CONTROLS:
            return true;
        default:
            return false;
    }
#else
    return false;
#endif
}

static bool ApplyGallerySaveOverride(const std::string& key, float& anchorX, float& y, bool& orientRight) {
#ifdef GTASA
    if (key == "FE_HLPW" &&
        FrontEndMenuManager.m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY &&
        Settings::gallery.tileGallery && !Gallery::galleryFullView) {
        return false;
    }

    if (key == "FE_HLPW" &&
        FrontEndMenuManager.m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY &&
        SkyUI::currentInput == SkyUI::INPUT_STANDARD &&
        (!Settings::gallery.tileGallery || Gallery::galleryFullView)) {
        anchorX = std::max(ScaleX(20.0f), SCREEN_WIDTH * 0.5f - ScaleX(262.0f));
        anchorX += ScaleX(Gallery::galleryTopSave.x);
        y = ScaleY(100.0f + Gallery::galleryTopSave.y);
        orientRight = false;
    }
#else
    (void)key;
    (void)anchorX;
    (void)y;
    (void)orientRight;
#endif
    return true;
}

static bool RenderPromptRow(
    const std::string& key,
    const plugin::char_t* label,
    CSprite2d* spriteBank,
    int32_t maxBankCount,
    const int32_t* spriteIndices,
    CSprite2d* standaloneSprite,
    int32_t spriteCount,
    bool extraDirectionalGap,
    float anchorX,
    float y,
    bool orientRight,
    bool drawLabel
) {
    bool mapUiProportional = false, mapScrollHelp = false, galleryTopSaveLabel = false;
    float iconWidth = 0.0f, iconHeight = 0.0f, iconGap = 0.0f, textGap = 0.0f;
    float labelWidth = 0.0f, iconsWidth = 0.0f, totalWidth = 0.0f, drawX = 0.0f, iconY = 0.0f;
    int32_t n = 0, spriteIdx = 0;
    const SettingsHelperPromptLayout* promptLayout = nullptr;

    if ((!spriteIndices && !standaloneSprite) || spriteCount <= 0 || (drawLabel && !label))
        return false;

#ifdef GTASA
    mapUiProportional =
        (FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP && SkyUI::currentInput == SkyUI::INPUT_STANDARD);
    promptLayout = mapUiProportional
        ? &Settings::bigMapHelperLayout
        : &Settings::PromptLayout(key == "SK_MODL");
    iconWidth = ScaleY(HelpPrompts::SKY_HELPER_SPRITE_SIZE) * promptLayout->spriteScale.x;
    iconHeight = ScaleY(HelpPrompts::SKY_HELPER_SPRITE_SIZE) * promptLayout->spriteScale.y;
    mapScrollHelp =
        FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP &&
        (key == "FE_HLPO" || key == "FE_HLPF");
    iconGap = mapUiProportional
        ? ScaleY(promptLayout->spriteGap + ((mapScrollHelp || extraDirectionalGap) ? 2.0f : 0.0f))
        : ScaleX(promptLayout->spriteGap + ((mapScrollHelp || extraDirectionalGap) ? 2.0f : 0.0f));
    textGap = TextStartGap(*promptLayout);

    CFont::SetScaleForCurrentlanguage(
        mapUiProportional ? ScaleY(promptLayout->textScale.x * Settings::ui.helpScale)
                          : ScaleX(promptLayout->textScale.x * Settings::ui.helpScale),
        ScaleY(promptLayout->textScale.y * Settings::ui.helpScale));

    galleryTopSaveLabel =
        key == "FE_HLPW" &&
        FrontEndMenuManager.m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY;
    if (galleryTopSaveLabel) {
        CFont::SetFontStyle(FONT_MENU);
        CFont::SetScaleForCurrentlanguage(
            ScaleX(Gallery::galleryTopTextScale.x),
            ScaleY(Gallery::galleryTopTextScale.y));
    }

    CFont::SetColor(galleryTopSaveLabel
        ? CRGBA(Gallery::galleryTopTextColor.r, Gallery::galleryTopTextColor.g, Gallery::galleryTopTextColor.b, SkyUI::GetAlpha(255))
        : CRGBA(150, 150, 150, SkyUI::GetAlpha(255)));

    textGap += LabelLeadPad(label);
    labelWidth = drawLabel ? CFont::GetStringWidth(label, true) : 0.0f;
    iconY = y + ScaleY(1.5f);
#else
    (void)mapUiProportional;
    (void)mapScrollHelp;
    (void)galleryTopSaveLabel;
    (void)extraDirectionalGap;
    promptLayout = &Settings::PromptLayout(false);
    iconWidth = ScaleY(12.0f * Settings::ui.helpScale) * promptLayout->spriteScale.x;
    iconHeight = ScaleY(12.0f * Settings::ui.helpScale) * promptLayout->spriteScale.y;
    iconGap = ScaleX(promptLayout->spriteGap);
    textGap = drawLabel ? (ScaleX(promptLayout->spriteTextGap) + LabelLeadPad(label)) : 0.0f;
    labelWidth = drawLabel ? CFont::GetStringWidth(label, true) : 0.0f;
    iconY = y + ScaleY(promptLayout->spriteOffset.y);
#endif

    iconsWidth = (iconWidth * static_cast<float>(spriteCount)) +
                 (iconGap * static_cast<float>(spriteCount > 0 ? spriteCount - 1 : 0));
    totalWidth = iconsWidth + (drawLabel ? (textGap + labelWidth) : 0.0f);
    drawX = orientRight ? (anchorX - totalWidth) : anchorX;

    for (n = 0; n < spriteCount; ++n) {
        if (standaloneSprite) {
            HelpPrompts::DrawHelperSprite(*standaloneSprite, drawX, iconY, iconWidth, iconHeight, *promptLayout);
        } else {
            spriteIdx = spriteIndices[n];
            if (!spriteBank || spriteIdx < 0 || spriteIdx >= maxBankCount)
                return false;
            HelpPrompts::DrawHelperSprite(spriteBank[spriteIdx], drawX, iconY, iconWidth, iconHeight, *promptLayout);
        }
        drawX += iconWidth;
        if (n + 1 < spriteCount)
            drawX += iconGap;
    }

    if (drawLabel) {
        drawX += textGap;
#ifdef GTASA
        if (galleryTopSaveLabel) {
            CFont::SetEdge(0);
            CFont::SetDropShadowPosition(0);
        }
        CFont::PrintString(drawX, y, label);
        if (galleryTopSaveLabel)
            CFont::SetDropShadowPosition(1);
#else
        CFont::PrintString(drawX, y, label);
#endif
    }

    return true;
}

static const PromptSpriteDef* FindPromptDef(
    const PromptSpriteDef* table,
    size_t count,
    const std::string& key
) {
    size_t i = 0;

    for (i = 0; i < count; ++i) {
        if (key == table[i].key)
            return &table[i];
    }

    return nullptr;
}

void HelpPrompts::ClearHelpPrompts(int32_t pageId) {
        pagePrompts[pageId].clear();
    }

void HelpPrompts::AddHelpPrompts(int32_t pageId, eHelpAlign align, int32_t pcBtn, int32_t ctrBtn, const char* desc, const char* inputKey) {
        HelpPromptItem item = {};

        item.align = align;
        item.pcBtn = pcBtn;
        item.ctrBtn = ctrBtn;
        item.desc = desc ? desc : "";
        item.inputKey = inputKey ? inputKey : "";
        pagePrompts[pageId].push_back(std::move(item));
    }

void HelpPrompts::AddHelpPrompts(int32_t pageId, eHelpAlign align, int32_t buttonCode, const char* desc) {
        AddHelpPrompts(pageId, align, buttonCode, buttonCode, desc, nullptr);
    }

void HelpPrompts::AddHelpPrompts(int32_t pageId, eHelpAlign align, const char* key, const char* inputKey) {
        AddHelpPrompts(pageId, align, -1, -1, key, inputKey);
    }

static int32_t ResolveHelpPageId(CMenuManager* _this) {
#if defined(GTASA)
        if (_this->m_nCurrentMenuPage == SkyUI::MENUPAGE_MODLOADER)
            return SkyUI::MENUPAGE_MODLOADER;
        if (NativePages::IsCameraSuccessPage(_this) || NativePages::IsPhotoRemovedPage(_this))
            return HELP_PAGE_CAMERA_SUCCESS;
        if (NativePages::IsDeletePage(_this))
            return HELP_PAGE_NATIVE_DELETE;
        if (SkyUI::currentInput == SkyUI::INPUT_TAB)
            return HELP_PAGE_TAB_BAR;
        if (_this->m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY) {
            if (Gallery::cameraPreviewActive && !Gallery::galleryDeleteConfirmActive)
                return HELP_PAGE_CAMERA_PREVIEW;
            if (Gallery::galleryDeleteConfirmActive)
                return HELP_PAGE_GALLERY_DELETE;
            if (Gallery::galleryFullView2)
                return HELP_PAGE_GALLERY_FULLVIEW2;
            if (Gallery::galleryFullView)
                return HELP_PAGE_GALLERY_FULLVIEW1;
            return HELP_PAGE_GALLERY_TILED;
        }
        return _this->m_nCurrentMenuPage;
#else
        if (SkyUI::currentInput == SkyUI::INPUT_TAB)
            return HELP_PAGE_TAB_BAR;
        return static_cast<int32_t>(SkyUI::currentTab);
#endif
    }

static void SyncPagePrompts(CMenuManager* _this, int32_t pageId) {
        HelpPrompts::ClearHelpPrompts(pageId);

#if defined(GTA3)
        if (pageId == HELP_PAGE_TAB_BAR) {
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEDS_SE");
            if (!_this->m_bGameNotLoaded) {
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEDS_BA");
#if !SKYUI_IS_LCS
                if (Input::HasPadInHands())
                    HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEDS_ST");
#endif
            }
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "FEDS_AM");
            return;
        }

        switch (SkyUI::currentTab) {
        case SkyUI::TAB_STA:
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEDS_BA");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "FEDSSC1");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "FEDSSC2");
            break;
        case SkyUI::TAB_BRI:
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEDS_ST");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "FEDS_AM");
            break;
        case SkyUI::TAB_MAP:
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEDS_BA");
#if SKYUI_IS_LCS
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "FE_HLPA");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "FE_HLPB");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "FE_HLPC");
#else
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPG");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "FE_HLPA");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "FE_HLPB");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "FE_HLPC");
#endif
            break;
        default:
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEDS_SE");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEDS_BA");
#if !SKYUI_IS_LCS
            if (Input::HasPadInHands() && !_this->m_bGameNotLoaded)
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEDS_ST");
#endif
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "FEDSAS4");
            break;
        }
#elif defined(GTAVC)
        const bool classicControls = SkyUI::prefsConfigSetup != PAD_IV_CONTROLS_MODE;
        const char* backInputKey = classicControls ? "FEI_BTT" : "FEI_BTC";

        if (pageId != HELP_PAGE_TAB_BAR && SkyUI::currentTab == SkyUI::TAB_STA) {
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEI_SEL", "FEI_BTX");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEI_BAC", backInputKey);
            if (Input::HasPadInHands())
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEI_RES", "FEI_STA");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEI_SCR", "FEI_BTU");
        } else if (pageId != HELP_PAGE_TAB_BAR && SkyUI::currentTab == SkyUI::TAB_MAP) {
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEI_SEL", "FEI_BTX");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEI_BAC", backInputKey);
            if (Input::HasPadInHands())
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEI_RES", "FEI_STA");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEI_SCR", "FEI_BTD");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEI_ZOO", "FEI_R1B");
        } else {
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEI_SEL", "FEI_BTX");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEI_BAC", backInputKey);
            if (Input::HasPadInHands())
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEI_RES", "FEI_STA");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEI_NAV", "FEI_BTD");
        }
#elif defined(GTASA)
        if (pageId == SkyUI::MENUPAGE_MODLOADER) {
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEDS_SE");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEDS_BA");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "FE_HLPG");
            return;
        }
        if (pageId == HELP_PAGE_CAMERA_SUCCESS) {
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPH");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPE");
            return;
        }
        if (pageId == HELP_PAGE_NATIVE_DELETE) {
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPH");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPE");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "FE_HLPG");
            return;
        }
        if (pageId == HELP_PAGE_TAB_BAR) {
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPH");
            if (!_this->m_bGameNotLoaded || Gallery::cameraPreviewActive)
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPE");
            if (SkyUI::modLoader && _this->m_nCurrentMenuPage == MENUPAGE_NEW_GAME)
                HelpPrompts::AddHelpPrompts(pageId, Settings::modloaderHelperLayout.promptRight ? HELP_ALIGN_RIGHT : HELP_ALIGN_LEFT, "SK_MODL");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "FE_HLPG");
            return;
        }
        if (_this->m_nCurrentMenuPage == MENUPAGE_MAP) {
            if (_this->n_nMenuSystemPanelId == -99) {
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPA");
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPE");
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "FE_HLPB");
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "FE_HLPC");
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "FE_HLPO");
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "FE_HLPT");
            } else {
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPH");
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPE");
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "FE_HLPI");
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "FE_HLPT");
            }
            return;
        }
        if (pageId == HELP_PAGE_CAMERA_PREVIEW) {
            return;
        }
        if (_this->m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY) {
            if (Gallery::galleryDeleteConfirmActive) {
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPH");
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPE");
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "SK_GUD");
            } else if (Gallery::galleryFullView2) {
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "SK_GDEL");
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPE");
                if (Gallery::numGalleryPhotos > 1) {
                    HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "SK_GSKB");
                    HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_MIDDLE, "SK_GSKF");
                    HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "SK_GSCR");
                }
            } else if (Gallery::numGalleryPhotos > 0) {
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPH");
                HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FE_HLPE");
                if (!Gallery::galleryFullView)
                    HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "SK_GDEL");
                if (Gallery::numGalleryPhotos > 1)
                    HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, Gallery::galleryFullView ? "FE_HLPI" : "FE_HLPG");
                if (Settings::gallery.helperEnabled && Gallery::galleryShowSaveHelper &&
                    (!Settings::gallery.tileGallery || Gallery::galleryFullView))
                    HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "FE_HLPW");
            }
            return;
        }

        if (_this->m_nCurrentMenuPage == MENUPAGE_KEYBOARD_CONTROLS) {
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "FE_HLPG");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "FEDS_SE");
            HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "FEDS_BA");
            return;
        }

        // Standard SA menu pages (and ModLoader / options screens)
        HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEDS_SE");
        HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_LEFT, "FEDS_BA");
        HelpPrompts::AddHelpPrompts(pageId, HELP_ALIGN_RIGHT, "FE_HLPG");
#endif
    }

void HelpPrompts::DisplayHelpPrompts(CMenuManager* _this) {
        int32_t pageId = 0;
        const std::vector<HelpPromptItem>* items = nullptr;
        float spacing = 16.0f, rowStep = 16.0f, baselineY = 0.0f, startx = 0.0f, starty = 0.0f;
        size_t leftIdx = 0, midIdx = 0, rightIdx = 0, rowIdx = 0;
        size_t leftTotal = 0, midTotal = 0, rightTotal = 0;

        if (!_this) return;

        pageId = ResolveHelpPageId(_this);
        SyncPagePrompts(_this, pageId);
        items = &pagePrompts[pageId];
        if (items->empty()) {
#ifdef GTAVC
            DrawTrapezoid();
#endif
            return;
        }

        CFont::SetAlphaFade(255.0f);
#ifdef GTASA
        CFont::SetEdge(0);
#endif
#ifdef GTAVC
        DrawTrapezoid();
#endif
#if defined(GTA3) || defined(GTAVC)
        CFont::SetPropOn();
        CFont::SetBackgroundOff();
        CFont::SetCentreOff();
        CFont::SetRightJustifyOff();
        CFont::SetJustifyOff();
        CFont::SetSlant(0.0f);
#elif defined(GTASA)
        CFont::SetProportional(true);
        CFont::SetBackground(false, false);
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetJustify(false);
        CFont::SetSlant(0.0f);
#endif
        CFont::SetWrapx(SCREEN_WIDTH * 2);
        CFont::SetRightJustifyWrap(0.0f);
        CFont::SetDropShadowPosition(0);

#if defined(GTA3) && !SKYUI_IS_LCS
        CFont::SetScale(ScaleX(Settings::helperLayout.textScale.x * Settings::ui.helpScale), ScaleY(Settings::helperLayout.textScale.y * Settings::ui.helpScale));
        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));
        CFont::SetColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));
        CFont::SetFontStyle(0);
        startx = ScaleXKeepCentered(Settings::helperLeftX + SkyUI::GetMenuOffsetX());
        rowStep = Settings::helperRowSpacing;
        baselineY = Settings::helperStartY + rowStep * 2.0f;
        for (const auto& item : *items) {
            if (item.desc.empty()) continue;
            if (item.align == HELP_ALIGN_LEFT) ++leftTotal;
            else if (item.align == HELP_ALIGN_MIDDLE) ++midTotal;
            else ++rightTotal;
        }
#elif SKYUI_IS_LCS
        CFont::SetDropShadowPosition(0);
        CFont::SetScale(ScaleX(Settings::helperLayout.textScale.x * Settings::ui.helpScale), ScaleY(Settings::helperLayout.textScale.y * Settings::ui.helpScale));
        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha(255)));
        CFont::SetColor(CRGBA(255, 255, 255, SkyUI::GetAlpha(255)));
        CFont::SetFontStyle(0);
        startx = ScaleX(Settings::helperLeftX + SkyUI::GetMenuOffsetX());
        rowStep = Settings::helperRowSpacing;
        baselineY = Settings::helperStartY + rowStep;
        for (const auto& item : *items) {
            if (item.desc.empty()) continue;
            if (item.align == HELP_ALIGN_LEFT) ++leftTotal;
            else if (item.align == HELP_ALIGN_MIDDLE) ++midTotal;
            else ++rightTotal;
        }
#elif defined(GTAVC)
        CFont::SetScale(ScaleX(Settings::helperLayout.textScale.x * Settings::ui.helpScale), ScaleY(Settings::helperLayout.textScale.y * Settings::ui.helpScale));
        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha(255)));
        CFont::SetColor(CRGBA(0, 0, 0, SkyUI::GetAlpha(255)));
        CFont::SetFontStyle(1);
        startx = ScaleXKeepCentered(Settings::helperLeftX + SkyUI::GetMenuOffsetX());
        starty = ScaleY(Settings::helperStartY);
        spacing = Settings::helperRowSpacing;
        CFont::SetRightJustifyOn();
        if (items->size() >= 5)
            spacing = Settings::helperRowSpacing * 0.75f;
#elif defined(GTASA)
        CFont::SetDropShadowPosition(1);
        CFont::SetScale(ScaleY(0.35f * Settings::ui.helpScale), ScaleY(0.95f * Settings::ui.helpScale));
        CFont::SetScaleForCurrentlanguage(ScaleY(0.35f * Settings::ui.helpScale), ScaleY(0.95f * Settings::ui.helpScale));
        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha(255)));
        CFont::SetColor(CRGBA(150, 150, 150, SkyUI::GetAlpha(255)));
        CFont::SetFontStyle(FONT_MENU);
        spacing = Settings::helperRowSpacing;
        rowStep = spacing + 3.898f;
        baselineY = Settings::helperStartY + rowStep;
        for (const auto& item : *items) {
            if (item.desc.empty()) continue;
            if (item.desc == "SK_MODL" &&
                (SkyUI::currentTab != SkyUI::TAB_SAV ||
                 _this->m_nCurrentMenuPage != MENUPAGE_NEW_GAME)) {
                continue;
            }
            if (item.align == HELP_ALIGN_LEFT) ++leftTotal;
            else if (item.align == HELP_ALIGN_MIDDLE) ++midTotal;
            else ++rightTotal;
        }
#endif
        CFont::SetOrientation(ALIGN_LEFT);

#if defined(GTAVC)
        for (const auto& item : *items) {
            float y = 0.0f, columnWidth = 0.0f, naturalWidth = 0.0f, offset = 0.0f;
            const plugin::char_t* inputStr = nullptr;
            const plugin::char_t* descStr = nullptr;
            bool controllerMode = false, promptDrawn = false;

            if (rowIdx >= 5) break;
            y = starty + ScaleY(spacing) * static_cast<float>(rowIdx);

            if (!item.inputKey.empty()) {
                controllerMode = Input::ShowControllerPrompts();
                promptDrawn =
                    controllerMode
                        ? (ShouldDrawControllerPrompt(item.inputKey, true)
                            ? DrawButtonPrompts(PROMPT_CONTROLLER, item.inputKey, startx, y, true, false)
                            : false)
                        : DrawButtonPrompts(PROMPT_KEYBOARD, item.inputKey, startx, y, true, false);
                if (!promptDrawn) {
                    inputStr = HelpPrompts::GetHelpPrompt(item.inputKey);
                    CFont::SetScale(ScaleX(Settings::helperLayout.textScale.x * Settings::ui.helpScale), ScaleY(Settings::helperLayout.textScale.y * Settings::ui.helpScale));
                    columnWidth = ScaleX(Settings::helperRightMargin);
                    naturalWidth = CFont::GetStringWidth(inputStr, true);
                    if (naturalWidth > columnWidth)
                        CFont::SetScale(ScaleX(Settings::helperLayout.textScale.x * Settings::ui.helpScale) * columnWidth / naturalWidth, ScaleY(Settings::helperLayout.textScale.y * Settings::ui.helpScale));
                    offset = CFont::GetStringWidth(inputStr, true);
                    CFont::PrintString(startx - offset, y, inputStr);
                }
            }

            if (!item.desc.empty()) {
                descStr = HelpPrompts::GetHelpPrompt(item.desc);
                CFont::SetScale(ScaleX(Settings::helperLayout.textScale.x * Settings::ui.helpScale), ScaleY(Settings::helperLayout.textScale.y * Settings::ui.helpScale));
                columnWidth = ScaleX(62.0f);
                naturalWidth = CFont::GetStringWidth(descStr, true);
                if (naturalWidth > columnWidth)
                    CFont::SetScale(ScaleX(Settings::helperLayout.textScale.x * Settings::ui.helpScale) * columnWidth / naturalWidth, ScaleY(Settings::helperLayout.textScale.y * Settings::ui.helpScale));
                CFont::PrintString(startx + ScaleX(Settings::helperLayout.spriteTextGap), y, descStr);
            }

            ++rowIdx;
        }
#elif defined(GTA3)
        for (const auto& item : *items) {
            float x = startx, y = 0.0f, offset = 0.0f;
            bool orientRight = false, navigationHelper = false, controllerMode = false, promptDrawn = false;
            size_t rowFromBottom = 0;
            const plugin::char_t* str = nullptr;

            if (item.desc.empty()) continue;

            if (item.align == HELP_ALIGN_LEFT) {
                rowFromBottom = leftTotal - 1 - leftIdx++;
                x = startx;
                orientRight = false;
            } else if (item.align == HELP_ALIGN_MIDDLE) {
                rowFromBottom = midTotal - 1 - midIdx++;
#if SKYUI_IS_LCS
                x = (SCREEN_WIDTH / 2) - ScaleX(40.0f);
#else
                x = ScaleXKeepCentered(320.0f + SkyUI::GetMenuOffsetX()) - ScaleX(40.0f);
#endif
                orientRight = false;
            } else {
                rowFromBottom = rightTotal - 1 - rightIdx++;
#if SKYUI_IS_LCS
                x = SCREEN_WIDTH - ScaleX(Settings::helperRightMargin);
#else
                x = ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::helperRightMargin + SkyUI::GetMenuOffsetX());
#endif
                orientRight = true;
            }

            y = ScaleY(baselineY - rowStep * static_cast<float>(rowFromBottom));
            navigationHelper =
                item.desc == "FE_HLPG" ||
                item.desc == "FE_HLPA" ||
                item.desc == "FEDS_AM" ||
                item.desc == "FEDSSC1" ||
                item.desc == "FEDSSC2" ||
                item.desc == "FEDSAS4";
            controllerMode = navigationHelper
                ? Input::ShowControllerNavigationPrompts()
                : Input::ShowControllerPrompts();
            promptDrawn =
                controllerMode
                    ? (ShouldDrawControllerPrompt(item.desc, true)
                        ? DrawButtonPrompts(PROMPT_CONTROLLER, item.desc, x, y, orientRight, true)
                        : false)
                    : DrawButtonPrompts(PROMPT_KEYBOARD, item.desc, x, y, orientRight, true);
            if (!promptDrawn) {
                str = HelpPrompts::GetHelpPrompt(item.desc);
                if (orientRight)
                    offset = CFont::GetStringWidth(str, true);
                CFont::PrintString(x - offset, y, str);
            }
        }
#elif defined(GTASA)
        for (const auto& item : *items) {
            float x = 0.0f, y = 0.0f, offset = 0.0f;
            bool orientRight = false, navigationHelper = false, controllerMode = false, promptDrawn = false;
            size_t rowFromBottom = 0;
            float columnWidth = 0.0f, naturalWidth = 0.0f;
            const plugin::char_t* str = nullptr;

            if (item.desc.empty()) continue;

            // MOD CONFIG belongs exclusively to the GAME tab.
            if (item.desc == "SK_MODL" &&
                (SkyUI::currentTab != SkyUI::TAB_SAV ||
                 _this->m_nCurrentMenuPage != MENUPAGE_NEW_GAME)) {
                continue;
            }

            if (item.align == HELP_ALIGN_LEFT) {
                rowFromBottom = leftTotal - 1 - leftIdx++;
                x = ScaleX(Settings::helperLeftX);
                orientRight = false;
            } else if (item.align == HELP_ALIGN_MIDDLE) {
                rowFromBottom = midTotal - 1 - midIdx++;
                x = ScaleXKeepCentered(320.0f) - ScaleX(60.0f);
                orientRight = false;
            } else {
                rowFromBottom = rightTotal - 1 - rightIdx++;
                x = ScaleXFromRight(Settings::helperRightMargin);
                orientRight = true;
            }

            y = ScaleY(baselineY - rowStep * static_cast<float>(rowFromBottom));

            const auto& promptLayout = Settings::PromptLayout(item.desc == "SK_MODL");

            navigationHelper =
                item.desc == "FE_HLPG" ||
                item.desc == "FE_HLPI" ||
                item.desc == "FE_HLPO" ||
                item.desc == "FEDS_AM";

            controllerMode =
                (_this->m_nCurrentMenuPage == MENUPAGE_MAP)
                    ? Input::ShowControllerNavigationPrompts()
                    : (navigationHelper
                        ? Input::ShowControllerNavigationPrompts()
                        : Input::ShowControllerPrompts());

            promptDrawn =
                controllerMode
                    ? (ShouldDrawControllerPrompt(item.desc, true)
                        ? DrawButtonPrompts(PROMPT_CONTROLLER, item.desc, x, y, orientRight)
                        : false)
                    : DrawButtonPrompts(PROMPT_KEYBOARD, item.desc, x, y, orientRight);

            str = GetHelperText(item.desc);
            CFont::SetScaleForCurrentlanguage(
                ScaleY(promptLayout.textScale.x * Settings::ui.helpScale),
                ScaleY(promptLayout.textScale.y * Settings::ui.helpScale));
            columnWidth = ScaleX(promptLayout.columnWidth);
            naturalWidth = CFont::GetStringWidth(str, true);
            if (_this->m_nCurrentMenuPage != MENUPAGE_MAP && naturalWidth > columnWidth) {
                CFont::SetScaleForCurrentlanguage(
                    ScaleY(promptLayout.textScale.x * Settings::ui.helpScale) * columnWidth / naturalWidth,
                    ScaleY(promptLayout.textScale.y * Settings::ui.helpScale));
            }
            if (orientRight)
                offset = CFont::GetStringWidth(str, true);

            if (!promptDrawn && item.desc != "SK_MODL")
                CFont::PrintString(x - offset, y, str);
        }
#endif
    }

#ifdef GTAVC
void HelpPrompts::DrawTrapezoid() {
        CMenuPoly pos = {};
        CMenuPoly pos2 = {};
        const SettingsTrapezoidLayout& tz = Settings::trapezoidLayout;

        pos.x1 = ScaleXKeepCentered(tz.topLeft.x + SkyUI::GetMenuOffsetX());    pos.x2 = ScaleXKeepCentered(tz.topRight.x + SkyUI::GetMenuOffsetX());
        pos.y1 = ScaleY(tz.topLeft.y);                                         pos.y2 = ScaleY(tz.topRight.y);

        pos.x3 = ScaleXKeepCentered(tz.bottomLeft.x + SkyUI::GetMenuOffsetX()); pos.x4 = ScaleXKeepCentered(tz.bottomRight.x + SkyUI::GetMenuOffsetX());
        pos.y3 = ScaleY(tz.bottomLeft.y);                                      pos.y4 = ScaleY(tz.bottomRight.y);

        SkyUI::Translate(pos);

        pos2 = pos;
        SkyUI::Scale(pos2, tz.borderScale);
        Draw2DPolygon(pos2.x1, pos2.y1, pos2.x2, pos2.y2, pos2.x3, pos2.y3, pos2.x4, pos2.y4, CRGBA(0, 0, 0, SkyUI::GetAlpha()));

        Draw2DPolygon(pos.x1, pos.y1, pos.x2, pos.y2, pos.x3, pos.y3, pos.x4, pos.y4, CRGBA(tz.fillColor.r, tz.fillColor.g, tz.fillColor.b, SkyUI::GetAlpha()));
    }

#endif

const plugin::char_t* HelpPrompts::GetHelperText(const std::string& key) {
#ifdef GTASA
    const char* gxtKey = nullptr;
    const char* nativeText = nullptr;
    bool customControllerHelper = false, navigationHelper = false, controllerOwnsHelper = false;
    static std::string cleanText;

    if (key == "SK_GDEL") return GXTConfig::Get("SK_GDEL");
    if (key == "SK_GUD") return GXTConfig::Get("SK_GUD");
    if (key == "SK_GSKB") return GXTConfig::Get("SK_GSKB");
    if (key == "SK_GSKF") return GXTConfig::Get("SK_GSKF");
    if (key == "SK_GSCR") return GXTConfig::Get("SK_GSCR");

    gxtKey = key.c_str();
    if (key == "FEDS_SE") gxtKey = "FE_HLPH";
    else if (key == "FEDS_BA") gxtKey = "FE_HLPE";

    nativeText = TheText.Get(gxtKey);

    if (FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP &&
        !Input::ShowControllerNavigationPrompts()) {
        StripGxtTokens(nativeText, cleanText);
        return cleanText.c_str();
    }

    customControllerHelper =
        key == "FE_HLPH" || key == "FEDS_SE" || key == "FE_HLPE" ||
        key == "FEDS_BA" || key == "FE_HLPW" || key == "FEDSBAC";
    navigationHelper =
        key == "FE_HLPG" || key == "FE_HLPI" || key == "FE_HLPO" || key == "FEDS_AM";
    controllerOwnsHelper =
        navigationHelper ? Input::ShowControllerNavigationPrompts() : Input::ShowControllerPrompts();

    if (controllerOwnsHelper && !customControllerHelper)
        return nativeText;

    StripGxtTokens(nativeText, cleanText);
    return cleanText.c_str();
#else
    static std::wstring cleanText;
    const wchar_t* rawText = nullptr;

    rawText = HelpPrompts::GetHelpPrompt(key);
    StripInputPrefix(rawText, cleanText);
    return cleanText.c_str();
#endif
}

const plugin::char_t* HelpPrompts::GetHelpPrompt(const std::string& key) {
#ifdef GTASA
    static constexpr const char* const saAliases[][2] = {
        { "FEDS_SE", "FE_HLPH" },
        { "FEDS_BA", "FE_HLPE" },
        { "FEDSBAC", "FE_HLPE" },
        { "FEDS_AM", "FE_HLPG" },
        { "FE_HLPI", "FE_HLPG" },
    };
    size_t i = 0;

    if (key.compare(0, 3, "SK_") == 0)
        return GXTConfig::Get(key.c_str());

    for (i = 0; i < sizeof(saAliases) / sizeof(saAliases[0]); ++i) {
        if (key == saAliases[i][0])
            return TheText.Get(saAliases[i][1]);
    }

    return TheText.Get(key.c_str());
#else
    return GXTConfig::Get(key.c_str());
#endif
}

void HelpPrompts::DrawHelperSprite(
    CSprite2d& sprite,
    float x,
    float y,
    float width,
    float height,
    const SettingsHelperPromptLayout& layout
) {
    sprite.Draw(
        x + 2.0f + ScaleX(layout.spriteOffset.x),
        y + ScaleY(layout.spriteOffset.y),
        width,
        height,
        CRGBA(255, 255, 255, SkyUI::GetAlpha(255)));
}

float HelpPrompts::VisibleTextGap() {
    return ScaleX(Settings::PromptLayout(false).spriteTextGap);
}

int32_t HelpPrompts::GetLiveControllerLayout() {
    return SkyUI::prefsConfigSetup == PAD_IV_CONTROLS_MODE ? 2 : 1;
}

bool HelpPrompts::ShouldDrawControllerPrompt(const std::string& key, bool controllerMode) {
    if (!controllerMode)
        return false;

    return
        key == "FE_HLPH" || key == "FE_HLPE" || key == "FEDS_SE" || key == "FEDS_BA" || key == "FEDSBAC" ||
        key == "FE_HLPG" || key == "FE_HLPI" || key == "FEDS_AM" ||
        key == "FE_HLPA" || key == "FE_HLPB" || key == "FE_HLPC" || key == "FE_HLPO" || key == "FE_HLPT" ||
        key == "FE_HLPF" || key == "FE_HLPM" || key == "SK_GDEL" || key == "SK_GSKB" || key == "SK_GSKF" ||
        key == "SK_GSCR" || key == "SK_GUD" || key == "FE_HLPW" || key == "SK_MODL" ||
        key == "FEDSSC1" || key == "FEDSSC2" || key == "FEDSAS4" ||
        key == "FEI_BTX" || key == "FEI_BTT" || key == "FEI_BTC" || key == "FEI_BTD" || key == "FEI_BTU" || key == "FEI_R1B";
}

bool HelpPrompts::DrawButtonPrompts(
    ePromptDevice device,
    const std::string& key,
    float anchorX,
    float y,
    bool orientRight,
    bool drawLabel
) {
    bool forcedControllerNavigation = false, available = false, galleryBrowse = false;
    bool verticalOnly = false, extraDirectionalGap = false;
    int32_t layout = 1, spriteCount = 0, maxBankCount = 0;
    const int32_t* spriteIndices = nullptr;
    const plugin::char_t* label = nullptr;
    const PromptSpriteDef* def = nullptr;
    CSprite2d* standaloneSprite = nullptr;
    CSprite2d* spriteBank = nullptr;
#ifdef GTASA
    std::string cleanLabel;
#endif

    static const int32_t kPcMoveSprites[] = { PCBTN_UP, PCBTN_DOWN, PCBTN_LEFT, PCBTN_RIGHT };
    static const int32_t kPcVerticalMoveSprites[] = { PCBTN_UP, PCBTN_DOWN };
    static const int32_t kPcHorizontalSprites[] = { PCBTN_LEFT, PCBTN_RIGHT };
    static const int32_t kPcMarkerSprites[] = { PCBTN_MOUSE_RIGHT };
    static const int32_t kPcBlipMenuSprites[] = { PCBTN_SPACE };

    static const int32_t kCtrMoveSprites[] = { CTRBTN_UP, CTRBTN_DOWN, CTRBTN_LEFT, CTRBTN_RIGHT };
    static const int32_t kCtrVerticalMoveSprites[] = { CTRBTN_UP, CTRBTN_DOWN };
    static const int32_t kCtrHorizontalSprites[] = { CTRBTN_LEFT, CTRBTN_RIGHT };
    static const int32_t kCtrBackLayout1[] = { CTRBTN_Y };
    static const int32_t kCtrBackLayout2[] = { CTRBTN_B };
    static const int32_t kCtrTargetLayout1[] = { CTRBTN_X };
    static const int32_t kCtrTargetLayout2[] = { CTRBTN_B };

    static const PromptSpriteDef kPcPromptTable[] = {
        { "FE_HLPH", { PCBTN_ENTER, PCBTN_MOUSE_LEFT, 0, 0 }, 2, false },
        { "FEDS_SE", { PCBTN_ENTER, PCBTN_MOUSE_LEFT, 0, 0 }, 2, false },
        { "FEI_BTX", { PCBTN_ENTER, PCBTN_MOUSE_LEFT, 0, 0 }, 2, false },
        { "FE_HLPE", { PCBTN_ESCAPE, 0, 0, 0 }, 1, false },
        { "FEDSBAC", { PCBTN_ESCAPE, 0, 0, 0 }, 1, false },
        { "FEDS_BA", { PCBTN_ESCAPE, 0, 0, 0 }, 1, false },
        { "FE_HLPS", { PCBTN_ESCAPE, 0, 0, 0 }, 1, false },
        { "FEI_BTT", { PCBTN_ESCAPE, 0, 0, 0 }, 1, false },
        { "FEI_BTC", { PCBTN_ESCAPE, 0, 0, 0 }, 1, false },
        { "FEDS_ST", { PCBTN_ESCAPE, 0, 0, 0 }, 1, false },
        { "SK_GSKB", { PCBTN_PAGEUP, 0, 0, 0 }, 1, true },
        { "SK_GSKF", { PCBTN_PAGEDOWN, 0, 0, 0 }, 1, true },
        { "SK_GSCR", { PCBTN_LEFT, PCBTN_RIGHT, 0, 0 }, 2, true },
        { "SK_GDEL", { PCBTN_DELETE, 0, 0, 0 }, 1, true },
        { "SK_GUD",  { PCBTN_UP, PCBTN_DOWN, 0, 0 }, 2, true },
        { "FEDSSC1", { PCBTN_UP, 0, 0, 0 }, 1, false },
        { "FEDSSC2", { PCBTN_DOWN, 0, 0, 0 }, 1, false },
        { "FEDSAS4", { PCBTN_LEFT, PCBTN_RIGHT, 0, 0 }, 2, false },
        { "FEI_BTU", { PCBTN_UP, PCBTN_DOWN, 0, 0 }, 2, false },
        { "FEI_R1B", { PCBTN_MOUSE_WHEEL, 0, 0, 0 }, 1, false },
        { "FE_HLPA", { PCBTN_L, 0, 0, 0 }, 1, false },
        { "FE_HLPB", { PCBTN_MOUSE_WHEEL, 0, 0, 0 }, 1, false },
        { "FE_HLPC", { PCBTN_MOUSE_RIGHT, 0, 0, 0 }, 1, false },
        { "FE_HLPM", { PCBTN_ENTER, PCBTN_DELETE, 0, 0 }, 2, false },
        { "FE_HLPW", { PCBTN_F5, 0, 0, 0 }, 1, false },
        { "SK_MODL", { PCBTN_F1, 0, 0, 0 }, 1, false }
    };

    static const PromptSpriteDef kControllerPromptTable[] = {
        { "FE_HLPH", { CTRBTN_A, 0, 0, 0 }, 1, false },
        { "FEDS_SE", { CTRBTN_A, 0, 0, 0 }, 1, false },
        { "FEI_BTX", { CTRBTN_A, 0, 0, 0 }, 1, false },
        { "FEI_BTT", { CTRBTN_Y, 0, 0, 0 }, 1, false },
        { "FEI_BTC", { CTRBTN_B, 0, 0, 0 }, 1, false },
        { "SK_GSKB", { CTRBTN_L1, 0, 0, 0 }, 1, true },
        { "SK_GSKF", { CTRBTN_R1, 0, 0, 0 }, 1, true },
        { "SK_GSCR", { CTRBTN_DLR, 0, 0, 0 }, 1, true },
        { "SK_GUD",  { CTRBTN_UP, CTRBTN_DOWN, 0, 0 }, 2, true },
        { "FEDSSC1", { CTRBTN_UP, 0, 0, 0 }, 1, false },
        { "FEDSSC2", { CTRBTN_DOWN, 0, 0, 0 }, 1, false },
        { "FEDSAS4", { CTRBTN_LEFT, CTRBTN_RIGHT, 0, 0 }, 2, false },
        { "FEI_BTU", { CTRBTN_UP, CTRBTN_DOWN, 0, 0 }, 2, false },
        { "FEI_R1B", { CTRBTN_L1, CTRBTN_R1, 0, 0 }, 2, false },
        { "FE_HLPO", { CTRBTN_UP, CTRBTN_DOWN, CTRBTN_LEFT, CTRBTN_RIGHT }, 4, false },
        { "FE_HLPM", { CTRBTN_A, 0, 0, 0 }, 1, false },
        { "FE_HLPB", { CTRBTN_L2, CTRBTN_R2, 0, 0 }, 2, false },
        { "FE_HLPT", { CTRBTN_R1, 0, 0, 0 }, 1, false },
        { "FE_HLPW", { CTRBTN_X, 0, 0, 0 }, 1, false },
        { "SK_MODL", { CTRBTN_L1, 0, 0, 0 }, 1, false }
    };

    if (!ApplyGallerySaveOverride(key, anchorX, y, orientRight))
        return false;

    if (device == PROMPT_KEYBOARD) {
        if (!ImgLoader::pcbtnsAvailable || Input::ShowControllerPrompts())
            return false;

        spriteBank = ImgLoader::pcbtns.data();
        maxBankCount = ImgLoader::NUM_PC_BTNS;

#ifdef GTASA
        if (key == "FE_HLPW") {
            def = FindPromptDef(kPcPromptTable, std::size(kPcPromptTable), key);
            spriteIndices = def->sprites;
            spriteCount = def->count;
            label = FrontEndMenuManager.m_bPrefsSavePhotos ? GXTConfig::Get("SK_SCP_ON") : GXTConfig::Get("SK_SCP_OFF");
        } else if (key == "SK_MODL") {
            def = FindPromptDef(kPcPromptTable, std::size(kPcPromptTable), key);
            spriteIndices = def->sprites;
            spriteCount = def->count;
            label = GXTConfig::Get("SK_MODL");
        } else if (key == "FE_HLPF") {
            galleryBrowse =
                SkyUI::currentInput == SkyUI::INPUT_STANDARD &&
                FrontEndMenuManager.m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY &&
                Gallery::numGalleryPhotos > 1;
            if (galleryBrowse) {
                spriteIndices = (!Settings::gallery.tileGallery || Gallery::galleryFullView)
                    ? kPcHorizontalSprites
                    : kPcMoveSprites;
                spriteCount = (!Settings::gallery.tileGallery || Gallery::galleryFullView) ? 2 : 4;
                label = GXTConfig::Get("SK_GUD");
            } else {
                spriteIndices = kPcHorizontalSprites;
                spriteCount = 2;
                label = GetHelperText(key);
            }
        } else
#else
        (void)galleryBrowse;
#endif
        if (key == "FE_HLPG" || key == "FE_HLPI" || key == "FE_HLPO" || key == "FEDS_AM" || key == "FEI_BTD"
#ifdef GTA3
            || key == "FE_HLPA"
#endif
        ) {
#ifdef GTA3
            if (key == "FEDS_AM") {
                spriteIndices = kPcHorizontalSprites;
                spriteCount = 2;
            } else {
                verticalOnly = UseVerticalMoveHelper();
                spriteIndices = verticalOnly ? kPcVerticalMoveSprites : kPcMoveSprites;
                spriteCount = verticalOnly ? 2 : 4;
            }
#else
            verticalOnly = UseVerticalMoveHelper();
            spriteIndices = verticalOnly ? kPcVerticalMoveSprites : kPcMoveSprites;
            spriteCount = verticalOnly ? 2 : 4;
#endif
            label = drawLabel ? GetHelperText(key) : nullptr;
#ifdef GTA3
        } else if (key == "FE_HLPC") {
            def = FindPromptDef(kPcPromptTable, std::size(kPcPromptTable), "FE_HLPE");
            spriteIndices = def->sprites;
            spriteCount = def->count;
            label = drawLabel ? GetHelperText(key) : nullptr;
#endif
#ifdef GTASA
        } else if (key == "FE_HLPT") {
            spriteIndices = (FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP)
                ? kPcBlipMenuSprites
                : kPcMarkerSprites;
            spriteCount = 1;
            label = GetHelperText(key);
#endif
        } else {
            def = FindPromptDef(kPcPromptTable, std::size(kPcPromptTable), key);
            if (!def)
                return false;
            spriteIndices = def->sprites;
            spriteCount = def->count;
#ifdef GTASA
            label = def->useGxtLabel ? GXTConfig::Get(key.c_str()) : GetHelperText(key);
#else
            label = drawLabel ? GetHelperText(key) : nullptr;
#endif
        }

        extraDirectionalGap =
            !Input::ShowControllerPrompts() &&
            (spriteIndices == kPcHorizontalSprites ||
             spriteIndices == kPcVerticalMoveSprites ||
             spriteIndices == kPcMoveSprites ||
             key == "SK_GSCR" ||
             key == "SK_GUD");
    } else {
        forcedControllerNavigation =
            Settings::ui.promptMode == 2 &&
            (key == "FE_HLPG" || key == "FE_HLPI" || key == "FE_HLPO" || key == "FEDS_AM" || key == "FEI_BTD");

        if (!forcedControllerNavigation && !Input::ShowControllerPrompts())
            return false;

        spriteBank = controllerPlayStationButtons ? ImgLoader::ps3btns.data() : ImgLoader::x360btns.data();
        available = controllerPlayStationButtons ? ImgLoader::ps3btnsAvailable : ImgLoader::x360btnsAvailable;
        maxBankCount = ImgLoader::NUM_CONTROLLER_BTNS;

#ifdef GTASA
        if (!available && key != "SK_GDEL" && key != "FE_HLPA")
            return false;
#else
        if (!available)
            return false;
#endif

        layout = GetLiveControllerLayout();

#ifdef GTASA
        if (key == "SK_GDEL" || key == "FE_HLPA") {
            if (!ImgLoader::frontendSkyUiAvailable)
                return false;
            standaloneSprite = (controllerPlayStationButtons && ImgLoader::ps3Select.m_pTexture)
                ? &ImgLoader::ps3Select
                : &ImgLoader::x360Back;
            spriteCount = 1;
            label = (key == "SK_GDEL") ? GXTConfig::Get("SK_GDEL") : GetHelperText(key);
        } else
#endif
        if (key == "FE_HLPG" || key == "FE_HLPI" || key == "FEDS_AM" || key == "FEI_BTD"
#ifdef GTA3
            || key == "FE_HLPA"
#endif
        ) {
#ifdef GTA3
            if (key == "FEDS_AM") {
                spriteIndices = kCtrHorizontalSprites;
                spriteCount = 2;
            } else {
                verticalOnly = UseVerticalMoveHelper();
                spriteIndices = verticalOnly ? kCtrVerticalMoveSprites : kCtrMoveSprites;
                spriteCount = verticalOnly ? 2 : 4;
            }
#else
            verticalOnly = UseVerticalMoveHelper();
            spriteIndices = verticalOnly ? kCtrVerticalMoveSprites : kCtrMoveSprites;
            spriteCount = verticalOnly ? 2 : 4;
#endif
            label = drawLabel ? GetHelperText(key) : nullptr;
#ifdef GTASA
        } else if (key == "FE_HLPF") {
            galleryBrowse =
                SkyUI::currentInput == SkyUI::INPUT_STANDARD &&
                FrontEndMenuManager.m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY &&
                Gallery::numGalleryPhotos > 1;
            if (galleryBrowse) {
                spriteIndices = (!Settings::gallery.tileGallery || Gallery::galleryFullView)
                    ? kCtrHorizontalSprites
                    : kCtrMoveSprites;
                spriteCount = (!Settings::gallery.tileGallery || Gallery::galleryFullView) ? 2 : 4;
                label = "MOVE";
            } else {
                spriteIndices = kCtrMoveSprites;
                spriteCount = 4;
                label = GetHelperText(key);
            }
#endif
        } else if (key == "FE_HLPE" || key == "FEDS_BA" || key == "FEDSBAC" || key == "FE_HLPS"
#ifdef GTASA
            || key == "FEDS_ST"
#endif
#ifdef GTA3
            || key == "FE_HLPC"
#endif
        ) {
            spriteIndices = (layout == 2) ? kCtrBackLayout2 : kCtrBackLayout1;
            spriteCount = 1;
            label = drawLabel ? GetHelperText(key) : nullptr;
#ifdef GTASA
        } else if (key == "FE_HLPC") {
            spriteIndices = (layout == 2) ? kCtrTargetLayout1 : kCtrTargetLayout2;
            spriteCount = 1;
            label = GetHelperText(key);
        } else if (key == "FE_HLPW") {
            def = FindPromptDef(kControllerPromptTable, std::size(kControllerPromptTable), key);
            spriteIndices = def->sprites;
            spriteCount = def->count;
            label = FrontEndMenuManager.m_bPrefsSavePhotos ? GXTConfig::Get("SK_SCP_ON") : GXTConfig::Get("SK_SCP_OFF");
        } else if (key == "SK_MODL") {
            def = FindPromptDef(kControllerPromptTable, std::size(kControllerPromptTable), key);
            spriteIndices = def->sprites;
            spriteCount = def->count;
            label = GXTConfig::Get("SK_MODL");
#endif
        } else {
            def = FindPromptDef(kControllerPromptTable, std::size(kControllerPromptTable), key);
            if (!def)
                return false;
            spriteIndices = def->sprites;
            spriteCount = def->count;
#ifdef GTASA
            label = def->useGxtLabel ? GXTConfig::Get(key.c_str()) : GetHelperText(key);
#else
            label = drawLabel ? GetHelperText(key) : nullptr;
#endif
        }

#ifdef GTASA
        if (!label)
            return false;

        StripGxtTokens(label, cleanLabel);
        label = cleanLabel.c_str();
#endif
    }

    return RenderPromptRow(
        key,
        label,
        spriteBank,
        maxBankCount,
        spriteIndices,
        standaloneSprite,
        spriteCount,
        extraDirectionalGap,
        anchorX,
        y,
        orientRight,
        drawLabel);
}
