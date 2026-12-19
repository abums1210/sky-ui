#include "SkyUI.h"
#include "Hooks.h"
#include "Skins.h"
#include "SA_Frontend.h"
#include "Renderer.h"
#include "Input.h"
#include "MenuNav.h"
#include "Map.h"
#include "Gallery.h"
#include "HelpPrompts.h"
#include "MenuScreens.h"
#include "NativePages.h"
#include "GXTConfig.h"

static std::vector<SafetyHookMid> retainedMidHooks;

#if defined(GTA3)
static int32_t previousOrientation = -1;
#elif defined(GTASA)
static safetyhook::InlineHook v249PadUpdateHook;
static D3DVIEWPORT9 skyMapPreviousViewport = {};
static bool skyMapViewportActive = false;
static SkyControlsActionLabelV6 controlsLabelsV6[64] = {};
static unsigned int controlsLabelCountV6 = 0;
#endif

#if SKYUI_IS_LCS
static bool lcsSpriteLoaded = false;
#endif

#if SKYUI_HAS_FRAME_LIMITER
static double frameLimiterPreviousTime = 0.0;
static double frameLimiterStartTime = -1000.0;
static int32_t frameLimiterCounter = 0;
#endif

bool Hooks::InstallPreservingHook(uintptr_t address, std::initializer_list<uint8_t> expected, safetyhook::MidHookFn callback) {
    if (std::memcmp(reinterpret_cast<const void*>(address), expected.begin(), expected.size()) != 0) {
        return false;
    }
    auto hook = safetyhook::create_mid(reinterpret_cast<void*>(address), callback);
    if (!hook) return false;
    retainedMidHooks.emplace_back(std::move(hook));
    return true;
}

#if defined(GTA3)

void __cdecl Hooks::DrawActionHook(float, float, wchar_t* str) {
    CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::menuHooksLayout.marginX + SkyUI::GetMenuOffsetX()));
    CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)SkyUI::GetAlpha());
    CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)SkyUI::GetAlpha());
    CFont::PrintString(ScaleXKeepCentered(Settings::menuHooksLayout.actionPos.x + SkyUI::GetMenuOffsetX()), ScaleY(Settings::menuHooksLayout.actionPos.y), str);
}

void __cdecl Hooks::DrawBriefsHook(float, float y, wchar_t* str) {
    CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::menuHooksLayout.marginX + SkyUI::GetMenuOffsetX()));
    CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)SkyUI::GetAlpha());
    CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)SkyUI::GetAlpha());
#if SKYUI_IS_LCS
    Skins::SetLCSFontStyle();
#endif
    CFont::PrintString(ScaleXKeepCentered(Settings::menuHooksLayout.briefsOffset.x + SkyUI::GetMenuOffsetX()), y + ScaleY(Settings::menuHooksLayout.briefsOffset.y + MENU_OFFSET_Y), str);
}

void __cdecl Hooks::DrawLeftStringHook(float, float y, wchar_t* str) {
    int32_t action = 0;
#if SKYUI_IS_LCS
    float x = ScaleX(Settings::menuHooksLayout.marginX);
#else
    float center = 0.0f;
#endif

    CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)SkyUI::GetAlpha());
    CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)SkyUI::GetAlpha());

    if (FrontEndMenuManager.m_nCurrentMenuPage == SkyUI::MENUPAGE_CONTROLLER_PS2)
        CFont::SetOrientation(ALIGN_LEFT);

    action = aScreens[FrontEndMenuManager.m_nCurrentMenuPage].m_aEntries[SkyUI::currentEntryOnLoopHackyHacky].m_nAction;
    if (!SkyUI::menuOptionOrientationsMap.empty()) {
        auto orientation = SkyUI::menuOptionOrientationsMap.find(action);
        if (orientation != SkyUI::menuOptionOrientationsMap.end()) {
            previousOrientation = CFont::Details.m_bCentre ? ALIGN_CENTER : CFont::Details.m_bRightJustify ? ALIGN_RIGHT : ALIGN_LEFT;
            CFont::SetOrientation((eFontAlignment)orientation->second);
        }
    }

#if SKYUI_IS_LCS
    if (CFont::Details.m_bCentre)
        x = SCREEN_WIDTH / 2;
    CFont::PrintString(x, y, str);
#else
    if (CFont::Details.m_bCentre)
        center = 240.0f;
    CFont::PrintString(ScaleXKeepCentered(Settings::menuHooksLayout.marginX + center + SkyUI::GetMenuOffsetX()), y, str);
#endif

    if (previousOrientation != -1)
        CFont::SetOrientation((eFontAlignment)previousOrientation);
}

void __cdecl Hooks::DrawRightStringHook(float, float y, wchar_t* str) {
    CFont::SetOrientation(ALIGN_RIGHT);
    CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)SkyUI::GetAlpha());
    CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)SkyUI::GetAlpha());

#if SKYUI_IS_LCS
    CFont::PrintString(SCREEN_WIDTH - ScaleX(Settings::menuHooksLayout.marginX + SkyUI::GetMenuOffsetX()), y, str);
#else
    CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::menuHooksLayout.marginX + SkyUI::GetMenuOffsetX()), y, str);
#endif

    if (previousOrientation != -1) {
        CFont::SetOrientation((eFontAlignment)previousOrientation);
        previousOrientation = -1;
    }
}

void __cdecl Hooks::DrawCrimRaHook(float, float, wchar_t* str) {
    CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)SkyUI::GetAlpha());
    CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)SkyUI::GetAlpha());
#if SKYUI_IS_LCS
    Skins::SetLCSFontStyle();
    str = UpperCase(str);
#endif
    CFont::PrintString(ScaleXKeepCentered(Settings::menuHooksLayout.marginX + SkyUI::GetMenuOffsetX()), ScaleY(Settings::menuHooksLayout.crimRateY + MENU_OFFSET_Y), str);
}

void __cdecl Hooks::DrawRateHook(float, float, wchar_t* str) {
    char buff[32] = {};
    float x = 0.0f;

    sprintf(buff, "%d", CStats::FindCriminalRatingNumber());
    x = CFont::GetStringWidth(buff, 1);
    CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)SkyUI::GetAlpha());
    CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)SkyUI::GetAlpha());
    CFont::SetRightJustifyOn();
#if SKYUI_IS_LCS
    Skins::SetLCSFontStyle();
    str = UpperCase(str);
#endif
    CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::menuHooksLayout.marginX + SkyUI::GetMenuOffsetX() - Settings::menuHooksLayout.rateGapX) - x, ScaleY(Settings::menuHooksLayout.crimRateY + MENU_OFFSET_Y), str);
}

void __cdecl Hooks::DrawRate2Hook(float, float, wchar_t* str) {
    CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)SkyUI::GetAlpha());
    CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)SkyUI::GetAlpha());
    CFont::SetRightJustifyOn();
#if SKYUI_IS_LCS
    Skins::SetLCSFontStyle();
    str = UpperCase(str);
#endif
    CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::menuHooksLayout.marginX + SkyUI::GetMenuOffsetX()), ScaleY(Settings::menuHooksLayout.crimRateY + MENU_OFFSET_Y), str);
}

static void DrawStatStringCommon(float x, float y, wchar_t* str) {
    CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::menuHooksLayout.marginX + SkyUI::GetMenuOffsetX()));
    CFont::Details.m_Color.a = std::min(CFont::Details.m_Color.a, (uint8_t)SkyUI::GetAlpha());
    CFont::Details.m_DropColor.a = std::min(CFont::Details.m_DropColor.a, (uint8_t)SkyUI::GetAlpha());
#if SKYUI_IS_LCS
    Skins::SetLCSFontStyle(true);
#endif
    CFont::PrintString(ScaleXKeepCentered(x), y + ScaleY(Settings::menuHooksLayout.statOffsetY + MENU_OFFSET_Y), str);
}

void __cdecl Hooks::DrawStatLeftHook(float, float y, wchar_t* str) {
    DrawStatStringCommon(Settings::menuHooksLayout.marginX + SkyUI::GetMenuOffsetX(), y, str);
}

void __cdecl Hooks::DrawStatRightHook(float, float y, wchar_t* str) {
    DrawStatStringCommon(DEFAULT_SCREEN_WIDTH - Settings::menuHooksLayout.marginX + SkyUI::GetMenuOffsetX(), y, str);
}

void __cdecl Hooks::RedefineControlsRectHook(CRect const&, CRGBA const& col) {
    CSprite2d::DrawRect(CRect(ScaleX(Settings::menuHooksLayout.redefineRectMargin.x), ScaleY(Settings::menuHooksLayout.redefineRectMargin.y), SCREEN_WIDTH - ScaleX(Settings::menuHooksLayout.redefineRectMargin.x), SCREEN_HEIGHT - ScaleY(Settings::menuHooksLayout.redefineRectBottomMargin)), col);
}

void __fastcall Hooks::ProcessButtonPressesHook(CMenuManager* _this, uint32_t) {
    if (!SkyUI::KnownMenu(_this)) {
        _this->ProcessButtonPresses();
        return;
    }
    if (!SkyUI::SettingsActive() && SkyUI::currentInput == SkyUI::INPUT_STANDARD) {
        if (Input::GetEsc() || Input::GetEscGamePadOnly() || MenuNav::GetCheckHoverForStandardInput(_this)) {
            _this->ProcessButtonPresses();
        }
    }

    // Items selection
    plugin::patch::SetUChar(0x47AE0C + 4, SkyUI::currentInput == SkyUI::INPUT_STANDARD ? 1 : 0);
    plugin::patch::SetUChar(0x47B50A + 4, SkyUI::currentInput == SkyUI::INPUT_STANDARD ? 0 : 1);
}

void Hooks::ProcessMenuStringMidHook(plugin::patch::RegPack& regs) {
    int32_t i = *(int32_t*)(regs.esp + 0x408 + -0x3E8);
    (*(const plugin::char_t**)(regs.esp + 0x408 + -0x3FC)) = MenuScreens::ProcessOptionStrings((CMenuManager*)regs.ebp, i);
}

#elif defined(GTAVC)

void __cdecl Hooks::DrawHeaderHook(float, float, wchar_t* str) {
    CFont::SetScale(ScaleX(Settings::menuHooksLayout.headerScale.x), ScaleY(Settings::menuHooksLayout.headerScale.y));
    CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::menuHooksLayout.headerPos.x + SkyUI::GetMenuOffsetX()), ScaleY(Settings::menuHooksLayout.headerPos.y), str);
}

void __cdecl Hooks::DrawHeaderShadowHook(float, float, wchar_t* str) {
    CFont::SetScale(ScaleX(Settings::menuHooksLayout.headerScale.x), ScaleY(Settings::menuHooksLayout.headerScale.y));
    CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::menuHooksLayout.headerShadowPos.x + SkyUI::GetMenuOffsetX()), ScaleY(Settings::menuHooksLayout.headerShadowPos.y), str);
}

