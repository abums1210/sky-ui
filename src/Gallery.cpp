#include "Gallery.h"
#include "Map.h"
#include "SkyUI.h"
#include <algorithm>
#include <cctype>
#include <limits>

#ifdef GTASA
static void PlayGallerySound(int eventId) {
    AudioEngine.ReportFrontendAudioEvent(eventId, 0.0f, 1.0f);
}

static CRect TileHitbox(int slot) {
    int column = 0, row = 0;
    float tileW = 0.0f, tileH = 0.0f, cx = 0.0f, cy = 0.0f, halfW = 0.0f, halfH = 0.0f;

    column = slot % 3;
    row = slot / 3;
    tileW = ScaleX(Settings::gallery.gridTileSize.x);
    tileH = ScaleY(Settings::gallery.gridTileSize.y);
    cx = SCREEN_WIDTH * 0.5f + ScaleX((column - 1) * Settings::gallery.gridStep.x);
    cy = ScaleY(Settings::gallery.gridStartY + row * Settings::gallery.gridStep.y);
    halfW = tileW * 0.5f;
    halfH = tileH * 0.5f;
    return CRect(cx - halfW, cy - halfH, cx + halfW, cy + halfH);
}

static CRect FullViewFrameRect(bool enlarged) {
    float photoCenterX = 0.0f, photoCenterY = 0.0f, imageWidth = 528.0f, imageHeight = 264.0f;
    float maxWidth = 0.0f, topLimit = 0.0f, bottomLimit = 0.0f, maxHeight = 0.0f, scale = 0.0f;
    float frameScale = 1.0f, w = 0.0f, h = 0.0f;
    RwTexture* t = nullptr;
    RwRaster* raster = nullptr;

    photoCenterX = SCREEN_WIDTH * 0.5f + ScaleX(Settings::gallery.fullView1CenterOffset.x) + (enlarged ? ScaleX(-2.23f) : 0.0f);
    photoCenterY = ScaleY(Settings::gallery.fullView1CenterOffset.y + (enlarged ? -28.996f : 0.0f));
    if (Gallery::currentGalleryPhoto >= 0 && Gallery::currentGalleryPhoto < Gallery::numGalleryPhotos) {
        t = Gallery::galleryPhotos[Gallery::currentGalleryPhoto].texture;
        raster = t ? RwTextureGetRaster(t) : nullptr;
        if (raster && raster->width > 0 && raster->height > 0) {
            imageWidth = static_cast<float>(raster->width);
            imageHeight = static_cast<float>(raster->height);
        }
    }

    maxWidth = std::max(1.0f, std::min(ScaleX(Settings::gallery.fullView1MaxWidth), SCREEN_WIDTH - ScaleX(80.0f)));
    topLimit = ScaleY(Settings::gallery.fullView1TopLimit);
    bottomLimit = std::min(ScaleY(Settings::gallery.fullView1BottomLimit), SCREEN_HEIGHT - ScaleY(50.0f));
    maxHeight = std::max(1.0f, 2.0f * std::min(photoCenterY - topLimit, bottomLimit - photoCenterY));
    scale = std::min(maxWidth / imageWidth, maxHeight / imageHeight);

    frameScale = enlarged ? 1.644f : 1.0f;
    w = imageWidth * scale * frameScale * 0.5f;
    h = imageHeight * scale * frameScale * 0.5f;
    return CRect(photoCenterX - w, photoCenterY - h, photoCenterX + w, photoCenterY + h);
}

static void DrawTexturedRect(const CRect& rect, RwTexture* texture) {
    CRGBA white(255, 255, 255, 255);

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, RwTextureGetRaster(texture));
    CSprite2d::SetVertices(rect, white, white, white, white);
    RwIm2DRenderPrimitive(rwPRIMTYPETRIFAN, CSprite2d::maVertices, 4);
}

static void ProcessCameraPreviewInput(CMenuManager* _this) {
    bool chooseYes = false, chooseNo = false, removed = false;
    std::error_code ec;
    std::filesystem::path root, target;

    if (Gallery::cameraPreviewSaveSuccessActive) {
        Gallery::galleryConsumeNativeInputFrame = true;
        if (Input::GetEnter()) {
            Gallery::cameraPreviewSaveSuccessActive = false;
            Gallery::cameraSaveConfirmPath.clear();
            MenuNav::EscTab(_this, false);
        }
        return;
    }

    Gallery::galleryConsumeNativeInputFrame = true;
    chooseYes = Input::GetEnter();
    chooseNo = Input::GetEsc();
    if (!chooseYes && !chooseNo)
        return;

    if (chooseNo) {
        root = std::filesystem::weakly_canonical(Gallery::Directory(), ec);
        if (ec) {
            Gallery::galleryStatus = "Could not verify Gallery path";
            return;
        }

        ec.clear();
        target = std::filesystem::weakly_canonical(Gallery::cameraSaveConfirmPath, ec);
        if (ec ||
            Gallery::cameraSaveConfirmPath.empty() ||
            target.parent_path() != root ||
            target.extension() != ".jpg") {
            Gallery::galleryStatus = GXTConfig::Get("SK_GCAP");
            return;
        }

        ec.clear();
        removed = std::filesystem::remove(target, ec);
        if (ec || !removed) {
            Gallery::galleryStatus = "Could not discard photograph";
            return;
        }

        PlayGallerySound(SkyUI::FE_SOUND_BACK);
        Gallery::cameraSaveConfirmPath.clear();
        MenuNav::EscTab(_this, false);
        return;
    }

    PlayGallerySound(SkyUI::FE_SOUND_ENTER);
    Gallery::cameraPreviewSaveSuccessActive = true;
    if (NativePages::TryRegisterCameraSuccessPage()) {
        SkyUI::currentInput = SkyUI::INPUT_STANDARD;
        _this->m_bStandardInput = true;
        _this->SwitchToNewScreen(NativePages::cameraSuccessPageId);
        _this->m_nCurrentMenuEntry = NativePages::deleteYesRow;
        _this->m_nHoverOption = NativePages::deleteYesRow;
    }
    SkyUI::ClearInput();
}

