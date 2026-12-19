#include "Skins.h"
#include "SkyUI.h"

#define DEFAULT_SKIN_NAME "$$\"\""
#define NUM_VISIBLE_ITEMS (14)

#if SKYUI_IS_LCS || defined(GTAVC)
static void DrawSkinDividerLine(float left, float top, float right, float bottom) {
    CRGBA c = { 255, 255, 255, 255 };
    CRect rect;

    rect.left = left;
    rect.top = top;
    rect.right = right;
    rect.bottom = bottom;
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    CSprite2d::SetVertices(rect, c, c, c, c);
    RwIm2DRenderPrimitive(rwPRIMTYPETRIFAN, CSprite2d::maVertices, 4);
}

#if SKYUI_IS_LCS
void Skins::SetLCSFontStyle(bool white) {
        unsigned char a = 0;

        CFont::SetScale(ScaleX(CONSOLE_MENU_SCALE_X * 0.9f), ScaleY(CONSOLE_MENU_SCALE_Y * 0.9f));
        CFont::SetFontStyle(0);

        a = std::min(CFont::Details.m_Color.a, (uint8_t)SkyUI::GetAlpha());
        if (white)
            CFont::SetColor(CRGBA(255, 255, 255, a));
        else
            CFont::SetColor(CRGBA(111, 165, 208, a));
    }
#endif
std::string Skins::RemoveEx(std::string str) {
        size_t pos = str.find_last_of('.');
        if (pos != std::string::npos)
            str = str.substr(0, pos);
        return str;
    }

void Skins::ClearSkins() {
        playerSkins = {};
    }

void Skins::PushSkin(uint32_t id, const char* name, const char* displayName, const char* date) {
        CPlayerSkinData skin;
        skin.m_nSkinId = id;

        // Reject filenames that the native menu cannot represent without truncation.
        if ((displayName && strlen(displayName) >= sizeof(skin.m_aSkinNameDisplayed)) ||
            (name && strlen(name) >= sizeof(skin.m_aSkinNameOriginal))) return;
        if (displayName)
            strcpy(skin.m_aSkinNameDisplayed, displayName);

        if (name)
            strcpy(skin.m_aSkinNameOriginal, name);

        if (date)
            snprintf(skin.m_aDateInfo, sizeof(skin.m_aDateInfo), "%s", date);

        playerSkins.push_back(skin);
    }

void Skins::ScanPlayerSkins() {
        WIN32_FIND_DATA findFileData = {};
        HANDLE hFind = INVALID_HANDLE_VALUE;
        SYSTEMTIME systemTime = {};
        int32_t i = 1;
        char date[255] = {};

        hFind = FindFirstFile("skins\\*.bmp", &findFileData);
        if (hFind != INVALID_HANDLE_VALUE) {
            do {
                FileTimeToSystemTime(&findFileData.ftLastWriteTime, &systemTime);
                GetDateFormat(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &systemTime, 0, date, 255);
                PushSkin(i, findFileData.cFileName, RemoveEx(findFileData.cFileName).c_str(), date);
                i++;
            } while (FindNextFile(hFind, &findFileData) != 0);

            FindClose(hFind);
        }
    }

void Skins::ApplySkin(CMenuManager* _this, CPlayerSkinData* skin) {
        _this->m_pSelectedSkin = skin;
        snprintf(_this->m_nPrefsSkinFile, sizeof(_this->m_nPrefsSkinFile), "%s", skin->m_aSkinNameDisplayed);
        CWorld::Players[0].SetPlayerSkin(_this->m_nPrefsSkinFile);
        _this->SaveSettings();
    }

int32_t Skins::GetLastSkinOnCurrentPage() {
        int32_t last = NUM_VISIBLE_ITEMS * currPlayerSkinPage;
        const uint32_t lastSkin = (uint32_t)playerSkins.size();

        for (uint32_t i = NUM_VISIBLE_ITEMS * currPlayerSkinPage; i < lastSkin; i++) {
            if (last > NUM_VISIBLE_ITEMS * (currPlayerSkinPage + 1))
                break;

            if (i > lastSkin)
                break;

            last++;
        }

        return last - 1;
    }