void __cdecl Hooks::DrawActionHook(float, float, wchar_t* str) {
    CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::menuHooksLayout.actionWrapMargin + SkyUI::GetMenuOffsetX()));
    CFont::PrintString(ScaleXKeepCentered(Settings::menuHooksLayout.actionPos.x + SkyUI::GetMenuOffsetX()), ScaleY(Settings::menuHooksLayout.actionPos.y), str);
}

void __cdecl Hooks::DrawLeftStringHook(float x, float y, wchar_t* str) {
    float _x = x;

    if (SCREEN_WIDTH != DEFAULT_SCREEN_WIDTH) {
        _x = x / (0.0015625f * SCREEN_WIDTH);
    }
    CFont::PrintString(ScaleXKeepCentered(_x), y, str);
}

void __cdecl Hooks::DrawRightStringHook(float, float y, wchar_t* str) {
    CFont::PrintString(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::menuHooksLayout.rightStringMargin + SkyUI::GetMenuOffsetX()), y, str);
}

static void DrawVCStatStringCommon(float x, float y, wchar_t* str) {
    CFont::SetScale(ScaleX(Settings::menuHooksLayout.statScale.x), ScaleY(Settings::menuHooksLayout.statScale.y));
    CFont::PrintString(ScaleXKeepCentered(x), y, str);
}

void __cdecl Hooks::DrawStatLeftStringHook(float, float y, wchar_t* str) {
    DrawVCStatStringCommon(Settings::menuHooksLayout.statMarginX + SkyUI::GetMenuOffsetX(), y, str);
}

void __cdecl Hooks::DrawStatRightStringHook(float, float y, wchar_t* str) {
    DrawVCStatStringCommon(DEFAULT_SCREEN_WIDTH - Settings::menuHooksLayout.statMarginX + SkyUI::GetMenuOffsetX(), y, str);
}

void __cdecl Hooks::DrawBriefsHook(float, float y, wchar_t* str) {
    CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - Settings::menuHooksLayout.briefsWrapMargin + SkyUI::GetMenuOffsetX()));
    CFont::Details.m_Color.a = std::min<unsigned int>(CFont::Details.m_Color.a, SkyUI::GetAlpha());
    CFont::Details.m_DropColor.a = std::min<unsigned int>(CFont::Details.m_DropColor.a, SkyUI::GetAlpha());
#if SKYUI_IS_LCS
    Skins::SetLCSFontStyle();
#endif
    CFont::PrintString(ScaleXKeepCentered(Settings::menuHooksLayout.briefsX + SkyUI::GetMenuOffsetX()), y, str);
}

void __fastcall Hooks::UserInputHook(CMenuManager* _this, uint32_t) {
    if (!SkyUI::KnownMenu(_this)) {
        _this->UserInput();
        return;
    }
    if (!SkyUI::SettingsActive() && SkyUI::currentInput == SkyUI::INPUT_STANDARD) {
        if (Input::GetEsc() || Input::GetEscGamePadOnly() || MenuNav::GetCheckHoverForStandardInput(_this)) {
            _this->UserInput();
        }
    }
}

void Hooks::ProcessMenuStringMidHook(plugin::patch::RegPack& regs) {
    int32_t i = *(int32_t*)(&regs.eax);
    (*(const plugin::char_t**)(&regs.ebx)) = MenuScreens::ProcessOptionStrings((CMenuManager*)regs.ebp, i);
}

#elif defined(GTASA)

static void TryResolveSavedPhoto(const std::filesystem::path& candidate, bool& saved, std::filesystem::path& resolvedPath) {
    std::error_code ec;
    uintmax_t size = 0;
    if (candidate.empty() || saved)
        return;

    size = std::filesystem::file_size(candidate, ec);
    if (!ec && size > 0) {
        saved = true;
        resolvedPath = candidate;
    }
}

static bool IsBoundPedFireKeyboardDown(int slot) {
    const unsigned int key = ControlsManager.m_actions[PED_FIREWEAPON].keys[slot].keyCode;

    // 0 and rsNULL represent unused assignments.
    if (key == 0 || key == static_cast<unsigned int>(rsNULL))
        return false;

    return ControlsManager.GetIsKeyboardKeyDown(static_cast<RsKeyCodes>(key));
}

static void SampleSecondaryCameraInput(const CPad* pad, bool& outControllerActive, int& outLayout, bool& outControllerSecondary, bool& outPcSecondary) {
    outControllerActive = pad && Input::HasPadInHands();
    outLayout = outControllerActive ? HelpPrompts::GetLiveControllerLayout() : 0;
    outPcSecondary =
        IsBoundPedFireKeyboardDown(CONTROLLER_KEYBOARD1) ||
        IsBoundPedFireKeyboardDown(CONTROLLER_KEYBOARD2);
    outControllerSecondary =
        outControllerActive &&
        (
            (outLayout == 1 && pad->NewState.LeftShoulder1 != 0) ||
            (outLayout == 2 && pad->NewState.ButtonCircle != 0)
        );
}

static bool IsBadMapCoord(float v) {
    return !(std::fabs(v) < 1.0e7f);
}

static float ClampMapCoord(float v) {
    return (std::min)(30000.0f, (std::max)(-30000.0f, v));
}

void __cdecl Hooks::SavePhotoHook(RwCamera* camera, const char* name) {
    // SKYUI_CAMERA_SAVE_PATH_V17
    std::error_code ec;
    const auto directory = Gallery::Directory();
    std::filesystem::path requestedPath;
    std::filesystem::path resolvedPath;
    bool saved = false;
    const CPad* capturePad = nullptr;
    bool pcSecondary = false, controllerActive = false, controllerSecondary = false;
    int controllerLayout = 0;
    DWORD captureTick = 0;
    bool recentSecondary = false, secondaryCameraShot = false;

    if (!directory.empty()) {
        std::filesystem::create_directories(directory, ec);
        ec.clear();
    }

    // Preserve GTA's original JPEG writer.
    plugin::Call<0x5D0820>(camera, name);

    requestedPath = (name && *name) ? std::filesystem::path(name) : std::filesystem::path();
    TryResolveSavedPhoto(requestedPath, saved, resolvedPath);

    if (!saved && !directory.empty() && !requestedPath.empty()) {
        TryResolveSavedPhoto(directory / requestedPath.filename(), saved, resolvedPath);
    }

    Gallery::galleryStatus = saved
        ? GXTConfig::Get("SK_GSAVED")
        : GXTConfig::Get("SK_GSAVE_ERR");

    Gallery::scanGalleryPhotos = true;

    // Queue the successfully written photograph.
    // Frontend transition happens later, outside this callback.
    // SKYUI_V238_DYNAMIC_SECONDARY_CAMERA_V1
    capturePad = CPad::GetPad(0);
    SampleSecondaryCameraInput(capturePad, controllerActive, controllerLayout, controllerSecondary, pcSecondary);

    captureTick = GetTickCount();
    recentSecondary =
        Gallery::cameraSecondaryLatched &&
        static_cast<DWORD>(captureTick - Gallery::cameraSecondaryLatchTick) <= 400;

    secondaryCameraShot =
        recentSecondary ||
        (controllerActive ? controllerSecondary : pcSecondary);

    Gallery::cameraSecondaryLatched = false;

    if (saved && name && *name && secondaryCameraShot) {
        Gallery::cameraPreviewPendingPath = resolvedPath;
        Gallery::cameraPreviewPending = true;
    }
}

void __cdecl Hooks::MapFrameGateHook(const CRect* rect, uint32_t packedColor) {
    using SkyMapFrameCall = void(__cdecl*)(const CRect*, uint32_t);
    const bool skyPreview =
        FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP &&
        SkyUI::currentInput != SkyUI::INPUT_STANDARD;

    if (skyPreview) return;
    reinterpret_cast<SkyMapFrameCall>(0x727B60)(rect, packedColor);
}

void __cdecl Hooks::MapGridDrawHook(const CRect* rect, uint32_t packedColor) {
    using SkyGridDrawCall = void(__cdecl*)(const CRect*, uint32_t);
    const SkyGridDrawCall orig = reinterpret_cast<SkyGridDrawCall>(0x727B60);
    CRect r = {};
    bool thinX = false;
    float a0 = 0.0f, a1 = 0.0f, c = 0.0f;
    int first = 0, last = 0, i = 0;
    uint32_t alpha = 0;

    if (IsBadMapCoord(rect->left) || IsBadMapCoord(rect->right) ||
        IsBadMapCoord(rect->top) || IsBadMapCoord(rect->bottom)) {
        return;
    }

    r = *rect;
    if (r.left > r.right) std::swap(r.left, r.right);
    if (r.top > r.bottom) std::swap(r.top, r.bottom);
    r.left = ClampMapCoord(r.left);
    r.right = ClampMapCoord(r.right);
    r.top = ClampMapCoord(r.top);
    r.bottom = ClampMapCoord(r.bottom);

    thinX = (r.right - r.left) < (r.bottom - r.top);
    a0 = thinX ? r.left : r.top;
    a1 = thinX ? r.right : r.bottom;
    if (Map::skyMapGridThickness > 0.0f) {
        c = (a0 + a1) * 0.5f;
        a0 = c - Map::skyMapGridThickness * 0.5f;
        a1 = c + Map::skyMapGridThickness * 0.5f;
    }

    if (Map::skyMapGridFollowCursor && !Map::PadInUse() &&
        FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP &&
        FrontEndMenuManager.m_nMousePosX >= 0 && FrontEndMenuManager.m_nMousePosX < SCREEN_WIDTH &&
        FrontEndMenuManager.m_nMousePosY >= 0 && FrontEndMenuManager.m_nMousePosY < SCREEN_HEIGHT &&
        !(FrontEndMenuManager.m_nMousePosX == 0 && FrontEndMenuManager.m_nMousePosY == 0)) {
        const int w = (std::max)(1, static_cast<int>(a1 - a0 + 0.5f));
        const int m = thinX ? FrontEndMenuManager.m_nMousePosX : FrontEndMenuManager.m_nMousePosY;
        const float s = static_cast<float>(m - w / 2);
        CRect q = r;
        if (thinX) { q.left = s; q.right = s + w; }
        else       { q.top = s;  q.bottom = s + w; }
        orig(&q, packedColor);
        return;
    }

    first = static_cast<int>(std::floor(a0));
    last = static_cast<int>(std::ceil(a1)) - 1;
    if (last < first || last - first > 16) {
        orig(&r, packedColor);
        return;
    }

    alpha = packedColor >> 24;
    for (i = first; i <= last; ++i) {
        const float lo = (std::max)(a0, static_cast<float>(i));
        const float hi = (std::min)(a1, static_cast<float>(i) + 1.0f);
        const float coverage = hi - lo;
        const uint32_t a = static_cast<uint32_t>(alpha * coverage + 0.5f);
        CRect q = r;

        if (coverage <= 0.0f || !a) continue;
        if (thinX) { q.left = static_cast<float>(i); q.right = static_cast<float>(i) + 1.0f; }
        else       { q.top = static_cast<float>(i);  q.bottom = static_cast<float>(i) + 1.0f; }
        orig(&q, (packedColor & 0x00FFFFFFu) | (a << 24));
    }
}

