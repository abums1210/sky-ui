#include "SA_Frontend.h"
#include "SkyUI.h"

#ifdef GTASA
void __fastcall SA_Frontend::QueueCursor(CSprite2d* sprite, void*, const CRect& rect, const CRGBA& color) {
        if (deferCursor) cursorDraws.push_back({sprite, rect, color});
        else sprite->Draw(rect, color);
    }

void SA_Frontend::InstallCursor() {
        // Native normal/map cursor and their shadows. Preserve visibility/geometry.
        constexpr uintptr_t calls[] = {0x57C0BC, 0x57C128, 0x57C1B2, 0x57C21E};
        for (auto call : calls)
            if (*reinterpret_cast<const uint8_t*>(call) != 0xE8 ||
                call + 5 + *reinterpret_cast<const int32_t*>(call + 1) != 0x728350) return;
        for (auto call : calls) plugin::patch::RedirectCall(call, QueueCursor);
    }

static float GetModLoaderRowWidth(int32_t first, int32_t rowCount, float spacing) {
        float width = 0.0f;
        int32_t i = 0, tab = 0;

        for (i = 0; i < rowCount; ++i) {
            if (i > 0)
                width += spacing;
            tab = SkyUI::modLoaderVisibleTabIds[first + i];
            width += Renderer::SkyTabWidthFor(tab, GXTConfig::Get(SkyUI::tabs.at(tab).str));
        }
        return width;
    }

static void PrintModLoaderHeader(
    const SkyMenuOptions::HeaderLayout& cfg,
    const plugin::char_t* headerText,
    float x,
    float y,
    float headerLetterSpacing
) {
    const unsigned char* p = nullptr;
    plugin::char_t glyph[2] = {};

    if (headerLetterSpacing == 0.0f && cfg.wordSpacing == 1.0f) {
        CFont::PrintString(x, y, headerText);
        return;
    }

    for (p = reinterpret_cast<const unsigned char*>(headerText); *p; ++p) {
        if (*p == 0x20) {
            x += ScaleY(12.0f * cfg.wordSpacing);
            if (p[1] != 0)
                x += ScaleX(cfg.letterSpacing);
            continue;
        }

        glyph[0] = static_cast<plugin::char_t>(*p);
        glyph[1] = 0;
        CFont::PrintString(x, y, glyph);
        x += CFont::GetStringWidth(glyph, false);
        if (p[1] != 0)
            x += headerLetterSpacing;
    }
}

static void StripModLoaderBackEntry(CMenuManager* menu) {
    CMenuScreen** modLoaderScreens = nullptr;
    int32_t i = 0;

    if (!SkyUI::modLoader || !menu || menu->m_nCurrentMenuPage != SkyUI::MENUPAGE_MODLOADER)
        return;

    modLoaderScreens = reinterpret_cast<CMenuScreen**>(0x576B38);
    if (!modLoaderScreens || !*modLoaderScreens)
        return;

    CMenuScreen& page = (*modLoaderScreens)[SkyUI::MENUPAGE_MODLOADER];
    for (i = 0; i < NUM_ENTRIES; ++i) {
        auto& entry = page.m_aEntries[i];
        if (!strcmp(entry.m_EntryName, "ML_FTB")) {
            entry.m_EntryName[0] = '\0';
            entry.m_nAction = MENUACTION_NOTHING;
            entry.m_nSaveSlot = 0;
            entry.m_nTargetMenu = MENUPAGE_NONE;
            break;
        }
    }
}

static void UpdateMapAreaY(CMenuManager* menu) {
    static float skyAreaDrawY = 0.0f, skyAreaBaseY = 0.0f;
    static bool skyAreaBaseKnown = false;
    uint32_t currentRef = 0, ourRef = 0;

    if (!menu || menu->m_nCurrentMenuPage != MENUPAGE_MAP || SCREEN_HEIGHT <= 0.0f)
        return;

    currentRef = *reinterpret_cast<const uint32_t*>(0x575F4A);
    ourRef = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&skyAreaDrawY));
    if (currentRef == 0x865350 || currentRef == 0x858FCC) {
        skyAreaBaseY = *reinterpret_cast<const float*>(static_cast<uintptr_t>(currentRef));
        skyAreaBaseKnown = true;
    }
    if (skyAreaBaseKnown && (currentRef == 0x865350 || currentRef == 0x858FCC || currentRef == ourRef)) {
        skyAreaDrawY = (skyAreaBaseY > 2.0f)
            ? (skyAreaBaseY + 30.0f)
            : (skyAreaBaseY + 70.0f / 1080.0f);
        if (currentRef != ourRef)
            plugin::patch::SetInt(0x575F4A, static_cast<int32_t>(ourRef));
    }
}