int32_t Skins::GetLastPage() {
        int32_t items = 0;
        int32_t pages = 0;
        for (auto& it : playerSkins) {
            if (items > NUM_VISIBLE_ITEMS) {
                items = 0;
                pages++;
            }

            items++;
        }

        return pages;
    }

RpAtomic* Skins::GetAnimHierarchyCallback(RpAtomic* atomic, void* data) {
        *(RpHAnimHierarchy**)data = RpSkinAtomicGetHAnimHierarchy(atomic);
        return nullptr;
    }

RpHAnimHierarchy* Skins::GetAnimHierarchyFromSkinClump(RpClump* clump) {
        RpHAnimHierarchy* hier = nullptr;
        RpClumpForAllAtomics(clump, GetAnimHierarchyCallback, &hier);
        return hier;
    }

RpClump* Skins::GetClump(const char* img, const char* dir, const char* dff) {
        bool removeImage = false;
        CDirectory::DirectoryInfo info = {};
        int32_t file = 0;
        uint8_t* buf = nullptr;
        RwMemory mem = {};
        RwStream* stream = nullptr;
        RpClump* clump = nullptr;

        if (plugin::CallAndReturn<int32_t, 0x406370>() == 0) {
            plugin::CallAndReturn<uint8_t, 0x406270>(img);
            removeImage = true;
        }

        file = CFileMgr::OpenFile(dir, "rb");

        do {
            if (!CFileMgr::Read(file, (char*)&info, sizeof(CDirectory::DirectoryInfo)))
                break;
        } while (strcmp(dff, info.m_szName) != 0);

        buf = new uint8_t[(info.m_nSize << 11) + (2048 - 1)];
        plugin::Call<0x405E40>(0, buf, info.m_nOffset, info.m_nSize);
        plugin::Call<0x406010>(0);

        mem.start = buf;
        mem.length = info.m_nSize << 11;
        stream = RwStreamOpen(rwSTREAMMEMORY, rwSTREAMREAD, &mem);

        if (RwStreamFindChunk(stream, rwID_CLUMP, nullptr, nullptr))
            clump = RpClumpStreamRead(stream);

        RwStreamClose(stream, &mem);
        delete[] buf;

        if (removeImage)
            plugin::Call<0x406300>();

        return clump;
    }

RpAtomic* Skins::IsSkinnedCb(RpAtomic* atomic, void* data) {
        RpAtomic** ret = (RpAtomic**)data;
        if (*ret)
            return NULL;
        assert(atomic->geometry->object.type = rpGEOMETRY);
        if (RpSkinGeometryGetSkin(atomic->geometry))
            *ret = atomic;
        return atomic;
    }

bool Skins::IsClumpSkinned(RpClump* clump) {
        RpAtomic* atomic = nullptr;
        RpClumpForAllAtomics(clump, IsSkinnedCb, &atomic);
        return atomic != nullptr;
    }

void Skins::RenderClump(RpClump* clump) {
        RwV3d pos = { -1.15f, -0.005f, 8.0f };

        pos.x *= playerZoomLerp;
        pos.y -= 1.0f - std::max(playerZoomLerp, 0.445f);
        pos.z *= playerZoomLerp;

        const RwV3d axis1 = { 1.0f, 0.0f, 0.0f };
        const RwV3d axis2 = { 0.0f, 0.0f, 1.0f };
        const RwV3d scale = { 0.7f, 1.0f, 1.0f };

        RpAnimBlendClumpUpdateAnimations(clump, 1.0f / 50.0f);
        if (IsClumpSkinned(clump)) {
            RpHAnimHierarchy* hier = GetAnimHierarchyFromSkinClump(clump);
            RpHAnimHierarchyUpdateMatrices(hier);
        }

        RwFrame* frame = (RwFrame*)clump->object.parent;

        RwFrameTransform(frame, RwFrameGetMatrix(RwCameraGetFrame(Scene.m_pCamera)), rwCOMBINEREPLACE);
        RwFrameScale(frame, &scale, rwCOMBINEPRECONCAT);
        RwFrameTranslate(frame, &pos, rwCOMBINEPRECONCAT);
        RwFrameRotate(frame, &axis1, -90.0f, rwCOMBINEPRECONCAT);
        RwFrameRotate(frame, &axis2, playerRotationLerp, rwCOMBINEPRECONCAT);

        RwFrameUpdateObjects(frame);

        RwRGBAReal ambientColor = { 1.0f, 1.0f, 1.0f, 1.0f };
        SetAmbientColours(&ambientColor);

        RpClumpRender(clump);
    }