bool __cdecl Hooks::LegendKeyHook() {
    if (FrontEndMenuManager.n_nMenuSystemPanelId != -99)
        return false;

    if (Input::HasPadInHands())
        return CPad::GetPad(0)->NewState.ButtonCross && !CPad::GetPad(0)->OldState.ButtonCross;

    return CPad::NewKeyState.standardKeys['L'] && !CPad::OldKeyState.standardKeys['L'];
}

void Hooks::PadUpdateHook() {
    CPlayerPed* player = nullptr;
    CPad* pad = nullptr;
    int slot = 0;
    bool circleDown = false;

    v249PadUpdateHook.call<void>();

    if (FrontEndMenuManager.m_bMenuActive ||
        FrontEndMenuManager.m_bSaveMenuActive ||
        FrontEndMenuManager.m_bGameNotLoaded)
        return;

    player = FindPlayerPed();
    if (!player)
        return;

    slot = static_cast<int>(player->m_nSelectedWepSlot);
    if (slot < 0 || slot >= 13)
        return;

    if (player->m_aWeapons[slot].m_eWeaponType != 43)
        return;
    if (!Input::HasPadInHands() || HelpPrompts::GetLiveControllerLayout() != 2)
        return;

    pad = CPad::GetPad(0);
    if (!pad)
        return;

    circleDown = pad->NewState.ButtonCircle != 0;
    if (circleDown && pad->NewState.RightShoulder2 == 0) {
        pad->NewState.RightShoulder2 = 255;
    }
}

const plugin::char_t* __fastcall Hooks::MenuEntryTextGetHook(CText* text, void*, const char* key) {
    const auto* nativeDelete = NativePages::DeletePageText(key);
    CMenuScreen* controllerScreens = nullptr;

    if (nativeDelete)
        return nativeDelete;

    if (SkyUI::modLoader &&
        FrontEndMenuManager.m_nCurrentMenuPage == SkyUI::MENUPAGE_MODLOADER &&
        key) {
        for (const auto& entry : SkyUI::kModLoaderKeyTranslations) {
            if (!std::strcmp(key, entry.nativeKey))
                return GXTConfig::Get(entry.translatedKey);
        }
    }

    if (key && std::strcmp(key, "FEC_RED") == 0 &&
        FrontEndMenuManager.m_nCurrentMenuPage == SkyUI::MENUPAGE_CONTROLLER_PS2) {
        controllerScreens = *reinterpret_cast<CMenuScreen**>(0x576B38);
        if (controllerScreens &&
            controllerScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nAction ==
                SkyUI::MENUACTION_SKYUI_CONTROLLER_TYPE) {
            return GXTConfig::Get("SK_CPAD");
        }
    }

    if (GXTConfig::IsOwnedKey(key)) {
        return GXTConfig::Get(key);
    }

    return text->Get(key);
}

void Hooks::ProcessMenuStringMidHook(plugin::patch::RegPack& regs) {
    auto* menu = reinterpret_cast<CMenuManager*>(regs.ebp);
    const int32_t i = *reinterpret_cast<int32_t*>(regs.esp + 0x130 - 0x10C);
    CMenuScreen* screens = nullptr;
    const char* key = nullptr;

    if (SkyUI::modLoader && menu->m_nCurrentMenuPage == SkyUI::MENUPAGE_MODLOADER) {
        if (i < 0 || i >= NUM_ENTRIES)
            return;

        screens = *reinterpret_cast<CMenuScreen**>(0x576B38);
        if (!screens)
            return;

        key = screens[SkyUI::MENUPAGE_MODLOADER].m_aEntries[i].m_EntryName;
        for (const auto& entry : SkyUI::kModLoaderKeyTranslations) {
            if (!std::strcmp(key, entry.nativeKey)) {
                regs.esi = reinterpret_cast<uintptr_t>(GXTConfig::Get(entry.translatedKey));
                return;
            }
        }
        return;
    }

    if (!SkyUI::KnownMenu(menu))
        return;
    if (const auto* str = MenuScreens::ProcessOptionStrings(menu, i))
        regs.esi = reinterpret_cast<uintptr_t>(str);
}

void Hooks::ProcessMenuValueMidHook(plugin::patch::RegPack& regs) {
    auto* menu = reinterpret_cast<CMenuManager*>(regs.ebp);
    const int32_t page = menu->m_nCurrentMenuPage;
    int32_t modLoaderEntry = 0, i = 0, action = 0;
    bool languageValue = false, controllerValue = false, graphicsAspectValue = false;

    if (page == SkyUI::MENUPAGE_MODLOADER) {
        if (regs.esi == 0) {
            modLoaderEntry = *reinterpret_cast<int32_t*>(regs.esp + 0x24);
            if (const char* fallback = NativePages::GetModLoaderConfigFallbackValue(menu, modLoaderEntry)) {
                regs.esi = reinterpret_cast<uintptr_t>(fallback);
            }
        }
        return;
    }

    if (SkyUI::SettingsActive())
        return;

    if (page != MENUPAGE_DISPLAY_SETTINGS &&
        page != SkyUI::MENUPAGE_CONTROLLER_PS2 &&
        page != MENUPAGE_DISPLAY_ADVANCED)
        return;

    i = *reinterpret_cast<int32_t*>(regs.esp + 0x24);
    if (i < 0 || i >= NUM_ENTRIES)
        return;

    action = aScreens[page].m_aEntries[i].m_nAction;
    languageValue = (page == MENUPAGE_DISPLAY_SETTINGS && action == SkyUI::MENUACTION_CHANGELANG);
    controllerValue = (page == SkyUI::MENUPAGE_CONTROLLER_PS2 &&
        (action == SkyUI::MENUACTION_CONTROLLER_CONFIG ||
         action == SkyUI::MENUACTION_CONTROLLER_DISPLAY ||
         action == SkyUI::MENUACTION_CONTROLLER_VIBRATION ||
         action == SkyUI::MENUACTION_SKYUI_CONTROLLER_TYPE));
    graphicsAspectValue = (page == MENUPAGE_DISPLAY_ADVANCED && action == SkyUI::MENUACTION_SKYUI_ASPECT);

    if (languageValue || controllerValue || graphicsAspectValue)
        regs.esi = reinterpret_cast<uintptr_t>(MenuScreens::ProcessOptionStrings(menu, i));
}

void __cdecl Hooks::CaptureControlsActionLabelHook(float x, float y, const char* text) {
    std::string actionName;
    size_t first = 0, last = 0;

    if (FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_KEYBOARD_CONTROLS && text) {
        actionName = text;
        first = actionName.find_first_not_of(" \t\r\n");
        if (first != std::string::npos) {
            last = actionName.find_last_not_of(" \t\r\n");
            actionName = actionName.substr(first, last - first + 1);
            for (char& ch : actionName) {
                if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - ('a' - 'A'));
            }
            if (actionName == "BACK") return;
        }
    }
    if (text && controlsLabelCountV6 < 64) {
        auto& label = controlsLabelsV6[controlsLabelCountV6++];
        label.x = x;
        label.y = y;
        label.text = text;
    }

    CFont::SetEdge(2);
    CFont::SetDropColor(CRGBA(0, 0, 0, 255));
    CFont::PrintString(x, y, text);
}

void __cdecl Hooks::DrawControlsSelectedRowHook(CRect const& rect, CRGBA const& col) {
    CRect paddedRect = rect;
    const float verticalPadding = ScaleY(Settings::menuHooksLayout.controlsRowPaddingY);
    const float centerY = (rect.top + rect.bottom) * 0.5f;
    int selectedIndex = -1;
    float bestDistance = 100000.0f;
    unsigned int i = 0;

    paddedRect.top -= verticalPadding;
    paddedRect.bottom += verticalPadding;
    if (paddedRect.bottom <= paddedRect.top) {
        paddedRect = rect;
    }

    CSprite2d::DrawRect(paddedRect, CRGBA(215, 146, 24, 255));

    for (i = 0; i < controlsLabelCountV6; ++i) {
        float distance = controlsLabelsV6[i].y - centerY;
        if (distance < 0.0f)
            distance = -distance;
        if (distance < bestDistance) {
            bestDistance = distance;
            selectedIndex = static_cast<int>(i);
        }
    }

    if (selectedIndex >= 0 && bestDistance <= 18.0f) {
        const auto& label = controlsLabelsV6[selectedIndex];
        CFont::SetScale(ScaleX(Settings::menuHooksLayout.controlsRowLabelScale.x), ScaleY(Settings::menuHooksLayout.controlsRowLabelScale.y));
        CFont::SetFontStyle(2);
        CFont::SetEdge(2);
        CFont::SetDropColor(CRGBA(0, 0, 0, 255));
        CFont::SetDropShadowPosition(0);
        CFont::PrintString(label.x, label.y, label.text);
    }

    controlsLabelCountV6 = 0;
}

void __fastcall Hooks::DrawTripSkipSpriteHook(CSprite2d* sprite, uint32_t, CRect const& rect, CRGBA const& col) {
    SkyRenderStateGuard renderState;
    float x = 0.0f, y = 0.0f, w = 0.0f, h = 0.0f;

    if (!ImgLoader::skipHigh.m_pTexture || !ImgLoader::skipIcon.m_pTexture) {
        sprite->Draw(rect, col);
        return;
    }

    x = rect.left;
    y = rect.top;
    w = (rect.right - rect.left) / 2;
    h = (rect.bottom - rect.top) / 2;

    ImgLoader::skipHigh.Draw(CRect(x, y, x + w, y + h), col);
    ImgLoader::skipHigh.Draw(CRect(x + w + w, y, x + w, y + h), col);
    ImgLoader::skipHigh.Draw(CRect(x, y + h + h, x + w, y + h), col);
    ImgLoader::skipHigh.Draw(CRect(x + w + w, y + h + h, x + w, y + h), col);

    if (FLASH_ITEM(1000, 500))
        ImgLoader::skipIcon.Draw(x + (w * 1.15f), y + (h * 0.775f), w * 0.425f, h * 0.425f, col);
}

#endif

#if defined(GTASA)