static bool BeginMapLegendFix(
    CMenuManager* menu,
    const uintptr_t* operands,
    uint32_t* originalRefs,
    float* adjustedValues
) {
    bool refsValid = true;
    int i = 0;
    float originalValues[5] = {};
    uint16_t legendCount = 0;
    unsigned int legendRows = 0, overflowRows = 0;
    float nativeRowPitch = 0.0f, nativePanelHeight = 0.0f, centeredTop = 0.0f;
    float extraLift = 0.0f, desiredTop = 0.0f, minimumTop = 0.0f, maximumTop = 0.0f;
    float targetTop = 0.0f, delta = 0.0f;
    constexpr unsigned int pivotRows = 11u;
    constexpr float titleOverhang = 16.0f / 448.0f, screenMargin = 0.02f, extraLiftPerRow = 0.35f;

    if (!skyMenuOptions.mapLegendFix || !menu || menu->m_nCurrentMenuPage != MENUPAGE_MAP || SCREEN_HEIGHT <= 0.0f)
        return false;

    for (i = 0; i < 5; ++i) {
        originalRefs[i] = *reinterpret_cast<const uint32_t*>(operands[i]);
        if (originalRefs[i] < 0x850000 || originalRefs[i] >= 0x870000)
            refsValid = false;
    }
    if (!refsValid) return false;

    for (i = 0; i < 5; ++i)
        originalValues[i] = *reinterpret_cast<const float*>(static_cast<uintptr_t>(originalRefs[i]));

    if (originalRefs[4] != originalRefs[0] ||
        originalValues[0] <= 0.15f || originalValues[0] >= 0.30f ||
        originalValues[1] <= 0.15f || originalValues[1] >= 0.30f ||
        originalValues[2] <= 0.15f || originalValues[2] >= 0.30f ||
        originalValues[3] <= 0.02f || originalValues[3] >= 0.08f) {
        return false;
    }

    legendCount = *reinterpret_cast<const volatile uint16_t*>(0xBA86B8);
    legendRows = legendCount == 0u ? 1u : (static_cast<unsigned int>(legendCount) + 1u) / 2u;
    nativeRowPitch = originalValues[3];
    nativePanelHeight = (static_cast<float>(legendRows) + 2.0f) * nativeRowPitch;
    centeredTop = (1.0f - nativePanelHeight + titleOverhang) * 0.5f;
    overflowRows = legendRows > pivotRows ? legendRows - pivotRows : 0u;
    extraLift = static_cast<float>(overflowRows) * nativeRowPitch * extraLiftPerRow;
    desiredTop = centeredTop - extraLift;
    minimumTop = titleOverhang + screenMargin;
    maximumTop = 1.0f - nativePanelHeight - screenMargin;
    targetTop = maximumTop >= minimumTop
        ? std::max(minimumTop, std::min(desiredTop, maximumTop))
        : minimumTop;
    delta = originalValues[0] - targetTop;

    for (i = 0; i < 3; ++i)
        adjustedValues[i] = originalValues[i] - delta;
    adjustedValues[3] = originalValues[3];
    adjustedValues[4] = adjustedValues[0];

    for (i = 0; i < 5; ++i)
        plugin::patch::SetInt(operands[i], static_cast<int32_t>(reinterpret_cast<uintptr_t>(&adjustedValues[i])));

    return true;
}

static void EndMapLegendFix(const uintptr_t* operands, const uint32_t* originalRefs, float* adjustedValues) {
    int i = 0;
    uint32_t ourRef = 0;

    for (i = 0; i < 5; ++i) {
        ourRef = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&adjustedValues[i]));
        if (*reinterpret_cast<const uint32_t*>(operands[i]) == ourRef)
            plugin::patch::SetInt(operands[i], static_cast<int32_t>(originalRefs[i]));
    }
}