static void ProcessDeleteConfirmInput(CMenuManager* _this, CPad* pad) {
    bool click = false, mouseMoved = false, confirm = false, validTarget = false, performDelete = false;
    int hoveredChoice = -1;
    float mx = 0.0f, my = 0.0f;
    CRect noRect, yesRect;

    Gallery::galleryConsumeNativeInputFrame = true;
    MenuNav::UpdateMouse(_this);

    click = pad->NewMouseControllerState.lmb && !pad->OldMouseControllerState.lmb;
    mouseMoved =
        _this->m_nMousePosX != _this->m_nMouseOldPosX ||
        _this->m_nMousePosY != _this->m_nMouseOldPosY;

    if (_this->m_bShowMouse) {
        mx = static_cast<float>(_this->m_nMousePosX);
        my = static_cast<float>(_this->m_nMousePosY);
        noRect = Gallery::DeleteChoiceHitbox(false);
        yesRect = Gallery::DeleteChoiceHitbox(true);
        if (mx >= noRect.left && mx <= noRect.right && my >= noRect.top && my <= noRect.bottom)
            hoveredChoice = 0;
        else if (mx >= yesRect.left && mx <= yesRect.right && my >= yesRect.top && my <= yesRect.bottom)
            hoveredChoice = 1;
    }

    if (Input::GetEsc() || Input::GetEscGamePadOnly()) {
        Gallery::galleryDeleteConfirmActive = false;
        Gallery::galleryDeleteTargetPath.clear();
        SkyUI::ClearInput();
        return;
    }
    if (Input::GetUp())
        Gallery::galleryDeleteChoiceYes = false;
    else if (Input::GetDown())
        Gallery::galleryDeleteChoiceYes = true;

    if (hoveredChoice >= 0 && (mouseMoved || click))
        Gallery::galleryDeleteChoiceYes = (hoveredChoice == 1);

    confirm = Input::GetEnter() || (click && hoveredChoice >= 0);
    if (confirm) {
        validTarget =
            Gallery::currentGalleryPhoto >= 0 &&
            Gallery::currentGalleryPhoto < Gallery::numGalleryPhotos &&
            Gallery::galleryPhotos[Gallery::currentGalleryPhoto].path == Gallery::galleryDeleteTargetPath;
        performDelete = Gallery::galleryDeleteChoiceYes && validTarget;
        Gallery::galleryDeleteConfirmActive = false;
        Gallery::galleryDeleteTargetPath.clear();
        if (performDelete)
            Gallery::ProcessDeletePic(_this);
        SkyUI::ClearInput();
    }
}

static void HandleFullViewSkipNav(CPad* pad, bool playSwitchSound) {
    int oldPhoto = Gallery::currentGalleryPhoto;
    bool skipBack = false, skipForward = false;

    if (Gallery::numGalleryPhotos > 1) {
        skipBack =
            (pad->NewKeyState.pgup && !pad->OldKeyState.pgup) ||
            (pad->NewState.LeftShoulder1 && !pad->OldState.LeftShoulder1);
        skipForward =
            (pad->NewKeyState.pgdn && !pad->OldKeyState.pgdn) ||
            (pad->NewState.RightShoulder1 && !pad->OldState.RightShoulder1);

        if (skipBack)
            Gallery::currentGalleryPhoto = 0;
        else if (skipForward)
            Gallery::currentGalleryPhoto = Gallery::numGalleryPhotos - 1;
        else if (Input::GetLeft())
            Gallery::currentGalleryPhoto = (Gallery::currentGalleryPhoto + Gallery::numGalleryPhotos - 1) % Gallery::numGalleryPhotos;
        else if (Input::GetRight())
            Gallery::currentGalleryPhoto = (Gallery::currentGalleryPhoto + 1) % Gallery::numGalleryPhotos;
    }

    if (playSwitchSound && Gallery::currentGalleryPhoto != oldPhoto)
        PlayGallerySound(SkyUI::FE_SOUND_SWITCH);
}

static void HandleHorizontalPhotoNav(CMenuManager* _this, CPad* pad, bool checkSwitchSound) {
    int oldPhoto = Gallery::currentGalleryPhoto;
    bool click = false, clickedImage = false;
    float mx = 0.0f, my = 0.0f;
    CRect frameRect;

    MenuNav::UpdateMouse(_this);
    click = pad && pad->NewMouseControllerState.lmb && !pad->OldMouseControllerState.lmb;
    if (click && _this->m_bShowMouse) {
        mx = static_cast<float>(_this->m_nMousePosX);
        my = static_cast<float>(_this->m_nMousePosY);
        frameRect = FullViewFrameRect(false);
        clickedImage =
            mx >= frameRect.left && mx <= frameRect.right &&
            my >= frameRect.top && my <= frameRect.bottom;
    }

    if (Input::GetLeft())
        Gallery::currentGalleryPhoto = (Gallery::currentGalleryPhoto + Gallery::numGalleryPhotos - 1) % Gallery::numGalleryPhotos;
    else if (Input::GetRight())
        Gallery::currentGalleryPhoto = (Gallery::currentGalleryPhoto + 1) % Gallery::numGalleryPhotos;

    if (Input::GetEnter() || clickedImage) {
        PlayGallerySound(SkyUI::FE_SOUND_ENTER);
        Gallery::galleryFullView2 = true;
        SkyUI::ClearInput();
        return;
    }

    if (checkSwitchSound && Gallery::currentGalleryPhoto != oldPhoto)
        PlayGallerySound(SkyUI::FE_SOUND_SWITCH);
}

static int GalleryId(const std::string& name) {
    constexpr const char* prefix = "gallery";
    int id = 0, digit = 0;
    size_t i = 0;

    if (name.size() < 12 || name.compare(0, 7, prefix) || name.compare(name.size() - 4, 4, ".jpg"))
        return 0;

    for (i = 7; i < name.size() - 4; ++i) {
        digit = name[i] - '0';
        if (digit < 0 || digit > 9 || id > (std::numeric_limits<int>::max() - digit) / 10)
            return 0;
        id = id * 10 + digit;
    }
    return id > 0 && name == "gallery" + std::to_string(id) + ".jpg" ? id : 0;
}