static bool IsNativeDialogOkConfirmed(CMenuManager* _this) {
    CPad* p = CPad::GetPad(0);
    const bool click = p && !p->NewMouseControllerState.lmb && p->OldMouseControllerState.lmb && _this->m_bShowMouse;
    const float mx = static_cast<float>(_this->m_nMousePosX);
    const float my = static_cast<float>(_this->m_nMousePosY);
    const bool overOk = click &&
        mx >= SCREEN_WIDTH * 0.5f - ScaleX(Settings::menuHooksLayout.dialogOkHalfWidth) &&
        mx <= SCREEN_WIDTH * 0.5f + ScaleX(Settings::menuHooksLayout.dialogOkHalfWidth) &&
        my >= ScaleY(Settings::menuHooksLayout.dialogOkYRange.x) && my <= ScaleY(Settings::menuHooksLayout.dialogOkYRange.y);

    return Input::GetEnter() || Input::GetEsc() || Input::GetEscGamePadOnly() || overOk;
}

void __fastcall Hooks::UserInputHook(CMenuManager* _this, uint32_t) {
    CPad* p = nullptr;
    bool leftClick = false;
    float mx = 0.0f, my = 0.0f;
    int32_t i = 0, tab = 0, targetPage = 0;

    // SKYUI_V233: START shutdown owns this input frame.
    if (SkyUI::menuState == SkyUI::STATE_CLOSING) {
        return;
    }
    // SKYUI_GALLERY_V211: prevent a native YES/NO/OK after global START.
    if (_this->m_bShutDownFrontEndRequested) {
        return;
    }

    if (NativePages::IsPhotoRemovedPage(_this)) {
        if (IsNativeDialogOkConfirmed(_this)) {
            AudioEngine.ReportFrontendAudioEvent(SkyUI::FE_SOUND_ENTER, 0.0f, 1.0f);
            _this->SwitchToNewScreen(SkyUI::MENUPAGE_GALLERY);
            SkyUI::currentInput = SkyUI::INPUT_STANDARD;
            Gallery::scanGalleryPhotos = true;
            SkyUI::ClearInput();
        }
        return;
    }

    if (NativePages::IsCameraSuccessPage(_this)) {
        if (IsNativeDialogOkConfirmed(_this)) {
            AudioEngine.ReportFrontendAudioEvent(SkyUI::FE_SOUND_ENTER, 0.0f, 1.0f);
            Gallery::ResetCameraPreviewState();
            SkyUI::ChangeState(SkyUI::STATE_CLOSING);
            _this->RequestFrontEndShutDown();
            SkyUI::ClearInput();
        }
        return;
    }

    if (NativePages::IsDeletePage(_this)) {
        if (Input::GetEsc()) {
            AudioEngine.ReportFrontendAudioEvent(SkyUI::FE_SOUND_BACK, 0.0f, 1.0f);
            NativePages::deleteYesPressed = false;
            NativePages::deleteScope = 0;
            Gallery::galleryDeleteTargetPath.clear();

            if (_this->m_nCurrentMenuPage == NativePages::deleteTestPageId) {
                _this->SwitchToNewScreen(NativePages::deleteChoicePageId);
            } else {
                _this->SwitchToNewScreen(SkyUI::MENUPAGE_GALLERY);
                SkyUI::currentInput = SkyUI::INPUT_STANDARD;
                Gallery::scanGalleryPhotos = true;
            }
            SkyUI::ClearInput();
            return;
        }

        if (Input::GetUp() || Input::GetDown()) {
            const int previous = _this->m_nCurrentMenuEntry;
            const int next = previous == NativePages::deleteYesRow ? NativePages::deleteNoRow : NativePages::deleteYesRow;
            _this->m_nCurrentMenuEntry = next;
            _this->m_nHoverOption = next;
            AudioEngine.ReportFrontendAudioEvent(SkyUI::FE_SOUND_SWITCH, 0.0f, 1.0f);
            return;
        }
        if (_this->m_bShowMouse && Input::GetLMB() && _this->m_nMousePosY >= ScaleY(Settings::menuHooksLayout.footerGuardY))
            return;
        _this->UserInput();
        return;
    }

    if (_this->m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY &&
        SkyUI::currentInput == SkyUI::INPUT_STANDARD && Gallery::galleryConsumeNativeInputFrame)
        return;

    if (SkyUI::saveTabInputBlockedFrame && SkyUI::IsSkySavePicker(_this))
        return;

    if (_this->m_nCurrentMenuPage == SkyUI::MENUPAGE_MODLOADER &&
        SkyUI::modLoaderTabHitboxesValid &&
        _this->m_bShowMouse) {
        p = CPad::GetPad(0);
        leftClick = p->NewMouseControllerState.lmb && !p->OldMouseControllerState.lmb;
        if (leftClick) {
            mx = static_cast<float>(_this->m_nMousePosX);
            my = static_cast<float>(_this->m_nMousePosY);
            for (i = 0; i < SkyUI::modLoaderVisibleTabCount; ++i) {
                const CRect& rect = SkyUI::modLoaderTabHitboxes[i];
                if (mx > rect.left && mx < rect.right && my > rect.top && my < rect.bottom) {
                    SkyUI::modLoaderPendingTab = SkyUI::modLoaderVisibleTabIds[i];
                    SkyUI::modLoaderReturnPending = false;
                    SkyUI::ClearInput();
                    break;
                }
            }
        }
    }

    if (SkyUI::modLoaderPendingTab != -1 && _this->m_nCurrentMenuPage == SkyUI::MENUPAGE_MODLOADER) {
        tab = SkyUI::modLoaderPendingTab;
        SkyUI::modLoaderPendingTab = -1;
        SkyUI::modLoaderReturnPending = false;
        targetPage = MENUPAGE_NEW_GAME;

        switch (tab) {
            case SkyUI::TAB_SAV: targetPage = MENUPAGE_NEW_GAME; break;
            case SkyUI::TAB_CON: targetPage = SkyUI::tabs.at(SkyUI::TAB_CON).targetPage; break;
            case SkyUI::TAB_AUD: targetPage = MENUPAGE_SOUND_SETTINGS; break;
            case SkyUI::TAB_DIS: targetPage = MENUPAGE_DISPLAY_SETTINGS; break;
            case SkyUI::TAB_GRA:
                if (SkyUI::skyOgTab) return;
                targetPage = MENUPAGE_DISPLAY_ADVANCED;
                break;
            default:
                if (tab < 0 || static_cast<size_t>(tab) >= SkyUI::tabs.size()) return;
                targetPage = SkyUI::tabs.at(tab).targetPage;
                if (targetPage == MENUPAGE_NONE) return;
                break;
        }

        SkyUI::menuSettings.active = false;
        SkyUI::settingsNavigation.Reset();
        SkyUI::currentTab = static_cast<uint8_t>(tab);
        SkyUI::currentInput = SkyUI::INPUT_STANDARD;
        _this->m_bStandardInput = true;
        _this->SwitchToNewScreen(targetPage);
        _this->m_nCurrentMenuEntry = 0;
        _this->m_nHoverOption = 0;
        SkyUI::previousMenuPage = targetPage;
        SkyUI::previousMenuEntry = -1;
        SkyUI::justEnteredTab = true;
        SkyUI::ClearInput();
        AudioEngine.ReportFrontendAudioEvent(SkyUI::FE_SOUND_ENTER, 0.0f, 1.0f);
        return;
    }

    if (SkyUI::modLoaderReturnPending &&
        _this->m_nCurrentMenuPage == SkyUI::MENUPAGE_MODLOADER &&
        (Input::GetEsc() || Input::GetEscGamePadOnly())) {
        SkyUI::modLoaderReturnPending = false;
        SkyUI::currentTab = SkyUI::TAB_SAV;
        SkyUI::currentInput = SkyUI::INPUT_STANDARD;
        _this->m_bStandardInput = true;
        _this->SwitchToNewScreen(MENUPAGE_NEW_GAME);
        AudioEngine.ReportFrontendAudioEvent(SkyUI::FE_SOUND_BACK, 0.0f, 1.0f);
        _this->m_nCurrentMenuEntry = 0;
        SkyUI::menuSettings.active = false;
        SkyUI::settingsNavigation.Reset();
        SkyUI::ClearInput();
        return;
    }

    if (_this->m_nCurrentMenuPage == SkyUI::MENUPAGE_CONTROLLER_PS2 &&
        !SkyUI::SettingsActive() &&
        SkyUI::currentInput == SkyUI::INPUT_STANDARD &&
        SkyUI::prefsConfigSetup != PAD_IV_CONTROLS_MODE) {
        p = CPad::GetPad(0);
        if (!p->NewState.ButtonTriangle && p->OldState.ButtonTriangle) {
            MenuNav::EscTab(_this);
            SkyUI::ClearInput();
            return;
        }
        if (p->NewState.ButtonCircle || p->OldState.ButtonCircle) {
            return;
        }
    }

    if (!SkyUI::KnownMenu(_this)) {
        _this->UserInput();
        return;
    }
    if (!SkyUI::SettingsActive() && SkyUI::currentInput == SkyUI::INPUT_STANDARD) {
        if (Input::GetEsc() || Input::GetEscGamePadOnly() || MenuNav::GetCheckHoverForStandardInput(_this)) {
            SkyMapDragInputMask skyMapDragMask(_this);
            SkyNativeWheelMask skyNativeWheelMask(_this);
            _this->UserInput();
        }
    }
}

#endif

void Hooks::OnInitRw() {
    SkyUI::LoadSettings();
    SkyUI::InitAfterRw();
}

void Hooks::OnShutdownRw() {
    SkyUI::Shutdown();
}

void Hooks::OnGameProcess() {
#ifdef GTASA
    static bool v249InstallAttempted = GetPrivateProfileIntA("DIAG", "SkipPadHook", 0, Settings::iniPath.c_str()) != 0;
    const DWORD now = GetTickCount();
    const CPad* pad = CPad::GetPad(0);
    const bool inGameplay =
        !FrontEndMenuManager.m_bMenuActive &&
        !FrontEndMenuManager.m_bSaveMenuActive &&
        !FrontEndMenuManager.m_bGameNotLoaded;
    bool controllerActive = false, pcSecondary = false, controllerSecondary = false, primary = false;
    int layout = 0;

    if (!v249InstallAttempted) {
        v249InstallAttempted = true;
        v249PadUpdateHook = safetyhook::create_inline(
            reinterpret_cast<void*>(0x541DD0),
            Hooks::PadUpdateHook
        );
    }

    if (!inGameplay || !pad || !Input::CameraHeld()) {
        Gallery::cameraSecondaryLatched = false;
    } else {
        SampleSecondaryCameraInput(pad, controllerActive, layout, controllerSecondary, pcSecondary);
        pcSecondary = !controllerActive && pcSecondary;

        primary = controllerActive
            ? (layout == 1 ? pad->NewState.ButtonCircle != 0 : pad->NewState.RightShoulder2 != 0)
            : pad->NewMouseControllerState.lmb != 0;

        if (controllerActive && controllerSecondary) {
            Gallery::cameraSecondaryLatched = true;
            Gallery::cameraSecondaryLatchTick = now;
        } else if (primary) {
            Gallery::cameraSecondaryLatched = false;
        } else if (pcSecondary) {
            Gallery::cameraSecondaryLatched = true;
            Gallery::cameraSecondaryLatchTick = now;
        } else if (Gallery::cameraSecondaryLatched &&
                   static_cast<DWORD>(now - Gallery::cameraSecondaryLatchTick) > 400) {
            Gallery::cameraSecondaryLatched = false;
        }
    }

    if (!Gallery::cameraPreviewPending ||
        Gallery::cameraPreviewActive ||
        Gallery::cameraPreviewStartupRequested ||
        FrontEndMenuManager.m_bMenuActive ||
        FrontEndMenuManager.m_bSaveMenuActive ||
        FrontEndMenuManager.m_bGameNotLoaded ||
        FrontEndMenuManager.m_bShutDownFrontEndRequested) {
        return;
    }

    Gallery::cameraPreviewStartupRequested = true;
    Gallery::cameraPreviewOpenedFrontend = true;
    FrontEndMenuManager.RequestFrontEndStartUp();
#endif
}