void Skins::DrawPlayerSetupScreen(CMenuManager* _this) {
        static uint32_t prevTime = 0;
        float x = Settings::skinsLayout.listPos.x, y = Settings::skinsLayout.listPos.y, rot = 0.0f, f = 0.0f, nexty = 0.0f;
        float listW = Settings::skinsLayout.listWidth, rowH = Settings::skinsLayout.rowHeight;
        CPad* pad = nullptr;
        int32_t lastPage = 0, lastSkinForThisPage = 0;
        uint32_t lastSkin = 0, renderedItems = 0, i = 0;
        bool left = false, right = false, up = false, down = false, zoomIn = false, zoomOut = false, enter = false;
        char buff[256] = {};
        CRGBA ssc(40, 40, 50, 255);

        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)TRUE);

        if (!_this->m_bSkinsEnumerated) {
            ClearSkins();
            PushSkin(0, UnicodeToAscii((wchar_t*)GXTConfig::Get("FET_DSN")), RemoveEx(UnicodeToAscii((wchar_t*)GXTConfig::Get("FET_DSN"))).c_str(), nullptr);
            ScanPlayerSkins();

            if (!strcmp(_this->m_nPrefsSkinFile, DEFAULT_SKIN_NAME))
                strcpy(_this->m_nPrefsSkinFile, playerSkins[0].m_aSkinNameDisplayed);

            _this->m_bSkinsEnumerated = true;
        }

        CFont::SetPropOn();
        CFont::SetBackgroundOff();
        CFont::SetCentreOff();
        CFont::SetRightJustifyOff();
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetDropShadowPosition(2);
        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha()));
        CFont::SetColor(CRGBA(219, 36, 38, SkyUI::GetAlpha()));
        CFont::SetFontStyle(2);
        CFont::SetScale(ScaleX(Settings::skinsLayout.headerScale.x), ScaleY(Settings::skinsLayout.headerScale.y));
        CFont::PrintString(ScaleXKeepCentered(x + SkyUI::GetMenuOffsetX()), ScaleY(y), GXTConfig::Get("FES_SKN"));

        CFont::SetRightJustifyOn();
        CFont::PrintString(ScaleXKeepCentered(x + listW + SkyUI::GetMenuOffsetX()), ScaleY(y), GXTConfig::Get("FES_DAT"));

        CFont::SetScale(ScaleX(Settings::skinsLayout.itemScale.x), ScaleY(Settings::skinsLayout.itemScale.y));
        CFont::SetFontStyle(0);
        CFont::SetDropShadowPosition(0);

        pad = CPad::GetPad(0);
        lastPage = GetLastPage();
        lastSkin = (uint32_t)playerSkins.size();
        lastSkinForThisPage = GetLastSkinOnCurrentPage();

        left = pad->NewKeyState.left && !pad->OldKeyState.left;
        right = pad->NewKeyState.right && !pad->OldKeyState.right;
        up = pad->NewKeyState.up && !pad->OldKeyState.up;
        down = pad->NewKeyState.down && !pad->OldKeyState.down;
        zoomIn = pad->NewMouseControllerState.wheelUp;
        zoomOut = pad->NewMouseControllerState.wheelDown;
        enter = (pad->NewKeyState.extenter && !pad->OldKeyState.extenter) || (pad->NewKeyState.enter && !pad->OldKeyState.enter);

        if (!playerSkins.empty()) {
            if (SkyUI::currentInput == SkyUI::INPUT_STANDARD) {
                if (Input::HasPadInHands()) {
                    enter |= pad->NewState.ButtonCross && !pad->OldState.ButtonCross;
                    left |= pad->NewState.DPadLeft && !pad->OldState.DPadLeft;
                    right |= pad->NewState.DPadRight && !pad->OldState.DPadRight;
                    up |= pad->NewState.DPadUp && !pad->OldState.DPadUp;
                    down |= pad->NewState.DPadDown && !pad->OldState.DPadDown;
                    zoomIn |= (pad->NewState.RightShoulder1) & 1;
                    zoomOut |= (pad->NewState.LeftShoulder1) & 1;
                    rot = pad->NewState.RightStickX / 14.0f;
                }

                if (enter) {
                    ApplySkin(_this, &playerSkins[currPlayerSkin]);
                }

                if (lastPage > 0) {
                    if (left) {
                        currPlayerSkinPage--;
                        currPlayerSkin = 0;
                    } else if (right) {
                        currPlayerSkinPage++;
                        currPlayerSkin = 0;
                    }
                }

                if (up)
                    currPlayerSkin--;
                else if (down)
                    currPlayerSkin++;

                if (currPlayerSkinPage < 0)
                    currPlayerSkinPage = 0;
                else if (currPlayerSkinPage > lastPage)
                    currPlayerSkinPage = lastPage;

                if (currPlayerSkin < NUM_VISIBLE_ITEMS * currPlayerSkinPage)
                    currPlayerSkin = NUM_VISIBLE_ITEMS * currPlayerSkinPage;
                else if (currPlayerSkin > lastSkinForThisPage)
                    currPlayerSkin = lastSkinForThisPage;

                if (zoomOut)
                    playerZoom += 0.1f;
                else if (zoomIn)
                    playerZoom -= 0.1f;

                playerZoom = CLAMP(playerZoom, 0.3f, 1.0f);
                f = Settings::Blend(CTimer::m_snTimeInMillisecondsPauseMode - prevTime, 0.01f);
                playerZoomLerp = std::lerp(playerZoomLerp, playerZoom, f);
                prevTime = CTimer::m_snTimeInMillisecondsPauseMode;
            }

            for (i = NUM_VISIBLE_ITEMS * currPlayerSkinPage; i < lastSkin; i++) {
                if (renderedItems > NUM_VISIBLE_ITEMS || i > lastSkin)
                    break;

                auto& skin = playerSkins[i];
                CFont::SetRightJustifyOff();
                nexty = rowH * renderedItems;

                if (_this->m_bShowMouse &&
                    _this->CheckHover(ScaleXKeepCentered(x + SkyUI::GetMenuOffsetX()), ScaleXKeepCentered(x + listW + SkyUI::GetMenuOffsetX()), ScaleY(y + 22.0f + nexty), ScaleY(y + 22.0f + nexty + rowH))) {
                    if (currPlayerSkin != i)
                        currPlayerSkin = i;

                    if (pad->NewMouseControllerState.lmb && !pad->OldMouseControllerState.lmb)
                        ApplySkin(_this, &skin);
                }

                CFont::SetColor(CRGBA(111, 165, 208, SkyUI::GetAlpha()));

                if (SkyUI::currentInput == SkyUI::INPUT_STANDARD) {
                    if (!strcmp(skin.m_aSkinNameDisplayed, _this->m_nPrefsSkinFile))
                        CFont::SetColor(CRGBA(255, 235, 150, SkyUI::GetAlpha()));

                    if (i == currPlayerSkin)
                        CFont::SetColor(CRGBA(255, 255, 255, SkyUI::GetAlpha()));
                }

                CFont::PrintString(ScaleXKeepCentered(x + SkyUI::GetMenuOffsetX()), ScaleY(y + 22.0f + nexty), skin.m_aSkinNameDisplayed);
                CFont::SetRightJustifyOn();
                CFont::PrintString(ScaleXKeepCentered(x + listW + SkyUI::GetMenuOffsetX()), ScaleY(y + 22.0f + nexty), skin.m_aDateInfo);
                renderedItems++;
            }

            DrawSkinDividerLine(
                ScaleXKeepCentered(x + SkyUI::GetMenuOffsetX()), ScaleY(y + 20.0f),
                ScaleXKeepCentered(x + listW + SkyUI::GetMenuOffsetX()), ScaleY(y + 20.0f + 0.5f));
            DrawSkinDividerLine(
                ScaleXKeepCentered(x + SkyUI::GetMenuOffsetX()), ScaleY(y + 38.0f + rowH * NUM_VISIBLE_ITEMS),
                ScaleXKeepCentered(x + listW + SkyUI::GetMenuOffsetX()), ScaleY(y + 38.5f + rowH * NUM_VISIBLE_ITEMS));

            CFont::SetColor(CRGBA(111, 165, 208, SkyUI::GetAlpha()));
            sprintf(buff, "Current: %s", _this->m_nPrefsSkinFile);
            CFont::SetRightJustifyOff();
            CFont::PrintString(ScaleXKeepCentered(x + SkyUI::GetMenuOffsetX()), ScaleY(y + 42.0f + rowH * NUM_VISIBLE_ITEMS), buff);

            sprintf(buff, "%d/%d", currPlayerSkinPage + 1, lastPage + 1);
            CFont::SetRightJustifyOn();
            CFont::PrintString(ScaleXKeepCentered(x + listW + SkyUI::GetMenuOffsetX()), ScaleY(y + 42.0f + rowH * NUM_VISIBLE_ITEMS), buff);

            RwRenderStateSet(rwRENDERSTATESRCBLEND, (void*)rwBLENDONE);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void*)rwBLENDONE);

            if (SkyUI::SkinSelSprite().m_pTexture)
                SkyUI::SkinSelSprite().Draw(CRect((SCREEN_WIDTH / 2) + ScaleX(Settings::skinsLayout.previewOffsetX - ((1.0f - playerZoomLerp) * 128.0f)), 0.0f, (SCREEN_WIDTH / 2) + ScaleX(Settings::skinsLayout.previewOffsetX + Settings::skinsLayout.previewWidth + ((1.0f - playerZoomLerp) * 128.0f)), SCREEN_HEIGHT - ScaleY(Settings::skinsLayout.previewBottomMargin)), ssc);

            RwRenderStateSet(rwRENDERSTATESRCBLEND, (void*)rwBLENDSRCALPHA);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void*)rwBLENDINVSRCALPHA);

            CSprite2d::DrawRect(CRect(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT), CRGBA(0, 0, 0, 0));
            RenderFrontendPlayer(_this, rot);
        }
    }