static char GalleryToLowerChar(unsigned char c) {
    return static_cast<char>(std::tolower(c));
}

static std::string GalleryLowerASCII(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), GalleryToLowerChar);
    return s;
}

static bool GalleryComparePaths(const std::filesystem::path& a, const std::filesystem::path& b) {
    const std::string an = GalleryLowerASCII(a.filename().string());
    const std::string bn = GalleryLowerASCII(b.filename().string());
    const int ai = GalleryId(an);
    const int bi = GalleryId(bn);

    if (ai && bi) return ai < bi;
    if (ai != 0 || bi != 0) return ai != 0;
    if (an != bn) return an < bn;
    return a.native() < b.native();
}

std::vector<std::filesystem::path> Gallery::ScanFiles(const std::filesystem::path& directory) {
    std::vector<std::filesystem::path> result;
    std::error_code ec, entryError;
    std::filesystem::directory_iterator it(directory, ec), end;
    std::string extension;

    while (!ec && it != end) {
        if (it->is_regular_file(entryError) && !entryError) {
            extension = GalleryLowerASCII(it->path().extension().string());
            if (extension == ".jpg" ||
                extension == ".jpeg" ||
                extension == ".png" ||
                extension == ".bmp" ||
                extension == ".tga")
                result.push_back(it->path());
        }
        it.increment(ec);
    }
    std::sort(result.begin(), result.end(), GalleryComparePaths);
    return result;
}

void Gallery::SyncFromSettings() {
    savePhotoQuestion = Settings::gallery.savePhotoQuestionOffset;
    savePhotoYes = Settings::gallery.savePhotoYesOffset;
    savePhotoNo = Settings::gallery.savePhotoNoOffset;
    savePhotoHelperSpreadX = Settings::gallery.savePhotoHelperSpreadX;

    galleryDeleteCursorOffset = Settings::gallery.deleteCursorOffset;
    galleryDeleteCursorSize = Settings::gallery.deleteCursorSize;

    galleryTopStatus = Settings::gallery.topStatusOffset;
    galleryTopSave = Settings::gallery.topSaveOffset;
    galleryTopTextScale = Settings::gallery.topTextScale;
    galleryTopTextColor = CRGBA(
        static_cast<unsigned char>(Settings::gallery.topTextColor.r),
        static_cast<unsigned char>(Settings::gallery.topTextColor.g),
        static_cast<unsigned char>(Settings::gallery.topTextColor.b),
        255);
    galleryShowSaveHelper = Settings::gallery.showSaveHelper;
    galleryShowStatus = Settings::gallery.showStatus;

    Map::SyncFromSettings();
}

void Gallery::ReloadPositionSettings() {
    Settings::ReloadGalleryAndMap();
    SyncFromSettings();
}

#endif

#ifdef GTASA
void Gallery::ReloadDeleteCursorSettings() {
    Settings::ReloadGalleryAndMap();
    SyncFromSettings();
}

void Gallery::ReloadTopRowSettings() {
    Settings::ReloadGalleryAndMap();
    SyncFromSettings();
}

#endif

#ifdef GTASA
const std::filesystem::path& Gallery::Directory() {
        std::string previousGameDir;
        wchar_t previousCwd[32768] = {};
        DWORD n = 0;
        std::error_code ec;
        std::filesystem::path dir;

        if (galleryDirectory.empty()) {
            previousGameDir = CFileMgr::ms_dirName;
            n = GetCurrentDirectoryW(32768, previousCwd);
            if (!n || n >= 32768) return galleryDirectory;
            CFileMgr::SetDirMyDocuments();
            dir = std::filesystem::current_path(ec);
            if (!ec) galleryDirectory = dir / L"Gallery";
            strcpy_s(CFileMgr::ms_dirName, DIRNAMELENGTH, previousGameDir.c_str());
            SetCurrentDirectoryW(previousCwd);
        }
        return galleryDirectory;
    }

void Gallery::ResetCameraPreviewState() {
        cameraPreviewSaveSuccessActive = false;
        cameraPreviewActive = false;
        cameraPreviewPending = false;
        cameraPreviewStartupRequested = false;
        cameraPreviewOpenedFrontend = false;
        cameraPreviewPendingPath.clear();
        cameraSaveConfirmPath.clear();
    }

void Gallery::Shutdown() {
        for (auto& it : galleryPhotos) {
            if (it.texture) RwTextureDestroy(it.texture);
        }
        galleryPhotos.clear();
        numGalleryPhotos = 0;
        currentGalleryPhoto = 0;
        galleryFullView = false;
        galleryFullView2 = false;
        galleryDeleteConfirmActive = false;
        galleryDeleteChoiceYes = false;
        galleryConsumeNativeInputFrame = false;
        galleryDeleteTargetPath.clear();
    }

bool Gallery::ProcessDeletePic(CMenuManager*) {
        std::error_code ec;
        std::filesystem::path path;
        bool removed = false;

        if (currentGalleryPhoto < 0 || currentGalleryPhoto >= numGalleryPhotos || Directory().empty()) return false;
        path = galleryPhotos[currentGalleryPhoto].path;
        removed = std::filesystem::remove(path, ec);
        galleryStatus = ec ? GXTConfig::Get("SK_GDEL_ERR") : removed ? GXTConfig::Get("SK_GDEL_OK") : GXTConfig::Get("SK_GMISS");
        scanGalleryPhotos = true;
        galleryDeleteTimer = CTimer::m_snTimeInMillisecondsPauseMode + 500;
        return !ec && removed;
    }

bool Gallery::ProcessDeleteAll(CMenuManager*) {
        std::filesystem::path galleryDir, path;
        std::error_code ec;
        int removed = 0, failed = 0;

        galleryDir = Directory().lexically_normal();
        if (galleryDir.empty()) return false;
        for (const auto& photo : galleryPhotos) {
            path = photo.path.lexically_normal();
            if (path.parent_path() != galleryDir) { ++failed; continue; }
            ec.clear();
            if (std::filesystem::remove(path, ec)) ++removed;
            else ++failed;
        }
        galleryStatus = std::to_string(removed) + " photographs deleted";
        if (failed) galleryStatus += "; " + std::to_string(failed) + " not deleted";
        scanGalleryPhotos = true;
        galleryDeleteTimer = CTimer::m_snTimeInMillisecondsPauseMode + 500;
        return removed > 0 && failed == 0;
    }