void Hooks::OnProcessBefore(CMenuManager* _this) {
#ifdef GTASA
    const CPad* pad = nullptr;
    CPad* mutPad = nullptr;
    bool pressedConfirm = false, cancel = false, onSavePicker = false, mouseDown = false, insideFooter = false, footerOwnsPointer = false;
    int row = 0, hoveredTab = -1;
    int32_t requestedTab = -1, i = 0;
    float mx = 0.0f, my = 0.0f, newMx = 0.0f, newMy = 0.0f;

    Map::PadZoomBeforeProcess(_this);
    Map::ApplyWsfHooks(_this->m_bMenuActive && _this->m_nCurrentMenuPage == MENUPAGE_MAP &&
        Map::skyMapZoomEnabled && Map::skyMapZoomOwnInput &&
        (Map::skyMapZoomUnhookWsf == 1 || (Map::skyMapZoomUnhookWsf == 2 && !Map::PadInUse())));

    NativePages::deleteYesPressed = false;
    NativePages::ClampDeleteSelection(_this);
    if (NativePages::IsCameraSuccessPage(_this) || NativePages::IsPhotoRemovedPage(_this)) {
        MenuNav::UpdateMouse(_this);
    }
    if (NativePages::IsDeletePage(_this)) {
        pad = CPad::GetPad(0);
        pressedConfirm = Input::GetEnter() || (pad && !pad->NewMouseControllerState.lmb && pad->OldMouseControllerState.lmb);
        cancel = Input::GetEsc() || Input::GetEscGamePadOnly();
        row = _this->m_nCurrentMenuEntry;
        if (pressedConfirm && !cancel) {
            if (_this->m_nCurrentMenuPage == NativePages::deleteChoicePageId) {
                if (row == NativePages::deleteNoRow) NativePages::deleteScope = 0;
                if (row == NativePages::deleteYesRow) NativePages::deleteScope = 1;
            } else if (row == NativePages::deleteYesRow) {
                NativePages::deleteYesPressed = true;
            }
        }
    }

    if (SkyUI::IsSkySavePicker(_this) && (Input::GetEsc() || Input::GetEscGamePadOnly())) {
        SkyUI::saveTabPendingNavigation = SkyUI::TAB_SAV;
    }

    if (SkyUI::saveTabPendingNavigation >= 0) {
        requestedTab = SkyUI::saveTabPendingNavigation;
        SkyUI::saveTabPendingNavigation = -1;
        SkyUI::saveTabHitboxesValid.fill(false);
        SkyUI::saveTabCapturedMouse = -1;
        SkyUI::saveTabInputBlockedFrame = false;

        if (SkyUI::IsSkySavePicker(_this) &&
            requestedTab >= 0 && requestedTab < SkyUI::NUM_TABS &&
            Renderer::IsTabAvailable(_this, requestedTab)) {
            SkyUI::saveMenuActive = false;
            _this->m_bSaveMenuActive = false;
            SkyUI::menuActive = true;
            _this->m_bMenuActive = true;
            _this->m_bShutDownFrontEndRequested = false;

            SkyUI::menuSettings.active = false;
            SkyUI::settingsNavigation.Reset();

            SkyUI::currentTab = static_cast<uint8_t>(requestedTab);
            SkyUI::currentInput = SkyUI::INPUT_STANDARD;
            _this->m_bStandardInput = true;
            _this->SwitchToNewScreen(SkyUI::tabs[requestedTab].targetPage);
            _this->m_nCurrentMenuEntry = 0;
            _this->m_nHoverOption = 0;
            SkyUI::previousMenuPage = _this->m_nCurrentMenuPage;
            SkyUI::previousMenuEntry = -1;
            SkyUI::justEnteredTab = true;
            AudioEngine.ReportFrontendAudioEvent(SkyUI::FE_SOUND_ENTER, 0.0f, 1.0f);
            SkyUI::ClearInput();
        }
    }

    onSavePicker = SkyUI::IsSkySavePicker(_this);
    SkyUI::saveTabInputBlockedFrame = false;
    if (!onSavePicker) {
        SkyUI::saveTabCapturedMouse = -1;
        SkyUI::saveTabDebugPageSeen = false;
    } else {
        if (!SkyUI::saveTabDebugPageSeen) {
            SkyUI::saveTabDebugPageSeen = true;
        }

        mutPad = CPad::GetPad(0);
        mouseDown = mutPad->NewMouseControllerState.lmb != 0;
        mx = static_cast<float>(_this->m_nMousePosX);
        my = static_cast<float>(_this->m_nMousePosY);
        newMx = static_cast<float>(_this->m_nMouseTempPosX);
        newMy = static_cast<float>(_this->m_nMouseTempPosY);

        for (i = 0; i < SkyUI::NUM_TABS; ++i) {
            if (!SkyUI::saveTabHitboxesValid[i] || !Renderer::IsTabAvailable(_this, i))
                continue;
            const CRect& r = SkyUI::saveTabHitboxes[i];
            const float marginX = ScaleX(Settings::menuHooksLayout.saveTabHitMargin.x);
            const float marginY = ScaleY(Settings::menuHooksLayout.saveTabHitMargin.y);
            const bool hitCurrent = mx >= r.left - marginX && mx <= r.right + marginX && my >= r.top - marginY && my <= r.bottom + marginY;
            const bool hitLatest = newMx >= r.left - marginX && newMx <= r.right + marginX && newMy >= r.top - marginY && newMy <= r.bottom + marginY;
            if (hitCurrent || hitLatest) {
                hoveredTab = i;
                break;
            }
        }

        insideFooter =
            (my >= ScaleY(Settings::menuHooksLayout.saveFooterYRange.x) && my <= ScaleY(Settings::menuHooksLayout.saveFooterYRange.y)) ||
            (newMy >= ScaleY(Settings::menuHooksLayout.saveFooterYRange.x) && newMy <= ScaleY(Settings::menuHooksLayout.saveFooterYRange.y));

        if (SkyUI::saveTabCapturedMouse != -1) {
            SkyUI::saveTabInputBlockedFrame = true;
            if (!mouseDown) {
                if (SkyUI::saveTabCapturedMouse >= 0 && hoveredTab == SkyUI::saveTabCapturedMouse) {
                    SkyUI::saveTabPendingNavigation = SkyUI::saveTabCapturedMouse;
                }
                SkyUI::saveTabCapturedMouse = -1;
            }
        } else if (mouseDown && (hoveredTab >= 0 || insideFooter)) {
            SkyUI::saveTabCapturedMouse = hoveredTab >= 0 ? hoveredTab : -2;
            SkyUI::saveTabInputBlockedFrame = true;
        }

        footerOwnsPointer = SkyUI::saveTabInputBlockedFrame;
        if (footerOwnsPointer) {
            SkyUI::saveTabInputBlockedFrame = true;
            SkyUI::saveTabNativePointerMasked = true;
            SkyUI::saveTabMouse = { static_cast<float>(_this->m_nMousePosX), static_cast<float>(_this->m_nMousePosY) };
            SkyUI::saveTabOldMouse = { static_cast<float>(_this->m_nMouseOldPosX), static_cast<float>(_this->m_nMouseOldPosY) };
            SkyUI::saveTabTempMouse = { static_cast<float>(_this->m_nMouseTempPosX), static_cast<float>(_this->m_nMouseTempPosY) };
            SkyUI::saveTabShowMouse = _this->m_bShowMouse;
            SkyUI::saveTabNewLmb = mutPad->NewMouseControllerState.lmb;
            SkyUI::saveTabOldLmb = mutPad->OldMouseControllerState.lmb;

            _this->m_nMousePosX = 0;
            _this->m_nMousePosY = 0;
            _this->m_nMouseOldPosX = 0;
            _this->m_nMouseOldPosY = 0;
            _this->m_nMouseTempPosX = 0;
            _this->m_nMouseTempPosY = 0;
            _this->m_bShowMouse = false;
            mutPad->NewMouseControllerState.lmb = 0;
            mutPad->OldMouseControllerState.lmb = 0;
        }
    }
#endif

    if (!SkyUI::saveMenuActive && _this->m_bSaveMenuActive) {
#ifdef GTASA
        SkyUI::saveTabHitboxesValid.fill(false);
        SkyUI::saveTabPendingNavigation = -1;
#endif
        MenuNav::SwitchTab(_this, SkyUI::TAB_SAV);
        SkyUI::saveMenuActive = true;
        if (_this->m_nCurrentMenuPage == MENUPAGE_CHOOSE_SAVE_SLOT) {
            _this->m_nCurrentMenuEntry = 0;
            _this->m_nHoverOption = 0;
        }
    }

    if (SkyUI::menuActive || SkyUI::saveMenuActive)
        SkyUI::Process(_this);
}