void Skins::RenderFrontendPlayer(CMenuManager* _this, float rot) {
        static uint32_t prevTime = 0;
        D3DVIEWPORT8 previousViewport = {}, newViewport = {};
        IDirect3DDevice8* dev = nullptr;
        float f = 0.0f;
        RpClump* clump = nullptr;

        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void*)TRUE);
        newViewport.X = 0.0f;
        newViewport.Y = ScaleY(4.0f);
        newViewport.Width = SCREEN_WIDTH;
        newViewport.Height = SCREEN_HEIGHT - ScaleY(Settings::skinsLayout.previewBottomMargin);
        newViewport.Width -= newViewport.X;
        newViewport.Height -= newViewport.Y;

        dev = (IDirect3DDevice8*)GetD3DDevice();
        dev->GetViewport(&previousViewport);
        dev->SetViewport(&newViewport);

        if (SkyUI::currentInput == SkyUI::INPUT_STANDARD
            && ((CPad::GetPad(0)->NewMouseControllerState.lmb
            && _this->m_nMousePosX >= (SCREEN_WIDTH / 2) + ScaleX(48.0f) && _this->m_nMousePosX <= (SCREEN_WIDTH / 2) + ScaleX(64.0f + 128.0f))
            || rot))
            playerRotation += (_this->m_nMousePosX - _this->m_nMouseOldPosX) + rot;

        if (playerRotation >= 360.0f) {
            playerRotation -= 360.0f;
            playerRotationLerp -= 360.0f;
        }

        if (playerRotation < 0.0f) {
            playerRotation += 360.0f;
            playerRotationLerp += 360.0f;
        }

        f = Settings::Blend(CTimer::m_snTimeInMillisecondsPauseMode - prevTime, 0.01f);
        playerRotationLerp = std::lerp(playerRotationLerp, playerRotation, f);
        prevTime = CTimer::m_snTimeInMillisecondsPauseMode;

        clump = gpPlayerClump;
        if (clump)
            RenderClump(clump);

        dev->SetViewport(&previousViewport);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void*)FALSE);
    }

#endif