CRect Gallery::DeleteChoiceHitbox(bool yes) {
        float cx = 0.0f, cy = 0.0f, height = 0.0f, top = 0.0f, rowY = 0.0f;

        cx = SCREEN_WIDTH * 0.5f;
        cy = ScaleY(240.0f);
        height = std::min(ScaleY(152.0f), SCREEN_HEIGHT - ScaleY(40.0f));
        top = cy - height * 0.5f;
        rowY = top + ScaleY(yes ? 100.0f : 80.0f);
        return CRect(
            cx - ScaleX(92.0f), rowY - ScaleY(9.0f),
            cx + ScaleX(92.0f), rowY + ScaleY(18.0f));
    }

void Gallery::Process(CMenuManager* _this) {
        CPad* pad = nullptr;
        bool deleteKey = false, click = false, mouseMoved = false, openSelected = false;
        int oldGalleryPhoto = 0, pageStart = 0, pageEnd = 0, slot = 0, column = 0, hoveredSlot = -1, i = 0;
        float mx = 0.0f, my = 0.0f;
        CRect tileRect;

        if (cameraPreviewActive) {
            ProcessCameraPreviewInput(_this);
            return;
        }

        galleryConsumeNativeInputFrame = false;
        if (numGalleryPhotos <= 0 ||
            galleryDeleteTimer > static_cast<int32_t>(CTimer::m_snTimeInMillisecondsPauseMode))
            return;
        galleryDeleteTimer = 0;

        pad = CPad::GetPad(0);
        if (!pad) return;

        if (galleryDeleteConfirmActive) {
            ProcessDeleteConfirmInput(_this, pad);
            return;
        }

        deleteKey =
            (pad->NewKeyState.del && !pad->OldKeyState.del) ||
            (pad->NewState.Select && !pad->OldState.Select);
        if (deleteKey && (!galleryFullView || galleryFullView2) &&
            currentGalleryPhoto >= 0 &&
            currentGalleryPhoto < numGalleryPhotos) {
            if (NativePages::DeleteTestEnabled() && NativePages::TryRegisterDeleteTestPage()) {
                galleryDeleteTargetPath = galleryPhotos[currentGalleryPhoto].path;
                galleryDeleteConfirmActive = false;
                galleryDeleteChoiceYes = false;
                galleryConsumeNativeInputFrame = true;
                SkyUI::currentInput = SkyUI::INPUT_STANDARD;
                _this->m_bStandardInput = true;
                NativePages::deleteScope = 0;
                PlayGallerySound(SkyUI::FE_SOUND_ENTER);
                _this->SwitchToNewScreen(NativePages::deleteChoicePageId);
                _this->m_nCurrentMenuEntry = NativePages::deleteNoRow;
                _this->m_nHoverOption = NativePages::deleteNoRow;
                SkyUI::ClearInput();
                return;
            }
            PlayGallerySound(SkyUI::FE_SOUND_ENTER);
            galleryDeleteConfirmActive = true;
            galleryDeleteChoiceYes = false;
            galleryDeleteTargetPath = galleryPhotos[currentGalleryPhoto].path;
            galleryConsumeNativeInputFrame = true;
            SkyUI::ClearInput();
            return;
        }

        if (galleryFullView2 && !cameraPreviewActive) {
            HandleFullViewSkipNav(pad, true);
            return;
        }

        if (cameraPreviewActive) {
            galleryFullView = true;
            HandleFullViewSkipNav(pad, false);
            return;
        }

        if (!Settings::gallery.tileGallery) {
            galleryFullView = true;
            HandleHorizontalPhotoNav(_this, pad, true);
            return;
        }

        oldGalleryPhoto = currentGalleryPhoto;
        if (!galleryFullView) {
            MenuNav::UpdateMouse(_this);
            pageStart = (currentGalleryPhoto / 6) * 6;
            pageEnd = std::min(pageStart + 6, numGalleryPhotos);
            slot = currentGalleryPhoto - pageStart;
            column = slot % 3;

            click = pad->NewMouseControllerState.lmb && !pad->OldMouseControllerState.lmb;
            mouseMoved =
                _this->m_nMousePosX != _this->m_nMouseOldPosX ||
                _this->m_nMousePosY != _this->m_nMouseOldPosY;
            if (_this->m_bShowMouse) {
                mx = static_cast<float>(_this->m_nMousePosX);
                my = static_cast<float>(_this->m_nMousePosY);
                for (i = 0; i < 6 && pageStart + i < pageEnd; ++i) {
                    tileRect = TileHitbox(i);
                    if (mx >= tileRect.left && mx <= tileRect.right &&
                        my >= tileRect.top && my <= tileRect.bottom) {
                        hoveredSlot = i;
                        break;
                    }
                }
                if (hoveredSlot >= 0 && (mouseMoved || click))
                    currentGalleryPhoto = pageStart + hoveredSlot;
            }

            if (Input::GetLeft()) {
                if (slot > 0) --currentGalleryPhoto;
            } else if (Input::GetRight()) {
                if (currentGalleryPhoto + 1 < pageEnd) ++currentGalleryPhoto;
            } else if (Input::GetUp() || Input::GetWheelUp()) {
                if (slot >= 3) currentGalleryPhoto -= 3;
                else if (pageStart >= 6)
                    currentGalleryPhoto = std::min(pageStart - 3 + column, pageStart - 1);
            } else if (Input::GetDown() || Input::GetWheelDown()) {
                if (slot < 3 && currentGalleryPhoto + 3 < pageEnd)
                    currentGalleryPhoto += 3;
                else if (pageStart + 6 < numGalleryPhotos)
                    currentGalleryPhoto = std::min(pageStart + 6 + column, numGalleryPhotos - 1);
            }

            openSelected = Input::GetEnter() || (click && hoveredSlot >= 0);
            if (openSelected) {
                PlayGallerySound(SkyUI::FE_SOUND_ENTER);
                galleryFullView = true;
                galleryFullView2 = false;
                SkyUI::ClearInput();
            }
            if (currentGalleryPhoto != oldGalleryPhoto)
                PlayGallerySound(SkyUI::FE_SOUND_SWITCH);
        } else {
            HandleHorizontalPhotoNav(_this, pad, true);
        }
    }