void Hooks::OnProcessAfter(CMenuManager* _this) {
#ifdef GTASA
    bool samePhoto = false, deleteApproved = false, deleted = false;
    int scope = 0;
    CPad* pad = nullptr;

    NativePages::ClampDeleteSelection(_this);

    if (NativePages::deleteTestPageId >= 0 &&
        _this->m_nPreviousMenuPage == NativePages::deleteTestPageId &&
        _this->m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY &&
        !Gallery::galleryDeleteTargetPath.empty()) {
        samePhoto = Gallery::currentGalleryPhoto >= 0 &&
            Gallery::currentGalleryPhoto < Gallery::numGalleryPhotos &&
            Gallery::galleryPhotos[Gallery::currentGalleryPhoto].path == Gallery::galleryDeleteTargetPath;
        deleteApproved = NativePages::deleteYesPressed && samePhoto;
        scope = NativePages::deleteScope;
        Gallery::galleryDeleteTargetPath.clear();
        NativePages::deleteYesPressed = false;
        NativePages::deleteScope = 0;
        if (deleteApproved) {
            deleted = scope == 1 ? Gallery::ProcessDeleteAll(_this) : Gallery::ProcessDeletePic(_this);
            if (deleted && NativePages::TryRegisterPhotoRemovedPage()) {
                _this->SwitchToNewScreen(NativePages::photoRemovedPageId);
                _this->m_nCurrentMenuEntry = NativePages::deleteYesRow;
                _this->m_nHoverOption = NativePages::deleteYesRow;
            }
        } else if (!samePhoto) {
            Gallery::galleryStatus = "Photograph selection changed - deletion cancelled";
        }
        _this->m_nPreviousMenuPage = SkyUI::MENUPAGE_GALLERY;
    }

    if (NativePages::deleteChoicePageId >= 0 &&
        _this->m_nPreviousMenuPage == NativePages::deleteChoicePageId &&
        _this->m_nCurrentMenuPage == SkyUI::MENUPAGE_GALLERY) {
        Gallery::galleryDeleteTargetPath.clear();
        NativePages::deleteYesPressed = false;
        NativePages::deleteScope = 0;
        _this->m_nPreviousMenuPage = SkyUI::MENUPAGE_GALLERY;
    }

    if (SkyUI::saveTabNativePointerMasked) {
        _this->m_nMousePosX = SkyUI::saveTabMouse.x;
        _this->m_nMousePosY = SkyUI::saveTabMouse.y;
        _this->m_nMouseOldPosX = SkyUI::saveTabOldMouse.x;
        _this->m_nMouseOldPosY = SkyUI::saveTabOldMouse.y;
        _this->m_nMouseTempPosX = SkyUI::saveTabTempMouse.x;
        _this->m_nMouseTempPosY = SkyUI::saveTabTempMouse.y;
        _this->m_bShowMouse = SkyUI::saveTabShowMouse;
        pad = CPad::GetPad(0);
        pad->NewMouseControllerState.lmb = SkyUI::saveTabNewLmb;
        pad->OldMouseControllerState.lmb = SkyUI::saveTabOldLmb;
        SkyUI::saveTabNativePointerMasked = false;
    }

    if (SkyUI::pendingLanguageReinit) {
        SkyUI::pendingLanguageReinit = false;
        _this->InitialiseChangedLanguageSettings(false);
    }
#endif

    if (_this->m_bMenuActive || _this->m_bSaveMenuActive) {
        if (!SkyUI::menuActive) {
            SkyUI::Clear(_this, true);
            SkyUI::menuActive = true;
        }
    } else if (SkyUI::menuActive || SkyUI::saveMenuActive) {
        SkyUI::saveMenuActive = false;
        SkyUI::menuActive = false;
        SkyUI::Clear(_this, false);
    }

#ifdef GTASA
    if (Gallery::cameraPreviewStartupRequested &&
        Gallery::cameraPreviewPending &&
        SkyUI::menuActive &&
        _this->m_bMenuActive &&
        !_this->m_bSaveMenuActive &&
        !_this->m_bShutDownFrontEndRequested) {
        SkyUI::currentTab = SkyUI::TAB_GAL;
        SkyUI::currentInput = SkyUI::INPUT_STANDARD;
        _this->m_bStandardInput = true;
        Gallery::galleryFullView = true;
        Gallery::scanGalleryPhotos = true;
        _this->SwitchToNewScreen(SkyUI::MENUPAGE_GALLERY);
        _this->m_nCurrentMenuEntry = 0;
        _this->m_nHoverOption = 0;
        SkyUI::previousMenuPage = _this->m_nCurrentMenuPage;
        SkyUI::previousMenuEntry = -1;
        SkyUI::justEnteredTab = true;
        Gallery::cameraPreviewStartupRequested = false;
        SkyUI::ClearInput();
    }
#endif
}

void Hooks::OnDrawStandardMenuBefore(CMenuManager* _this) {
#if defined(GTA3) || defined(GTAVC)
    Renderer::DrawBack(_this);
#ifdef GTA3
    int32_t y = 40;
    if (_this->m_nCurrentMenuPage == SkyUI::MENUPAGE_CONTROLLER_PS2) {
        y = 200;
    }
    plugin::patch::SetInt(0x47B41F + 4, y);
#endif
#elif defined(GTASA)
    skyMapViewportActive = false;
    if (_this->m_nCurrentMenuPage != MENUPAGE_MAP) {
        return;
    }
#endif
}

void Hooks::OnDrawStandardMenuAfter(CMenuManager* _this) {
#ifdef GTASA
    IDirect3DDevice9* dev = nullptr;
    if (NativePages::IsDeletePage(_this) || NativePages::IsCameraSuccessPage(_this) || NativePages::IsPhotoRemovedPage(_this)) {
        Renderer::DrawHeader(_this);
    }
    if (skyMapViewportActive) {
        dev = (IDirect3DDevice9*)GetD3DDevice();
        if (dev)
            dev->SetViewport(&skyMapPreviousViewport);
        skyMapViewportActive = false;
    }
#else
    SkyRenderStateGuard renderState;
    Renderer::DrawFront(_this);
#endif
}

#if defined(GTAVC)
static void OnDrawRedefinePageBefore(CMenuManager*) {
    CSprite2d::DrawRect(CRect(-5.0f, -5.0f, SCREEN_WIDTH + 5.0f, SCREEN_HEIGHT + 5.0f), CRGBA(0, 0, 0, 255));
}
#endif

#if SKYUI_HAS_SKIP_INTRO
void Hooks::SkipIntroHook(plugin::patch::RegPack& regs) {
    if (Input::GetEscGamePadOnly() || Input::GetEnter())
        regs.edx |= 1;
}
#endif

#if SKYUI_HAS_FRAME_LIMITER
static void OnProcessGameState7Before() {
    if (frameLimiterStartTime == -1000.0)
        frameLimiterStartTime = SkyUI::timer.GetTimeInMilliseconds<double>();
    frameLimiterPreviousTime = SkyUI::timer.GetTimeInMilliseconds<double>();
}

static void OnProcessGameState7After() {
    double currentTime = 0.0, deltaTime = 0.0, targetFrameDuration = 0.0, remainingTime = 0.0;

    if (!FrontEndMenuManager.m_bPrefsFrameLimiter)
        return;

    currentTime = SkyUI::timer.GetTimeInMilliseconds<double>();
    deltaTime = currentTime - frameLimiterPreviousTime;
    frameLimiterPreviousTime = currentTime;

    targetFrameDuration = 1000.0f / RsGlobal.maxFPS;
    remainingTime = targetFrameDuration - deltaTime;

    while (remainingTime > 0.0) {
        currentTime = SkyUI::timer.GetTimeInMilliseconds<double>();
        deltaTime = currentTime - frameLimiterPreviousTime;
        remainingTime = targetFrameDuration - deltaTime;
    }

    frameLimiterCounter++;
    if (SkyUI::timer.GetTimeInMilliseconds<double>() - frameLimiterStartTime >= 1000.0f) {
        frameLimiterStartTime = SkyUI::timer.GetTimeInMilliseconds<double>();
        frameLimiterCounter = 0;
    }
}
#endif

#if SKYUI_IS_LCS
static void OnLoadAllMenuTextures(CMenuManager*) {
    int32_t slot = -1;
    if (lcsSpriteLoaded)
        return;

    slot = CTxdStore::FindTxdSlot("menu");
    if (slot != -1) {
        CTxdStore::SetCurrentTxd(slot);
        SkyUI::SkinSelSprite().SetTexture("skinSel");
        CTxdStore::PopCurrentTxd();
    }
    lcsSpriteLoaded = true;
}

static void OnUnloadMenuTexturesBefore(CMenuManager*) {
    int32_t slot = -1;
    if (!lcsSpriteLoaded)
        return;

    slot = CTxdStore::FindTxdSlot("menu");
    if (slot != -1) {
        SkyUI::SkinSelSprite().Delete();
    }
    lcsSpriteLoaded = false;
}

static void OnLcsInitRw() {
    int32_t i = 0;
    std::string str;

    CLoadingScreen::sampleManager = std::make_unique<plugin::BassSampleManager>();
    CLoadingScreen::sampleManager->settings.masterVolume = [] { return SampleManager.m_nEffectsVolume; };

    for (i = 0; i < CLoadingScreen::NUM_LOAD_SAMPLES; i++) {
        str = std::format("AUDIO\\LOADING\\LOAD_{:02}.wav", i + 1);
        CLoadingScreen::sampleManager->LoadSample(GAME_PATH((char*)str.c_str()));
    }
}

static void OnLcsShutdownRw() {
    CLoadingScreen::sampleManager.reset();
}

static void OnLcsProcessScript() {
    CLoadingScreen::NewChunkLoaded();
}

static void OnLcsRetryLoadFile() {
    CLoadingScreen::Continue();
}

void __cdecl Hooks::DrawLoadingScreenHook(const char*, const char*, const char*) {
    CLoadingScreen::NewChunkLoaded();
}

void __fastcall Hooks::FadeHook(CSprite2d*, void*, CRect const& rect, CRGBA const& c1, CRGBA const&, CRGBA const&, CRGBA const&) {
    CSprite2d::DrawRect(rect, CRGBA(0, 0, 0, c1.a));
}

void __cdecl Hooks::ChangeBackgroundHook() {
    CMenuManager* _this = &FrontEndMenuManager;
    uint8_t prev = MENUSPRITE_FINDGAME;
    uint8_t curr = MENUSPRITE_FINDGAME;

    switch (_this->m_nPreviousMenuPage) {
        case MENUPAGE_SKIN_SELECT: prev = MENUSPRITE_PLAYERSET; break;
    }
    switch (_this->m_nCurrentMenuPage) {
        case MENUPAGE_SKIN_SELECT: curr = MENUSPRITE_PLAYERSET; break;
    }

    plugin::patch::SetUChar(0x47A61D + 1, prev);
    plugin::patch::SetUChar(0x47A740 + 1, curr);
}
#endif

#if defined(GTASA)
static void RedirectVerifiedCalls(const uintptr_t* addresses, size_t count, uintptr_t expectedTarget, void* hookFn) {
    size_t i = 0;
    const uint8_t* instr = nullptr;
    int32_t relative = 0;
    uintptr_t target = 0;

    for (i = 0; i < count; ++i) {
        instr = reinterpret_cast<const uint8_t*>(addresses[i]);
        relative = *reinterpret_cast<const int32_t*>(addresses[i] + 1);
        target = static_cast<uintptr_t>(static_cast<intptr_t>(addresses[i] + 5) + relative);
        if (instr[0] != 0xE8 || target != expectedTarget) {
            return;
        }
    }
    for (i = 0; i < count; ++i) {
        plugin::patch::RedirectCall(addresses[i], hookFn);
    }
}
#endif

