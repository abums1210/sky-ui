#pragma once
#include "BuildConfig.h"

#if defined(GTASA)
#include "plugin.h"
#include "CMenuManager.h"
#include "CSprite2d.h"
#include <filesystem>
#include <string>
#include <vector>

struct tGalleryPhoto {
    std::filesystem::path path;
    RwTexture* texture;
    bool attempted;
};

class Gallery {
public:
    static inline bool scanGalleryPhotos = true;
    static inline int32_t numGalleryPhotos = 0;
    static inline std::vector<tGalleryPhoto> galleryPhotos = {};
    static inline int32_t currentGalleryPhoto = 0;
    static inline bool galleryFullView = false;
    static inline bool galleryFullView2 = false;

    static inline CVector2D savePhotoQuestion = { 0.0f, 0.0f };
    static inline CVector2D savePhotoYes = { 0.0f, 0.0f };
    static inline CVector2D savePhotoNo = { 0.0f, 0.0f };
    static inline float savePhotoHelperSpreadX = 0.0f;

    static inline bool cameraPreviewPending = false;
    static inline bool cameraPreviewActive = false;
    static inline bool cameraPreviewSaveSuccessActive = false;
    static inline bool cameraPreviewStartupRequested = false;
    static inline bool cameraPreviewOpenedFrontend = false;
    static inline std::filesystem::path cameraPreviewPendingPath;
    static inline std::filesystem::path cameraSaveConfirmPath;
    static inline bool cameraSecondaryLatched = false;
    static inline DWORD cameraSecondaryLatchTick = 0;

    static inline bool galleryDeleteConfirmActive = false;
    static inline bool galleryDeleteChoiceYes = false;
    static inline bool galleryConsumeNativeInputFrame = false;
    static inline std::filesystem::path galleryDeleteTargetPath;
    static inline int32_t galleryDeleteTimer = 0;

    static inline CVector2D galleryDeleteCursorOffset = { 0.0f, 0.0f };
    static inline CVector2D galleryDeleteCursorSize = { 22.0f, 36.0f };

    static inline CVector2D galleryTopStatus = { -200.0f, 0.0f };
    static inline CVector2D galleryTopSave = { 0.0f, 0.0f };
    static inline CVector2D galleryTopTextScale = { 0.30f, 0.70f };
    static inline CRGBA galleryTopTextColor = CRGBA(225, 225, 225, 255);
    static inline bool galleryShowSaveHelper = false;
    static inline bool galleryShowStatus = false;

    static inline std::filesystem::path galleryDirectory;
    static inline std::string galleryStatus;

    static void SyncFromSettings();
    static void ReloadPositionSettings();
    static void ReloadDeleteCursorSettings();
    static void ReloadTopRowSettings();

    static const std::filesystem::path& Directory();
    static void ResetCameraPreviewState();
    static void Shutdown();
    static bool ProcessDeletePic(CMenuManager* menu);
    static bool ProcessDeleteAll(CMenuManager* menu);
    static CRect DeleteChoiceHitbox(bool yes);
    static void Process(CMenuManager* _this);
    static CRect ScaleImage(float imageWidth, float imageHeight, float targetWidth, float targetHeight, float x, float y);
    static std::vector<std::filesystem::path> ScanFiles(const std::filesystem::path& directory);
    static void Scan(CMenuManager* _this);
    static void LoadCurrentPhoto();
    static void DrawDeleteConfirm();
    static void DrawCameraSaveConfirm();
    static void DrawCameraSaveSuccess();
    static void Draw(CMenuManager* _this);
};
#endif