CRect Gallery::ScaleImage(float imageWidth, float imageHeight, float targetWidth, float targetHeight, float x, float y) {
        float scale = 0.0f, w = 0.0f, h = 0.0f;

        scale = std::min(targetWidth / std::max(imageWidth, 1.0f), targetHeight / std::max(imageHeight, 1.0f));
        w = imageWidth * scale * 0.5f;
        h = imageHeight * scale * 0.5f;
        return {x - w, y - h, x + w, y + h};
    }

void Gallery::Scan(CMenuManager* _this) {
        std::filesystem::path selectedPath;

        if (!scanGalleryPhotos) return;
        selectedPath = currentGalleryPhoto >= 0 && currentGalleryPhoto < numGalleryPhotos ? galleryPhotos[currentGalleryPhoto].path : std::filesystem::path{};
        Shutdown();
        if (!Directory().empty()) {
            for (const auto& path : ScanFiles(Directory())) {
                if (path == selectedPath) currentGalleryPhoto = static_cast<int>(galleryPhotos.size());
                galleryPhotos.push_back({path, nullptr, false});
            }
        }
        numGalleryPhotos = static_cast<int>(galleryPhotos.size());
        if (!numGalleryPhotos) MenuNav::EscTab(_this, false);
        scanGalleryPhotos = false;
    }

void Gallery::LoadCurrentPhoto() {
        int i = 0, firstVisible = 0;
        bool keepTexture = false;

        if (currentGalleryPhoto < 0 || currentGalleryPhoto >= numGalleryPhotos) return;
        firstVisible = (currentGalleryPhoto / 6) * 6;
        for (i = 0; i < numGalleryPhotos; ++i) {
            auto& photo = galleryPhotos[i];
            keepTexture = galleryFullView
                ? (i == currentGalleryPhoto)
                : (i >= firstVisible && i < firstVisible + 6);

            if (!keepTexture && photo.texture) {
                RwTextureDestroy(photo.texture);
                photo.texture = nullptr;
                photo.attempted = false;
            }
        }
        auto& activePhoto = galleryPhotos[currentGalleryPhoto];
        if (activePhoto.texture || activePhoto.attempted) return;
        activePhoto.attempted = true;
        activePhoto.texture = ImgLoader::LoadFile(activePhoto.path.string().c_str());
        if (!activePhoto.texture) galleryStatus = GXTConfig::Get("SK_GLOAD_ERR");
    }

void Gallery::DrawDeleteConfirm() {
        float cx = 0.0f, cy = 0.0f, width = 0.0f, height = 0.0f, left = 0.0f, top = 0.0f;
        float titleY = 0.0f, questionY = 0.0f, noY = 0.0f, yesY = 0.0f, activeY = 0.0f;
        float arrowLeft = 0.0f, arrowTop = 0.0f;
        CRGBA headerColor(172, 203, 241, 255), activeColor(172, 203, 241, 255), inactiveColor(74, 90, 107, 255);
        CSprite2d& galleryArrow = FrontEndMenuManager.FrontEndSprites[MENUSPRITE_ARROW];

        if (!galleryDeleteConfirmActive) return;

        cx = SCREEN_WIDTH * 0.5f;
        cy = ScaleY(240.0f);
        width = std::min(ScaleX(440.0f), SCREEN_WIDTH - ScaleX(40.0f));
        height = std::min(ScaleY(152.0f), SCREEN_HEIGHT - ScaleY(40.0f));
        left = cx - width * 0.5f;
        top = cy - height * 0.5f;

        CSprite2d::DrawRect(CRect(left, top, left + width, top + height), CRGBA(0, 0, 0, 240));

        titleY = top + ScaleY(16.0f);
        questionY = top + ScaleY(52.0f);
        noY = top + ScaleY(80.0f);
        yesY = top + ScaleY(100.0f);
        activeY = galleryDeleteChoiceYes ? yesY : noY;

        CFont::SetProportional(true);
        CFont::SetBackground(false, false);
        CFont::SetOrientation(ALIGN_CENTER);
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetRightJustifyWrap(0.0f);
        CFont::SetDropShadowPosition(1);
        CFont::SetDropColor(CRGBA(0, 0, 0, 255));
        CFont::SetEdge(1);

        CFont::SetFontStyle(FONT_GOTHIC);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.78f), ScaleY(1.38f));
        CFont::SetColor(headerColor);
        CFont::PrintString(cx, titleY, "Delete Photo");

        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.54f), ScaleY(0.92f));
        CFont::SetColor(inactiveColor);
        CFont::PrintString(cx, questionY, GXTConfig::Get("SK_GDEL_Q"));

        CFont::SetFontStyle(FONT_MENU);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.55f), ScaleY(1.05f));
        CFont::SetColor(galleryDeleteChoiceYes ? inactiveColor : activeColor);
        CFont::PrintString(cx, noY, TheText.Get("FEM_NO"));
        CFont::SetColor(galleryDeleteChoiceYes ? activeColor : inactiveColor);
        CFont::PrintString(cx, yesY, TheText.Get("FEM_YES"));

        if (FrontEndMenuManager.m_bTexturesLoaded && galleryArrow.m_pTexture != nullptr) {
            arrowLeft = cx - ScaleX(45.0f) + ScaleX(galleryDeleteCursorOffset.x);
            arrowTop = activeY + ScaleY(2.0f) + ScaleY(galleryDeleteCursorOffset.y);
            galleryArrow.Draw(
                CRect(arrowLeft, arrowTop,
                      arrowLeft + ScaleY(galleryDeleteCursorSize.x),
                      arrowTop + ScaleY(galleryDeleteCursorSize.y)),
                activeColor);
        }
    }