#if defined(GTA3)
void Hooks::MenuHooksIII() {
    static uint8_t boundcol[] = { 255, 255, 255, 255 };
    static float redefineVal = 0.5f;

    // No green bar & no stock header draw
    plugin::patch::Nop(0x47C597, 5);
    plugin::patch::Nop(0x47AF76, 5);

    // Frontend text & layout hooks
    plugin::patch::RedirectCall(0x47B132, Hooks::DrawActionHook);
    plugin::patch::RedirectCall(0x484F3A, Hooks::DrawBriefsHook);
    plugin::patch::RedirectCall(0x47C666, Hooks::DrawLeftStringHook);
    plugin::patch::RedirectCall(0x47C74C, Hooks::DrawRightStringHook);
    plugin::patch::SetUChar(0x47DA11 + 6, 255);

    // Stats / help text / sliders suppression
    plugin::patch::Nop(0x47AE6F, 7);
    plugin::patch::Nop(0x4827AE, 5);
    plugin::patch::Nop(0x47F107, 7);
    plugin::patch::RedirectJump(0x47CA11, (void*)0x47D9B9);

    // Redefine controls page & skin setup
    plugin::patch::Nop(0x4813DB, 5);
    plugin::patch::SetFloat(0x5F36D4, 50.0f);
    plugin::patch::SetFloat(0x5F3968, 118.0f);
    plugin::patch::SetInt(0x481990 + 1, 0x31 + 0x8);
    plugin::patch::SetInt(0x481997 + 1, 0x36 + 0x8);

    plugin::patch::SetUChar(0x489D02 + 1, boundcol[0]);
    plugin::patch::SetUChar(0x489D00 + 1, boundcol[1]);
    plugin::patch::SetUChar(0x489CFE + 1, boundcol[2]);
    plugin::patch::SetUChar(0x489F32 + 1, boundcol[0]);
    plugin::patch::SetUChar(0x489F30 + 1, boundcol[1]);
    plugin::patch::SetUChar(0x489F2E + 1, boundcol[2]);

    plugin::patch::RedirectCall(0x4817D0, Hooks::RedefineControlsRectHook);
    plugin::patch::Nop(0x489FEB, 5);
    plugin::patch::Nop(0x48A051, 5);

    plugin::patch::Nop(0x4876F7, 5);
    plugin::patch::Nop(0x487D85, 5);
    plugin::patch::SetInt(0x47FB6C + 1, 0x2E + 0x14);
    plugin::patch::SetInt(0x47FB79 + 4, 0x39 + 0x14);
    plugin::patch::SetInt(0x47FB81 + 1, 0x2F + 0x14);
    plugin::patch::SetPointer({ 0x48185E + 0x2, 0x48184D + 0x2 }, &redefineVal);

    plugin::patch::Nop(0x4809B9, 7);
    plugin::patch::Nop(0x4809D3, 10);
    plugin::patch::Nop(0x481010, 5);
    plugin::patch::Nop(0x47F3E8, 5);
    plugin::patch::Nop(0x47AAFC, 7);
    plugin::patch::RedirectJump(0x47AAF5, (void*)0x47AB10);
    plugin::patch::SetChar(0x4871FD + 6, -1);
    plugin::patch::Nop(0x4871D9, 7);
    plugin::patch::Nop(0x487277, 5);
    plugin::patch::Nop(0x47F292, 7);

#if SKYUI_IS_LCS
    {
        static uint8_t colSelected[] = { HUD_COLOUR_WHITE, 255 };
        static uint8_t col[] = { HUD_COLOUR_LCS_MENU, 255 };
        static uint8_t colDisabled[] = { HUD_COLOUR_LCS_GREY, 255 };

        plugin::patch::SetUChar(0x47B404 + 1, 0);
        plugin::patch::SetUChar(0x47B39B + 1, 0);
        plugin::patch::SetUChar(0x47B2B7 + 1, 0);
        plugin::patch::SetUChar(0x47B32F + 1, 0);
        plugin::patch::SetUChar(0x47B167 + 1, 0);
        plugin::patch::SetUChar(0x47B1D3 + 1, 0);
        plugin::patch::SetUChar(0x48270A + 1, 0);

        plugin::patch::SetFloat(0x47B415 + 6, CONSOLE_MENU_SCALE_X);
        plugin::patch::SetFloat(0x47B406 + 6, CONSOLE_MENU_SCALE_Y);
        plugin::patch::SetFloat(0x47B3AC + 6, CONSOLE_MENU_SCALE_X);
        plugin::patch::SetFloat(0x47B39D + 6, CONSOLE_MENU_SCALE_Y);
        plugin::patch::SetFloat(0x47B2C8 + 6, CONSOLE_MENU_SCALE_X);
        plugin::patch::SetFloat(0x47B2B9 + 6, CONSOLE_MENU_SCALE_Y);
        plugin::patch::SetFloat(0x47B250 + 6, CONSOLE_MENU_SCALE_X);
        plugin::patch::SetFloat(0x47B241 + 6, CONSOLE_MENU_SCALE_Y);
        plugin::patch::SetFloat(0x47B340 + 6, CONSOLE_MENU_SCALE_X);
        plugin::patch::SetFloat(0x47B331 + 6, CONSOLE_MENU_SCALE_Y);
        plugin::patch::SetFloat(0x47B178 + 6, CONSOLE_MENU_SCALE_X);
        plugin::patch::SetFloat(0x47B169 + 6, CONSOLE_MENU_SCALE_Y);
        plugin::patch::SetFloat(0x47B1E4 + 6, CONSOLE_MENU_SCALE_X);
        plugin::patch::SetFloat(0x47B1D5 + 6, CONSOLE_MENU_SCALE_Y);

        plugin::patch::SetUChar(0x47C782 + 1, colSelected[0]);
        plugin::patch::SetUChar(0x47C77D + 1, colSelected[1]);
        plugin::patch::SetUChar(0x47C77B + 1, colSelected[2]);

        plugin::patch::SetUChar(0x47C7B0 + 1, col[0]);
        plugin::patch::SetUChar(0x47C7AB + 1, col[1]);
        plugin::patch::SetUChar(0x47C7A9 + 1, col[2]);

        plugin::patch::SetUChar(0x47C6E2 + 1, colDisabled[0]);
        plugin::patch::SetUChar(0x47C6E0 + 1, colDisabled[1]);
        plugin::patch::SetUChar(0x47C6DE + 1, colDisabled[2]);

        plugin::patch::SetUChar(0x47B013 + 1, col[0]);
        plugin::patch::SetUChar(0x47B00E + 1, col[1]);
        plugin::patch::SetUChar(0x47B00C + 1, col[2]);
    }
#endif

    InstallPreservingHook(0x47B59C, {0x03, 0x44, 0x24, 0x38, 0x8B, 0x90, 0x58, 0x19, 0x61, 0x00}, Hooks::ProcessMenuStringMidHook);
    plugin::patch::RedirectCall(0x4852FC, Hooks::ProcessButtonPressesHook);
}

#elif defined(GTAVC)
void Hooks::MenuHooksVC() {
    const float yoff = 0.85f;
    static float f = 0.71651787f * yoff;

    // Suppress stock help text, green bar, background, map, logo, sliders
    plugin::patch::Nop(0x48F9AF, 5);
    plugin::patch::Nop(0x49F4D6, 5);
    plugin::patch::Nop(0x49FB7E, 5);
    plugin::patch::Nop(0x4A2DB9, 5);
    plugin::patch::Nop(0x4A2EB3, 5);
    plugin::patch::Nop(0x4A2FC2, 5);
    plugin::patch::Nop(0x4A2831, 5);
    plugin::patch::Nop(0x4A292B, 5);
    plugin::patch::Nop(0x4A2A34, 5);
    plugin::patch::Nop(0x4A30D1, 5);
    plugin::patch::Nop(0x4A271E, 17);
    plugin::patch::Nop(0x4A2CA6, 17);
    plugin::patch::SetUChar(0x4A2CBE, 0xEB);
    plugin::patch::SetUChar(0x4A2736, 0xEB);
    plugin::patch::Set<BYTE>(0x4A330B + 1, 0x85);
    plugin::patch::Set<BYTE>(0x4A3302 + 6, -1);

    // Frontend text & stats hooks
    plugin::patch::RedirectCall(0x49E3D9, Hooks::DrawHeaderHook);
    plugin::patch::RedirectCall(0x49E30E, Hooks::DrawHeaderShadowHook);
    plugin::patch::RedirectCall(0x49E656, Hooks::DrawActionHook);
    plugin::patch::RedirectCall(0x49FCAD, Hooks::DrawLeftStringHook);
    plugin::patch::RedirectCall(0x49FE4E, Hooks::DrawRightStringHook);
    plugin::patch::Nop(0x49BB31, 5);
    plugin::patch::Nop(0x49E1B5, 5);
    plugin::patch::RedirectCall(0x49C0F3, Hooks::DrawStatLeftStringHook);
    plugin::patch::RedirectCall(0x49C135, Hooks::DrawStatRightStringHook);
    plugin::patch::RedirectCall(0x49A59F, Hooks::DrawBriefsHook);
    plugin::patch::RedirectJump(0x4A00B8, (void*)0x4A00F1);

    // Menu Y-offset adjustments
    plugin::patch::SetFloat(0x68D718, 0.63616073f * yoff);
    plugin::patch::SetFloat(0x68D704, 0.78125f * yoff);
    plugin::patch::SetFloat(0x68D724, 0.13392857f * yoff);
    plugin::patch::SetFloat(0x68D720, 0.64285713f * yoff);
    plugin::patch::SetFloat(0x68D79C, 0.73660713f * yoff);
    plugin::patch::SetFloat(0x68D7AC, 0.7098214f * yoff);
    plugin::patch::SetFloat(0x68D7B4, 0.6785714f * yoff);
    plugin::patch::SetPointer(0x49D9A2 + 2, &f);
    plugin::patch::SetPointer(0x49DA22 + 2, &f);
    plugin::patch::SetPointer(0x49DCA0 + 2, &f);
    plugin::patch::SetPointer(0x49DD20 + 2, &f);
    plugin::patch::SetFloat(0x68D78C, 0.68526787f * yoff);
    plugin::patch::SetFloat(0x68D77C, 0.7433036f * yoff);
    plugin::patch::SetFloat(0x68D4E8, 0.044642858f * yoff);
    plugin::patch::SetFloat(0x68D744, 0.62053573f * yoff);

    plugin::patch::RedirectJump(0x4A3241, (void*)0x4A325E);
    plugin::patch::RedirectJump(0x4A3290, (void*)0x4A32AD);

    // Skin setup
    plugin::patch::Nop(0x4998FA, 5);
    plugin::patch::Nop(0x4984B7, 5);
    plugin::patch::SetChar(0x49955E + 6, -1);
    plugin::patch::Nop(0x499526, 7);
    plugin::patch::Nop(0x4995EF, 7);

    InstallPreservingHook(0x49E72E, {0x89, 0xD1, 0x8D, 0x04, 0xD1}, Hooks::ProcessMenuStringMidHook);
    plugin::patch::RedirectCall(0x49A03C, Hooks::UserInputHook);
    Hooks::onDrawRedefinePage.before += OnDrawRedefinePageBefore;
}