static void DrawMapOverviewBorder(CMenuManager* menu) {
    float mapSide = 0.0f, thickness = 0.0f, left = 0.0f, top = 0.0f, right = 0.0f, bottom = 0.0f;

    if (!menu || SkyUI::menuState != SkyUI::STATE_IDLE ||
        menu->m_nCurrentMenuPage != MENUPAGE_MAP ||
        SkyUI::currentInput == SkyUI::INPUT_STANDARD ||
        !skyMenuOptions.mapBorderEnabled || skyMenuOptions.mapRemoveBorder ||
        SCREEN_WIDTH <= 0.0f || SCREEN_HEIGHT <= 0.0f) {
        return;
    }

    mapSide = ScaleY(300.0f);
    thickness = ScaleY(5.0f);
    left = (SCREEN_WIDTH - mapSide) * 0.5f;
    top = (SCREEN_HEIGHT - mapSide) * 0.5f;
    right = left + mapSide;
    bottom = top + mapSide;

    const CRGBA frameColor(
        static_cast<unsigned char>(skyMenuOptions.mapBorderR),
        static_cast<unsigned char>(skyMenuOptions.mapBorderG),
        static_cast<unsigned char>(skyMenuOptions.mapBorderB),
        static_cast<unsigned char>(skyMenuOptions.mapBorderA)
    );

    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void*)FALSE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void*)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void*)rwBLENDINVSRCALPHA);

    CSprite2d::DrawRect(CRect(left - thickness, top - thickness, right + thickness, top), frameColor);
    CSprite2d::DrawRect(CRect(left - thickness, bottom, right + thickness, bottom + thickness), frameColor);
    CSprite2d::DrawRect(CRect(left - thickness, top, left, bottom), frameColor);
    CSprite2d::DrawRect(CRect(right, top, right + thickness, bottom), frameColor);
}

void SA_Frontend::DrawModLoaderChrome(CMenuManager* menu) {
        float headerX = 0.0f, headerY = 0.0f, thickness = 0.0f, headerLetterSpacing = 0.0f;
        float skyTabFontX = 0.0f, skyTabFontY = 0.0f, spacing = 0.0f;
        float firstRowWidth = 0.0f, secondRowWidth = 0.0f, x = 0.0f, y = 0.0f, width = 0.0f;
        int32_t initialCount = 0, n = 0, firstRowCount = 0, secondRowCount = 0, index = 0, tab = 0;
        uint32_t uTab = 0;
        const plugin::char_t* headerText = nullptr;
        const plugin::char_t* str = nullptr;
        bool modLoaderMouseHover = false;
        CRect rect;
        static const int32_t initialTabs[] = {SkyUI::TAB_SAV, SkyUI::TAB_CON, SkyUI::TAB_AUD, SkyUI::TAB_DIS, SkyUI::TAB_GRA};
        const auto& cfg = skyMenuOptions.modloaderHeaderLayout;

        if (!SkyUI::modLoader ||
            menu->m_nCurrentMenuPage != SkyUI::MENUPAGE_MODLOADER ||
            SCREEN_WIDTH <= 0 ||
            SCREEN_HEIGHT <= 0)
            return;

        CFont::SetAlphaFade(255.0f);
        CFont::SetEdge(0);
        CFont::SetProportional(true);
        CFont::SetBackground(false, false);
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetJustify(false);
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetRightJustifyWrap(0.0f);
        CFont::SetDropShadowPosition(0);
        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));
        CFont::SetColor(CRGBA(164, 196, 232, SkyUI::GetAlpha()));
        CFont::SetFontStyle(FONT_GOTHIC);
        CFont::SetScale(ScaleY(cfg.scaleX), ScaleY(cfg.scaleY));

        headerX = ScaleX(cfg.positionX);
        headerY = ScaleY(cfg.positionY);
        thickness = cfg.outlineThickness;
        headerLetterSpacing = ScaleX(cfg.letterSpacing);
        headerText = GXTConfig::Get("SK_MODC");

        if (!menu->m_bGameNotLoaded && cfg.outlineEnabled && thickness > 0.0f) {
            CFont::SetColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));
            PrintModLoaderHeader(cfg, headerText, headerX - thickness, headerY, headerLetterSpacing);
            PrintModLoaderHeader(cfg, headerText, headerX + thickness, headerY, headerLetterSpacing);
            PrintModLoaderHeader(cfg, headerText, headerX, headerY - thickness, headerLetterSpacing);
            PrintModLoaderHeader(cfg, headerText, headerX, headerY + thickness, headerLetterSpacing);
        }

        CFont::SetColor(CRGBA(172, 203, 241, SkyUI::GetAlpha()));
        PrintModLoaderHeader(cfg, headerText, headerX, headerY, headerLetterSpacing);

        SkyUI::modLoaderVisibleTabCount = 0;
        if (menu->m_bGameNotLoaded) {
            initialCount = SkyUI::skyOgTab ? 4 : 5;
            for (n = 0; n < initialCount; ++n)
                SkyUI::modLoaderVisibleTabIds[SkyUI::modLoaderVisibleTabCount++] = initialTabs[n];
        } else {
            for (uTab = 0; uTab < SkyUI::tabs.size() && SkyUI::modLoaderVisibleTabCount < 9; ++uTab) {
                if (Renderer::IsTabAvailable(menu, uTab))
                    SkyUI::modLoaderVisibleTabIds[SkyUI::modLoaderVisibleTabCount++] = static_cast<int32_t>(uTab);
            }
        }

        CFont::SetProportional(true);
        CFont::SetBackground(false, false);
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetJustify(false);
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetRightJustifyWrap(0.0f);
        CFont::SetEdge(0);
        CFont::SetDropShadowPosition(0);
        CFont::SetFontStyle(FONT_PRICEDOWN);
        skyTabFontX = ScaleY(0.5f * skyMenuOptions.tabScale);
        skyTabFontY = ScaleY(1.0f * skyMenuOptions.tabScale);
        CFont::SetScale(skyTabFontX, skyTabFontY);
        CFont::SetScaleForCurrentlanguage(skyTabFontX, skyTabFontY);

        spacing = ScaleY(TABS_SPACING);
        firstRowCount = menu->m_bGameNotLoaded
            ? (SkyUI::skyOgTab ? 4 : 3)
            : (SkyUI::skyOgTab ? 4 : 5);
        secondRowCount = SkyUI::modLoaderVisibleTabCount - firstRowCount;
        firstRowWidth = GetModLoaderRowWidth(0, firstRowCount, spacing);
        secondRowWidth = GetModLoaderRowWidth(firstRowCount, secondRowCount, spacing);
        x = (SCREEN_WIDTH - firstRowWidth) / 2.0f;
        y = ScaleY((SkyUI::skyOgTab && menu->m_bGameNotLoaded) ? 421.0f : 410.0f);

        for (index = 0; index < SkyUI::modLoaderVisibleTabCount; ++index) {
            if (index == firstRowCount) {
                x = (SCREEN_WIDTH - secondRowWidth) / 2.0f;
                y = ScaleY(432.0f);
            }

            tab = SkyUI::modLoaderVisibleTabIds[index];
            str = GXTConfig::Get(SkyUI::tabs.at(tab).str);
            width = Renderer::SkyTabWidthFor(tab, str);

            rect.left = x;
            rect.top = y + ScaleY(-3.0f);
            rect.right = x + width;
            rect.bottom = rect.top + ScaleY(22.0f);
            SkyUI::modLoaderTabHitboxes[index] = rect;

            modLoaderMouseHover =
                menu->m_bShowMouse &&
                menu->m_nMousePosX >= rect.left &&
                menu->m_nMousePosX <= rect.right &&
                menu->m_nMousePosY >= rect.top &&
                menu->m_nMousePosY <= rect.bottom;

            Renderer::DrawSATabVisual(tab, x, y, width, str, SkyUI::currentTab == tab, modLoaderMouseHover);
            x += width + spacing;
        }
        SkyUI::modLoaderTabHitboxesValid = true;

        HelpPrompts::DisplayHelpPrompts(menu);
    }