void Gallery::DrawCameraSaveConfirm() {
        float cx = 0.0f, actionY = 0.0f, questionY = 0.0f, questionX = 0.0f;
        float yesY = 0.0f, noY = 0.0f, yesX = 0.0f, noX = 0.0f;
        float spriteW = 0.0f, spriteH = 0.0f, textOffset = 0.0f, yesSpriteY = 0.0f, noSpriteY = 0.0f;
        bool available = false;
        int noSprite = 0;
        const SettingsHelperPromptLayout* helperLayout = nullptr;
        CRGBA white(255, 255, 255, 255);
        CRGBA questionColor(255, 255, 255, SkyUI::GetAlpha(255));
        CRGBA actionColor(150, 150, 150, SkyUI::GetAlpha(255));

        if (!cameraPreviewActive || cameraPreviewSaveSuccessActive) return;

        cx = SCREEN_WIDTH * 0.5f;
        actionY = ScaleY(421.0f);
        questionY = actionY + ScaleY(savePhotoQuestion.y);
        questionX = cx + ScaleX(savePhotoQuestion.x);
        yesY = actionY + ScaleY(savePhotoYes.y);
        noY = actionY + ScaleY(savePhotoNo.y);

        yesX = cx - ScaleX(265.0f + savePhotoHelperSpreadX) + ScaleX(savePhotoYes.x);
        noX = cx + ScaleX(225.0f + savePhotoHelperSpreadX) + ScaleX(savePhotoNo.x);

        helperLayout = &Settings::PromptLayout(false);
        spriteW = ScaleY(HelpPrompts::SKY_HELPER_SPRITE_SIZE) * helperLayout->spriteScale.x;
        spriteH = ScaleY(HelpPrompts::SKY_HELPER_SPRITE_SIZE) * helperLayout->spriteScale.y;
        textOffset = spriteW + HelpPrompts::VisibleTextGap();
        yesSpriteY = yesY + ScaleY(1.5f);
        noSpriteY = noY + ScaleY(1.5f);

        CFont::SetProportional(true);
        CFont::SetBackground(false, false);
        CFont::SetOrientation(ALIGN_CENTER);
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetRightJustifyWrap(0.0f);
        CFont::SetDropShadowPosition(1);
        CFont::SetDropColor(CRGBA(0, 0, 0, 255));
        CFont::SetEdge(1);
        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.54f), ScaleY(0.92f));
        CFont::SetColor(questionColor);

        CFont::PrintString(questionX, questionY, GXTConfig::Get("SK_GSAVE_Q"));

        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetFontStyle(FONT_MENU);
        CFont::SetScaleForCurrentlanguage(
            ScaleX(helperLayout->textScale.x * Settings::ui.helpScale),
            ScaleY(helperLayout->textScale.y * Settings::ui.helpScale));
        CFont::SetDropShadowPosition(1);
        CFont::SetDropColor(CRGBA(0, 0, 0, SkyUI::GetAlpha(255)));
        CFont::SetEdge(1);
        CFont::SetColor(actionColor);

        if (Input::ShowControllerPrompts()) {
            auto& sprites = HelpPrompts::controllerPlayStationButtons
                ? ImgLoader::ps3btns
                : ImgLoader::x360btns;

            available = HelpPrompts::controllerPlayStationButtons
                ? ImgLoader::ps3btnsAvailable
                : ImgLoader::x360btnsAvailable;

            if (available) {
                sprites[HelpPrompts::CTRBTN_A].Draw(yesX, yesSpriteY, spriteW, spriteH, white);
                noSprite = HelpPrompts::GetLiveControllerLayout() == 1
                    ? HelpPrompts::CTRBTN_Y
                    : HelpPrompts::CTRBTN_B;
                sprites[noSprite].Draw(noX, noSpriteY, spriteW, spriteH, white);
            }
        } else if (ImgLoader::pcbtnsAvailable) {
            ImgLoader::pcbtns[HelpPrompts::PCBTN_ENTER].Draw(yesX, yesSpriteY, spriteW, spriteH, white);
            ImgLoader::pcbtns[HelpPrompts::PCBTN_ESCAPE].Draw(noX, noSpriteY, spriteW, spriteH, white);
        }

        CFont::PrintString(yesX + textOffset, yesY, GXTConfig::Get("SK_GYES"));
        CFont::PrintString(noX + textOffset, noY, GXTConfig::Get("SK_GNO"));
    }

void Gallery::DrawCameraSaveSuccess() {
        float cx = 0.0f, rowY = 0.0f, arrowX = 0.0f, arrowY = 0.0f;
        float helperX = 0.0f, helperY = 0.0f, size = 0.0f;
        bool available = false;
        CRGBA activeColor(172, 203, 241, 255), inactiveColor(74, 90, 107, 255), white(255, 255, 255, 255);
        CSprite2d& arrow = FrontEndMenuManager.FrontEndSprites[MENUSPRITE_ARROW];

        if (!cameraPreviewSaveSuccessActive) return;

        cx = SCREEN_WIDTH * 0.5f;
        CSprite2d::DrawRect(CRect(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT), CRGBA(0, 0, 0, 255));
        CFont::SetProportional(true);
        CFont::SetBackground(false, false);
        CFont::SetWrapx(SCREEN_WIDTH);
        CFont::SetRightJustifyWrap(0.0f);
        CFont::SetDropShadowPosition(1);
        CFont::SetDropColor(CRGBA(0, 0, 0, 255));
        CFont::SetEdge(1);

        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetFontStyle(FONT_GOTHIC);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.78f), ScaleY(1.38f));
        CFont::SetColor(activeColor);
        CFont::PrintString(ScaleX(Settings::gallery.saveSuccessTitlePos.x), ScaleY(Settings::gallery.saveSuccessTitlePos.y), GXTConfig::Get("SK_GTITL"));

        CFont::SetFontStyle(FONT_SUBTITLES);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.54f), ScaleY(0.92f));
        CFont::SetColor(inactiveColor);
        CFont::PrintString(ScaleX(Settings::gallery.saveSuccessMsgPos.x), ScaleY(Settings::gallery.saveSuccessMsgPos.y), GXTConfig::Get("SK_GSAVE_OK"));

        rowY = ScaleY(Settings::gallery.saveSuccessOkY);
        CFont::SetOrientation(ALIGN_CENTER);
        CFont::SetFontStyle(FONT_MENU);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.55f), ScaleY(1.05f));
        CFont::SetColor(activeColor);
        CFont::PrintString(cx, rowY, GXTConfig::Get("SK_GOK"));

        if (FrontEndMenuManager.m_bTexturesLoaded && arrow.m_pTexture) {
            arrowX = cx + ScaleX(Settings::gallery.saveSuccessArrowOffset.x);
            arrowY = rowY + ScaleY(Settings::gallery.saveSuccessArrowOffset.y);
            arrow.Draw(CRect(arrowX, arrowY, arrowX + ScaleY(22.0f), arrowY + ScaleY(36.0f)), activeColor);
        }

        helperX = ScaleX(Settings::gallery.saveSuccessHelperPos.x);
        helperY = SCREEN_HEIGHT - ScaleY(Settings::gallery.saveSuccessHelperPos.y);
        size = ScaleY(20.0f);
        if (Input::ShowControllerPrompts()) {
            auto& sprites = HelpPrompts::controllerPlayStationButtons ? ImgLoader::ps3btns : ImgLoader::x360btns;
            available = HelpPrompts::controllerPlayStationButtons ? ImgLoader::ps3btnsAvailable : ImgLoader::x360btnsAvailable;
            if (available) sprites[HelpPrompts::CTRBTN_A].Draw(helperX, helperY, size, size, white);
        } else if (ImgLoader::pcbtnsAvailable) {
            ImgLoader::pcbtns[HelpPrompts::PCBTN_ENTER].Draw(helperX, helperY, size, size, white);
        }
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetFontStyle(FONT_MENU);
        CFont::SetScaleForCurrentlanguage(ScaleX(0.55f), ScaleY(1.0f));
        CFont::SetColor(activeColor);
        CFont::PrintString(helperX + size + HelpPrompts::VisibleTextGap(), helperY, GXTConfig::Get("SK_GSEL"));
    }