#elif defined(GTASA)
void Hooks::MenuHooksSA() {
    const uint8_t* skyNativeMapBorder = reinterpret_cast<const uint8_t*>(0x5757B3);
    const uintptr_t frameCalls[] = { 0x575BF6, 0x575C40, 0x575C84, 0x575CCE, 0x575D1F, 0x575D6F, 0x575DC2, 0x575E12 };
    const uintptr_t gridCalls[] = { 0x588284, 0x5882DB };
    const uintptr_t originSites[] = { 0x57F933, 0x57F966, 0x57FA86, 0x57FAA2 };
    const uint8_t expectedBindingX[] = { 0x68, 0x00, 0x00, 0x87, 0x43 };
    const unsigned char expectedBackPrint[] = { 0xE8, 0x9C, 0xA9, 0x19, 0x00 };
    const uint8_t expectedPanel[] = { 0xE8, 0xE4, 0x82, 0x1A, 0x00 };
    const uint8_t expectedBlue[] = { 0x68, 0xF1, 0x00, 0x00, 0x00 };
    const uint8_t expectedGreen[] = { 0x68, 0xCB, 0x00, 0x00, 0x00 };
    const uint8_t expectedRed[] = { 0x68, 0xAC, 0x00, 0x00, 0x00 };
    const uint8_t expectedActionPrintV6[] = { 0xE8, 0x2A, 0xAC, 0x19, 0x00 };
    bool validOrigins = true, controlsValid = false;

    Map::InstallZoomRange();
#ifdef _DEBUG
    Map::InstallZoomWatch();
#endif

    // Photo capture & gallery preview
    if (*reinterpret_cast<const uint8_t*>(0x70539D) == 0xE8 &&
        0x7053A2 + *reinterpret_cast<const int32_t*>(0x70539E) == 0x5D0820) {
        plugin::patch::RedirectCall(0x70539D, Hooks::SavePhotoHook);
    }

    // Native grey overview-map border NOP
    if (Settings::map.borderEnabled &&
        skyNativeMapBorder[0] == 0xE8 && skyNativeMapBorder[1] == 0xA8 &&
        skyNativeMapBorder[2] == 0x23 && skyNativeMapBorder[3] == 0x1B &&
        skyNativeMapBorder[4] == 0x00) {
        plugin::patch::Nop(0x5757B3, 5);
    }

    // Conditional map frame gate
    RedirectVerifiedCalls(frameCalls, sizeof(frameCalls) / sizeof(frameCalls[0]), 0x727B60, Hooks::MapFrameGateHook);

    // Map grid line snap / anti-aliasing / cursor follow
    if (Map::skyMapGridSnap) {
        RedirectVerifiedCalls(gridCalls, sizeof(gridCalls) / sizeof(gridCalls[0]), 0x727B60, Hooks::MapGridDrawHook);
    }

    SA_Frontend::Install();
    if (SA_Frontend::installed) {
        plugin::patch::Nop(0x57E3AE, 5);
        injector::MakeNOP(0x57F737, 5);
        injector::MakeNOP(0x579698, 5);
    }

    // Legend key
    plugin::patch::RedirectCall(0x578BE8, Hooks::LegendKeyHook);
    plugin::patch::SetUInt(0x578BED, 0x5F75C084);
    plugin::patch::SetUShort(0x578BF1, 0x05EB);

    // Native menu entry GXT / string / value hooks
    injector::MakeCALL(0x579824, Hooks::MenuEntryTextGetHook);
    InstallPreservingHook(0x57990D, {0x49, 0x83, 0xE1, 0x0A, 0x83, 0xC1, 0x14}, Hooks::ProcessMenuStringMidHook);
    InstallPreservingHook(0x57A202, {0x85, 0xF6}, Hooks::ProcessMenuValueMidHook);

    plugin::patch::RedirectCall(0x57B457, Hooks::UserInputHook);
    plugin::patch::SetUChar(0x57C2E4, 0xEB);

    // Controls table row origin & spacing
    for (const auto address : originSites) {
        const auto* instruction = reinterpret_cast<const uint8_t*>(address);
        if (instruction[0] != 0x83 || instruction[2] != 0x45) {
            validOrigins = false;
            break;
        }
    }
    if (reinterpret_cast<const uint8_t*>(0x57FAF5)[0] != 0x6A ||
        reinterpret_cast<const uint8_t*>(0x57FAF5)[1] != 0x45) {
        validOrigins = false;
    }
    if (validOrigins) {
        for (const auto address : originSites) {
            plugin::patch::SetUChar(address + 2, 0x41);
        }
        plugin::patch::SetUChar(0x57FAF6, 0x41);
    }

    if (std::memcmp(reinterpret_cast<const void*>(0x57E7A0), expectedBindingX, sizeof(expectedBindingX)) == 0) {
        plugin::patch::SetFloat(0x57E7A1, 490.0f);
    }
    if (std::memcmp(reinterpret_cast<const void*>(0x57FD5F), expectedBackPrint, sizeof(expectedBackPrint)) == 0) {
        plugin::patch::Nop(0x57FD5F, sizeof(expectedBackPrint));
    }

    controlsValid =
        std::memcmp((const void*)0x57F877, expectedPanel, sizeof(expectedPanel)) == 0 &&
        std::memcmp((const void*)0x57EAAD, expectedBlue, sizeof(expectedBlue)) == 0 &&
        std::memcmp((const void*)0x57EAB2, expectedGreen, sizeof(expectedGreen)) == 0 &&
        std::memcmp((const void*)0x57EABB, expectedRed, sizeof(expectedRed)) == 0;

    if (controlsValid) {
        plugin::patch::Nop(0x57F877, 5);
        plugin::patch::SetInt(0x57EAAE, 24);
        plugin::patch::SetInt(0x57EAB3, 146);
        plugin::patch::SetInt(0x57EABC, 215);
        if (*reinterpret_cast<const uint8_t*>(0x57EA88) == 0x68) {
            plugin::patch::SetFloat(0x57EA89, 20.0f);
        }
        if (std::memcmp((const void*)0x57FAD1, expectedActionPrintV6, sizeof(expectedActionPrintV6)) == 0) {
            plugin::patch::RedirectCall(0x57FAD1, Hooks::CaptureControlsActionLabelHook);
        }
        plugin::patch::RedirectCall(0x57EAD7, Hooks::DrawControlsSelectedRowHook);
    }

    if (Settings::ui.ps2TripSkip && *reinterpret_cast<const uint8_t*>(0x58A1F3) == 0xE8 &&
        0x58A1F8 + *reinterpret_cast<const int32_t*>(0x58A1F4) == 0x728350) {
        plugin::patch::RedirectCall(0x58A1F3, Hooks::DrawTripSkipSpriteHook);
    }
}
#endif

// Installs all game-specific frontend patches, inline hooks, mid-hooks, and lifecycle event handlers.
void Hooks::Install() {
#if defined(GTA3)
    MenuHooksIII();
#elif defined(GTAVC)
    MenuHooksVC();
#elif defined(GTASA)
    MenuHooksSA();
#endif

    // Common lifecycle & menu event hooks
    SkyUI::Init();
    plugin::Events::initRwEvent += Hooks::OnInitRw;
    plugin::Events::shutdownRwEvent += Hooks::OnShutdownRw;
    plugin::Events::gameProcessEvent += Hooks::OnGameProcess;
    Hooks::onProcess.before += Hooks::OnProcessBefore;
    Hooks::onProcess.after += Hooks::OnProcessAfter;
    Hooks::onDrawStandardMenu.before += Hooks::OnDrawStandardMenuBefore;
    Hooks::onDrawStandardMenu.after += Hooks::OnDrawStandardMenuAfter;

#if SKYUI_HAS_FRAME_LIMITER
    Hooks::onProcessGameState7.before += OnProcessGameState7Before;
    Hooks::onProcessGameState7.after += OnProcessGameState7After;
#endif

#if SKYUI_HAS_SKIP_INTRO
    InstallPreservingHook(0x582BE6, {0x84, 0xD2, 0x0F, 0x84, 0x4F, 0x03, 0x00, 0x00}, Hooks::SkipIntroHook);
    InstallPreservingHook(0x582D77, {0x84, 0xD2, 0x0F, 0x84, 0xBE, 0x01, 0x00, 0x00}, Hooks::SkipIntroHook);
#endif

#if SKYUI_IS_LCS
    {
        static plugin::CdeclEvent<plugin::AddressList<0x4390B1, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickNone, void()> onProcessScript;
        static plugin::CdeclEvent<plugin::AddressList<0x4076DB, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickNone, void(int32_t)> onRetryLoadFile;

        Hooks::onLoadAllMenuTextures += OnLoadAllMenuTextures;
        Hooks::onUnloadMenuTextures.before += OnUnloadMenuTexturesBefore;
        plugin::Events::initRwEvent += OnLcsInitRw;
        plugin::Events::shutdownRwEvent += OnLcsShutdownRw;
        onProcessScript += OnLcsProcessScript;
        onRetryLoadFile += OnLcsRetryLoadFile;

        plugin::patch::RedirectCall({
            0x47627A, 0x48BB70, 0x48BF0C, 0x48BF43, 0x48BF84,
            0x48C069, 0x48C0B0, 0x48C0F6, 0x48C194, 0x48C1BC,
            0x48C1D5, 0x48C1F8, 0x48C216, 0x48C263, 0x48C281,
            0x48C2DC, 0x48C2F5, 0x48C327, 0x48C34F, 0x592C50,
        }, Hooks::DrawLoadingScreenHook);

        plugin::patch::StaticHook<SkyGameState1Hook>(0x582A75, 0x582A75 + 10);
        plugin::patch::StaticHook<SkyGameState5Hook>(0x582D9E, 0x582D9E + 5);
        plugin::patch::StaticHook<SkyGameState6Hook>(0x582DD1, 0x582DD1 + 5);
        plugin::patch::StaticHook<SkyShutDownRenderWareHook>(0x48BCB7, 0x48BCB7 + 5);

        plugin::patch::RedirectCall(0x48D426, Hooks::FadeHook);
        plugin::patch::Set(0x48D78F + 1, "splash1");
        plugin::patch::Set(0x48D796 + 1, "splash1");
        plugin::patch::Set(0x48E7E0 + 1, "splash1");
        plugin::patch::RedirectCall(0x47A5D1, Hooks::ChangeBackgroundHook);
    }
#endif
}