void __fastcall SA_Frontend::DrawFrontend(CMenuManager* menu, void*) {
        static float skyLegendAdjusted[5] = {};
        static const uintptr_t skyLegendOperands[5] = {
            0x576048, 0x576243, 0x576198, 0x575FFA, 0x575FD0
        };
        uint32_t skyLegendOriginal[5] = {};
        bool skyLegendActive = false, shieldNativeDraw = false;
        float realDrawX = 0.0f, realDrawY = 0.0f;
        float realOldDrawX = 0.0f, realOldDrawY = 0.0f;
        float realTempDrawX = 0.0f, realTempDrawY = 0.0f;
        SkyRenderStateGuard renderState;

        cursorDraws.clear();
        deferCursor = true;

        StripModLoaderBackEntry(menu);
        UpdateMapAreaY(menu);
        skyLegendActive = BeginMapLegendFix(menu, skyLegendOperands, skyLegendOriginal, skyLegendAdjusted);

        shieldNativeDraw = SkyUI::IsSkySavePicker(menu) && SkyUI::saveTabInputBlockedFrame;
        if (shieldNativeDraw) {
            realDrawX = static_cast<float>(menu->m_nMousePosX);
            realDrawY = static_cast<float>(menu->m_nMousePosY);
            realOldDrawX = static_cast<float>(menu->m_nMouseOldPosX);
            realOldDrawY = static_cast<float>(menu->m_nMouseOldPosY);
            realTempDrawX = static_cast<float>(menu->m_nMouseTempPosX);
            realTempDrawY = static_cast<float>(menu->m_nMouseTempPosY);
            menu->m_nMousePosX = 0;
            menu->m_nMousePosY = 0;
            menu->m_nMouseOldPosX = 0;
            menu->m_nMouseOldPosY = 0;
            menu->m_nMouseTempPosX = 0;
            menu->m_nMouseTempPosY = 0;
        }

        Map::UpdateZoom(menu);
        Map::ClampNativeZoom(menu);
        Map::UpdateDrag(menu);
        plugin::CallMethod<0x57B750, CMenuManager*>(menu);
        Map::RecordBase(menu);

        if (shieldNativeDraw) {
            menu->m_nMousePosX = realDrawX;
            menu->m_nMousePosY = realDrawY;
            menu->m_nMouseOldPosX = realOldDrawX;
            menu->m_nMouseOldPosY = realOldDrawY;
            menu->m_nMouseTempPosX = realTempDrawX;
            menu->m_nMouseTempPosY = realTempDrawY;
            for (auto& draw : cursorDraws) {
                draw.rect.left += realDrawX;
                draw.rect.right += realDrawX;
                draw.rect.top += realDrawY;
                draw.rect.bottom += realDrawY;
            }
        }

        if (skyLegendActive)
            EndMapLegendFix(skyLegendOperands, skyLegendOriginal, skyLegendAdjusted);

        deferCursor = false;
        DrawMapOverviewBorder(menu);

        Renderer::DrawFront(menu);
        if (menu->m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY) {
            if (!Gallery::cameraPreviewSaveSuccessActive) Gallery::Draw(menu);
            Gallery::DrawCameraSaveConfirm();
            if (!NativePages::IsCameraSuccessPage(menu)) Gallery::DrawCameraSaveSuccess();
        }

        DrawModLoaderChrome(menu);
        CFont::DrawFonts();
        for (const auto& cursor : cursorDraws) cursor.sprite->Draw(cursor.rect, cursor.color);
        cursorDraws.clear();
    }