void Gallery::Draw(CMenuManager* _this) {
        SkyRenderStateGuard renderState;
        int found = -1, i = 0, firstPhoto = 0, slot = 0, photoIndex = 0, column = 0, row = 0, selectedPhoto = 0;
        bool previousSpace = false, selected = false;
        float statusLeft = 0.0f, statusY = 0.0f, maxWidth = 0.0f, measuredWidth = 0.0f;
        float tileW = 0.0f, tileH = 0.0f, cx = 0.0f, cy = 0.0f, halfW = 0.0f, halfH = 0.0f;
        float photoCenterX = 0.0f, photoCenterY = 0.0f, imageWidth = 0.0f, imageHeight = 0.0f;
        float topLimit = 0.0f, bottomLimit = 0.0f, maxHeight = 0.0f, scale = 0.0f;
        float frameScale = 1.0f, frameWidth = 0.0f, frameHeight = 0.0f, w = 0.0f, h = 0.0f;
        float inset = 0.0f, innerW = 0.0f, innerH = 0.0f;
        std::string statusLine;
        char buff[32] = {};
        RwTexture* texture = nullptr;
        RwTexture* t = nullptr;
        RwRaster* raster = nullptr;
        CRect imageRect, frameRect, rect;

        Scan(_this);

        if (cameraPreviewPending && numGalleryPhotos > 0) {
            for (i = 0; i < numGalleryPhotos; ++i) {
                if (galleryPhotos[i].path == cameraPreviewPendingPath) {
                    found = i;
                    break;
                }
            }
            if (found < 0 && !cameraPreviewPendingPath.empty()) {
                for (i = 0; i < numGalleryPhotos; ++i) {
                    if (galleryPhotos[i].path.filename() == cameraPreviewPendingPath.filename()) {
                        found = i;
                        break;
                    }
                }
            }
            if (found >= 0) {
                currentGalleryPhoto = found;
                galleryFullView = true;
                cameraPreviewActive = true;
                cameraSaveConfirmPath = galleryPhotos[found].path;
                cameraPreviewPending = false;
                cameraPreviewPendingPath.clear();
            }
        }

        CFont::SetFontStyle(FONT_MENU);
        CFont::SetOrientation(ALIGN_LEFT);
        CFont::SetScale(ScaleX(0.3f), ScaleY(0.7f));
        CFont::SetColor(CRGBA(225, 225, 225, 255));

        if (galleryShowStatus && !galleryStatus.empty() &&
            !(galleryFullView && galleryFullView2 && !cameraPreviewActive)) {
            statusLine.reserve(galleryStatus.size() + 22);
            for (char ch : galleryStatus) {
                if (ch == '\r' || ch == '\n' || ch == '\t') ch = ' ';
                if (ch == ' ' && previousSpace) continue;
                statusLine.push_back(ch);
                previousSpace = (ch == ' ');
            }
            if (!statusLine.empty()) {
                statusLine += " ( " + std::to_string(numGalleryPhotos) + " )";
                statusLeft = SCREEN_WIDTH * 0.5f + ScaleX(45.0f + Settings::gallery.statusOffset.x + galleryTopStatus.x);
                statusY = ScaleY(100.0f + Settings::gallery.statusOffset.y + galleryTopStatus.y);
                maxWidth = std::max(ScaleX(80.0f), SCREEN_WIDTH - statusLeft - ScaleX(20.0f));

                CFont::SetProportional(true);
                CFont::SetFontStyle(FONT_MENU);
                CFont::SetOrientation(ALIGN_LEFT);
                CFont::SetColor(CRGBA(galleryTopTextColor.r, galleryTopTextColor.g, galleryTopTextColor.b, SkyUI::GetAlpha(255)));
                CFont::SetScaleForCurrentlanguage(ScaleX(galleryTopTextScale.x), ScaleY(galleryTopTextScale.y));
                measuredWidth = CFont::GetStringWidth(statusLine.c_str(), true);
                if (measuredWidth > maxWidth && measuredWidth > 0.0f) {
                    CFont::SetScaleForCurrentlanguage(
                        ScaleX(galleryTopTextScale.x * (maxWidth / measuredWidth)),
                        ScaleY(galleryTopTextScale.y));
                }
                CFont::SetWrapx(SCREEN_WIDTH - ScaleX(10.0f));
                CFont::SetRightJustifyWrap(0.0f);
                CFont::PrintString(statusLeft, statusY, statusLine.c_str());
                CFont::SetScale(ScaleX(0.3f), ScaleY(0.7f));
                CFont::SetOrientation(ALIGN_LEFT);
            }
        }

        if (SkyUI::currentInput == SkyUI::INPUT_TAB) {
            CFont::SetProportional(true);
            CFont::SetBackground(false, false);
            CFont::SetOrientation(ALIGN_CENTER);
            CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 100.0f));
            CFont::SetDropShadowPosition(2);
            CFont::SetDropColor(CRGBA(0, 0, 0, 255));
            CFont::SetColor(HudColour.GetRGB(HUD_COLOUR_ORANGE, 255));
            CFont::SetFontStyle(FONT_PRICEDOWN);
            CFont::SetScale(ScaleX(2.1f), ScaleY(3.3f));

            snprintf(buff, sizeof(buff), "%d", numGalleryPhotos);
            CFont::PrintString(SCREEN_WIDTH / 2, ScaleY(161.0f), buff);

            CFont::SetDropShadowPosition(2);
            CFont::SetColor(CRGBA(80, 100, 123, 255));
            CFont::SetFontStyle(FONT_MENU);
            CFont::SetOrientation(ALIGN_LEFT);
            CFont::SetScale(ScaleX(0.41f), ScaleY(0.89f));

            strcpy(gString, GXTConfig::Get("FEG_HOW"));
            if (!Input::ShowControllerPrompts())
                CMessages::InsertPlayerControlKeysInString(gString);
            CFont::PrintString(ScaleXKeepCentered(100.0f), ScaleY(247.0f), gString);
        } else if (Settings::gallery.tileGallery && !galleryFullView) {
            if (numGalleryPhotos <= 0)
                return;

            firstPhoto = (currentGalleryPhoto / 6) * 6;
            tileW = ScaleX(Settings::gallery.gridTileSize.x);
            tileH = ScaleY(Settings::gallery.gridTileSize.y);

            for (slot = 0; slot < 6; ++slot) {
                photoIndex = firstPhoto + slot;
                if (photoIndex >= numGalleryPhotos)
                    break;

                frameRect = TileHitbox(slot);
                cx = (frameRect.left + frameRect.right) * 0.5f;
                cy = (frameRect.top + frameRect.bottom) * 0.5f;

                CSprite2d::DrawRect(frameRect, CRGBA(0, 0, 0, 255));

                selectedPhoto = currentGalleryPhoto;
                currentGalleryPhoto = photoIndex;
                LoadCurrentPhoto();
                currentGalleryPhoto = selectedPhoto;

                texture = galleryPhotos[photoIndex].texture;
                if (texture && texture->raster) {
                    imageRect = ScaleImage(texture->raster->width, texture->raster->height, tileW, tileH, cx, cy);
                    DrawTexturedRect(imageRect, texture);
                }

                selected = (photoIndex == currentGalleryPhoto);
                DrawUnfilledRect(
                    cx, cy, ScaleY(selected ? 4.0f : 2.0f), tileW, tileH,
                    selected ? CRGBA(215, 146, 24, 255) : CRGBA(100, 100, 100, 255));
            }

            DrawDeleteConfirm();
        } else {
            if (currentGalleryPhoto < 0 || currentGalleryPhoto >= numGalleryPhotos)
                return;

            LoadCurrentPhoto();

            t = galleryPhotos[currentGalleryPhoto].texture;
            raster = t ? RwTextureGetRaster(t) : nullptr;
            frameRect = FullViewFrameRect(galleryFullView2);
            photoCenterX = (frameRect.left + frameRect.right) * 0.5f;
            photoCenterY = (frameRect.top + frameRect.bottom) * 0.5f;
            frameWidth = frameRect.right - frameRect.left;
            frameHeight = frameRect.bottom - frameRect.top;
            w = frameWidth * 0.5f;
            h = frameHeight * 0.5f;

            CSprite2d::DrawRect(frameRect, HudColour.GetRGB(HUD_COLOUR_BLACK, 255));

            if (t && raster) {
                inset = std::min(ScaleY(4.0f), std::min(w, h) * 0.25f);
                innerW = std::max(1.0f, frameWidth - inset * 2.0f);
                innerH = std::max(1.0f, frameHeight - inset * 2.0f);
                rect = CRect(photoCenterX - innerW * 0.5f, photoCenterY - innerH * 0.5f,
                             photoCenterX + innerW * 0.5f, photoCenterY + innerH * 0.5f);

                DrawTexturedRect(rect, t);

                CFont::SetProportional(true);
                CFont::SetBackground(false, false);
                CFont::SetOrientation(ALIGN_RIGHT);
                CFont::SetWrapx(ScaleXKeepCentered(DEFAULT_SCREEN_WIDTH - 100.0f));
                CFont::SetDropShadowPosition(0);
                CFont::SetEdge(2);
                CFont::SetDropColor(CRGBA(0, 0, 0, 255));
                CFont::SetColor(HudColour.GetRGB(HUD_COLOUR_WHITE, 255));
                CFont::SetFontStyle(FONT_PRICEDOWN);
                CFont::SetScale(ScaleX(0.8f), ScaleY(0.8f));

                snprintf(buff, sizeof(buff), "%d/%d ( %d )", currentGalleryPhoto + 1, numGalleryPhotos, numGalleryPhotos);
                CFont::PrintString(frameRect.right - ScaleX(Settings::gallery.fullView1CounterOffset.x), frameRect.bottom - ScaleY(Settings::gallery.fullView1CounterOffset.y), buff);
            }

            DrawUnfilledRect(photoCenterX, photoCenterY, ScaleY(4.0f), frameWidth, frameHeight, HudColour.GetRGB(HUD_COLOUR_BLACK, 255));
            DrawUnfilledRect(photoCenterX, photoCenterY, ScaleY(3.0f), frameWidth, frameHeight, HudColour.GetRGB(HUD_COLOUR_GREYDARK, 255));
            DrawDeleteConfirm();
        }
    }

#endif