void __cdecl SA_Frontend::NativePrintHook(float x, float y, const char* str) {
        CMenuScreen** screens = nullptr;
        const plugin::char_t* originalLabel = nullptr;
        int lang = 0;
        static const plugin::char_t* const translations[5] = {
            "CONTROLLER PAD",
            "MANETTE",
            "CONTROLLER PAD",
            "PANNELLO DI CONTROLLO",
            "PANEL CONTROLADOR"
        };

        if (str && FrontEndMenuManager.m_nCurrentMenuPage == SkyUI::MENUPAGE_CONTROLLER_PS2) {
            screens = reinterpret_cast<CMenuScreen**>(0x576B38);
            if (screens && *screens &&
                (*screens)[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nAction ==
                    SkyUI::MENUACTION_SKYUI_CONTROLLER_TYPE) {
                originalLabel = TheText.Get("FEC_RED");
                if (originalLabel && std::strcmp(str, originalLabel) == 0) {
                    lang = FrontEndMenuManager.m_nPrefsLanguage;
                    if (lang < 0 || lang >= 5) lang = 0;
                    str = translations[lang];
                }
            }
        }
        CFont::PrintString(x, y, str);
    }

void SA_Frontend::InstallNativePrintHook() {
        int i = 0;
        static const uintptr_t sites[] = {0x579698, 0x579878, 0x57A1FA, 0x57A405};
        static const unsigned char callBytes[][5] = {
            {0xE8,0x63,0x10,0x1A,0x00},
            {0xE8,0x83,0x0E,0x1A,0x00},
            {0xE8,0x01,0x05,0x1A,0x00},
            {0xE8,0xF6,0x02,0x1A,0x00}
        };

        for (i = 0; i < 4; ++i) {
            if (std::memcmp(reinterpret_cast<const void*>(sites[i]), callBytes[i], 5) == 0)
                plugin::patch::RedirectCall(sites[i], NativePrintHook);
        }
    }

void SA_Frontend::Install() {
        static const uint8_t expected[] = {0xE9, 0x27, 0xF4, 0xFF, 0xFF};

        if (memcmp(reinterpret_cast<const void*>(0x57C324), expected, sizeof(expected)) != 0)
            return;
        plugin::patch::RedirectJump(0x57C324, DrawFrontend);
        InstallNativePrintHook();
        installed = true;
        InstallCursor();
    }

#endif
