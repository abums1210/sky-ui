#include "NativePages.h"
#include "SkyUI.h"

#ifdef GTASA
static bool OpenSharedMenuBlock(HANDLE& handle, void*& view, SkyNativeSharedMenuBlock*& shared, int32_t minUsedPages) {
    const SkyNativeMenuControllerBlock* controller = nullptr;
    const CMenuScreen* liveTable = nullptr;

    handle = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, "GTA_PLUGIN_SDK");
    if (!handle)
        return false;

    view = MapViewOfFile(handle, FILE_MAP_ALL_ACCESS, 0, 0, 0);
    if (!view) {
        CloseHandle(handle);
        handle = nullptr;
        return false;
    }

    controller = reinterpret_cast<const SkyNativeMenuControllerBlock*>(view);
    if (controller->version == 1 &&
        controller->data != nullptr &&
        controller->dataSize >= sizeof(SkyNativeSharedMenuBlock)) {
        shared = reinterpret_cast<SkyNativeSharedMenuBlock*>(controller->data);
        liveTable = *reinterpret_cast<CMenuScreen**>(0x576B38);
        if (shared->pages && shared->pages == liveTable &&
            shared->usedPages >= minUsedPages && shared->usedPages < 126) {
            return true;
        }
    }

    UnmapViewOfFile(view);
    CloseHandle(handle);
    view = nullptr;
    handle = nullptr;
    shared = nullptr;
    return false;
}

static void CloseSharedMenuBlock(HANDLE handle, void* view) {
    if (view) UnmapViewOfFile(view);
    if (handle) CloseHandle(handle);
}

bool NativePages::TryRegisterDeleteTestPage() {
        HANDLE handle = nullptr;
        void* view = nullptr;
        SkyNativeSharedMenuBlock* shared = nullptr;
        bool success = false, isNo = false, isYes = false;
        int32_t newId = 0, choiceId = 0;
        int noCount = 0, yesCount = 0, noRow = -1, yesRow = -1, i = 0;
        CMenuScreen* page = nullptr;
        CMenuScreen* choice = nullptr;

        if (deleteTestPageId >= 0)
            return true;
        if (!SkyUI::modLoader)
            return false;
        if (!OpenSharedMenuBlock(handle, view, shared, 47))
            return false;

        newId = shared->usedPages;
        page = &shared->pages[newId];
        *page = shared->pages[MENUPAGE_EXIT];
        page->m_nPreviousPage = SkyUI::MENUPAGE_GALLERY;
        page->m_nParentEntry = 0;

        for (i = 0; i < NUM_ENTRIES; ++i) {
            auto& entry = page->m_aEntries[i];
            isNo = strcmp(entry.m_EntryName, "FEM_NO") == 0;
            isYes = strcmp(entry.m_EntryName, "FEM_YES") == 0;
            if (strcmp(entry.m_EntryName, "FEQ_SRE") == 0) {
                entry.m_nAction = 1;
                continue;
            }
            if (isNo) { ++noCount; noRow = i; }
            if (isYes) { ++yesCount; yesRow = i; }
            entry.m_nAction = 0;
            entry.m_nTargetMenu = SkyUI::MENUPAGE_GALLERY;
            if (isNo || isYes) {
                entry.m_nAction = 5;
                entry.m_nSaveSlot = 11;
            }
        }

        if (noCount != 1 || yesCount != 1) {
            memset(page, 0, sizeof(*page));
            CloseSharedMenuBlock(handle, view);
            return false;
        }

        choiceId = newId + 1;
        choice = &shared->pages[choiceId];
        *choice = *page;
        choice->m_nPreviousPage = SkyUI::MENUPAGE_GALLERY;
        choice->m_nParentEntry = 0;
        page->m_nPreviousPage = choiceId;
        for (i = 0; i < NUM_ENTRIES; ++i) {
            auto& e = choice->m_aEntries[i];
            if (i == noRow) {
                strcpy_s(e.m_EntryName, sizeof(e.m_EntryName), "SK_DONE");
                e.m_nTargetMenu = newId;
            } else if (i == yesRow) {
                strcpy_s(e.m_EntryName, sizeof(e.m_EntryName), "SK_DALL");
                e.m_nTargetMenu = newId;
            }
            if (i == noRow) page->m_aEntries[i].m_nTargetMenu = choiceId;
        }

        shared->usedPages = static_cast<int16_t>(newId + 2);
        deleteNoRow = noRow;
        deleteYesRow = yesRow;
        deleteChoicePageId = choiceId;
        deleteTestPageId = newId;
        success = true;

        CloseSharedMenuBlock(handle, view);
        return success;
    }

bool NativePages::TryRegisterCameraSuccessPage() {
        HANDLE handle = nullptr;
        void* view = nullptr;
        SkyNativeSharedMenuBlock* shared = nullptr;
        bool ok = false;
        int id = 0, okCount = 0, i = 0;
        CMenuScreen* dest = nullptr;

        if (cameraSuccessPageId >= 0) return true;
        if (!SkyUI::modLoader || !TryRegisterDeleteTestPage()) return false;
        if (!OpenSharedMenuBlock(handle, view, shared, 49) || deleteTestPageId < 0) {
            CloseSharedMenuBlock(handle, view);
            return false;
        }

        id = shared->usedPages;
        dest = &shared->pages[id];
        *dest = shared->pages[deleteTestPageId];
        dest->m_nPreviousPage = SkyUI::MENUPAGE_GALLERY;
        dest->m_nParentEntry = 0;
        for (i = 0; i < NUM_ENTRIES; ++i) {
            auto& e = dest->m_aEntries[i];
            if (strcmp(e.m_EntryName, "FEM_YES") == 0) {
                strcpy_s(e.m_EntryName, sizeof(e.m_EntryName), "SK_COK");
                e.m_nAction = 5;
                e.m_nTargetMenu = id;
                ++okCount;
            } else if (strcmp(e.m_EntryName, "FEQ_SRE") == 0) {
                e.m_nAction = 1;
            } else {
                e.m_EntryName[0] = '\0';
                e.m_nAction = 0;
            }
        }
        if (okCount == 1) {
            shared->usedPages = static_cast<int16_t>(id + 1);
            cameraSuccessPageId = id;
            ok = true;
        } else {
            memset(dest, 0, sizeof(*dest));
        }

        CloseSharedMenuBlock(handle, view);
        return ok;
    }

bool NativePages::IsCameraSuccessPage(const CMenuManager* menu) {
        return menu && cameraSuccessPageId >= 0 &&
            menu->m_nCurrentMenuPage == cameraSuccessPageId;
    }

bool NativePages::TryRegisterPhotoRemovedPage() {
        HANDLE handle = nullptr;
        void* view = nullptr;
        SkyNativeSharedMenuBlock* shared = nullptr;
        bool ok = false;
        int id = 0, count = 0, i = 0;
        CMenuScreen* dest = nullptr;

        if (photoRemovedPageId >= 0) return true;
        if (!SkyUI::modLoader || !TryRegisterCameraSuccessPage()) return false;
        if (!OpenSharedMenuBlock(handle, view, shared, 50) || cameraSuccessPageId < 0) {
            CloseSharedMenuBlock(handle, view);
            return false;
        }

        id = shared->usedPages;
        dest = &shared->pages[id];
        *dest = shared->pages[cameraSuccessPageId];
        dest->m_nPreviousPage = SkyUI::MENUPAGE_GALLERY;
        dest->m_nParentEntry = 0;
        for (i = 0; i < NUM_ENTRIES; ++i) {
            auto& e = dest->m_aEntries[i];
            if (strcmp(e.m_EntryName, "SK_COK") == 0) {
                strcpy_s(e.m_EntryName, sizeof(e.m_EntryName), "SK_ROK");
                e.m_nAction = 5;
                e.m_nTargetMenu = id;
                ++count;
            }
        }
        if (count == 1) {
            shared->usedPages = static_cast<int16_t>(id + 1);
            photoRemovedPageId = id;
            ok = true;
        } else {
            memset(dest, 0, sizeof(*dest));
        }

        CloseSharedMenuBlock(handle, view);
        return ok;
    }

bool NativePages::IsPhotoRemovedPage(const CMenuManager* menu) {
        return menu && photoRemovedPageId >= 0 &&
            menu->m_nCurrentMenuPage == photoRemovedPageId;
    }

bool NativePages::DeleteTestEnabled() { return true; }

#endif
#ifdef GTASA
void NativePages::LoadModLoaderConfigFallback() {
        const char* path = nullptr;
        char maxLogSize[32] = {};

        path = GAME_PATH((char*)"modloader\\.data\\config.ini");
        modLoaderConfigFallback.enableLog = GetPrivateProfileIntA("Config", "EnableLog", 0, path) != 0;
        modLoaderConfigFallback.immediateFlush = GetPrivateProfileIntA("Config", "ImmediateFlushLog", 0, path) != 0;
        modLoaderConfigFallback.autoRefresh = GetPrivateProfileIntA("Config", "AutoRefresh", 1, path) != 0;

        GetPrivateProfileStringA("Config", "MaxLogSize", "5242880", maxLogSize, sizeof(maxLogSize), path);
        modLoaderConfigFallback.maxLogSize = _strtoui64(maxLogSize, nullptr, 10);
        snprintf(
            modLoaderConfigFallback.maxLogSizeText,
            sizeof(modLoaderConfigFallback.maxLogSizeText),
            "%lluMB",
            static_cast<unsigned long long>(modLoaderConfigFallback.maxLogSize / 1048576ULL));
        modLoaderConfigFallback.loaded = true;
    }

const char* NativePages::GetModLoaderConfigFallbackValue(CMenuManager* menu, int32_t entryIndex) {
    CMenuScreen** modLoaderScreens = nullptr;
    const char* name = nullptr;

    if (!SkyUI::modLoader || menu->m_nCurrentMenuPage != SkyUI::MENUPAGE_MODLOADER)
        return nullptr;

    modLoaderScreens = reinterpret_cast<CMenuScreen**>(0x576B38);
    if (!modLoaderScreens || !*modLoaderScreens || entryIndex < 0 || entryIndex >= NUM_ENTRIES)
        return nullptr;

    if (!modLoaderConfigFallback.loaded)
        LoadModLoaderConfigFallback();

    name = (*modLoaderScreens)[SkyUI::MENUPAGE_MODLOADER].m_aEntries[entryIndex].m_EntryName;
    if (!strcmp(name, "ML_F0EL") || !strcmp(name, "SK_MLEL"))
        return modLoaderConfigFallback.enableLog ? GXTConfig::Get("FEM_ON") : GXTConfig::Get("FEM_OFF");
    if (!strcmp(name, "ML_F0LF") || !strcmp(name, "SK_MLLF"))
        return modLoaderConfigFallback.immediateFlush ? GXTConfig::Get("FEM_ON") : GXTConfig::Get("FEM_OFF");
    if (!strcmp(name, "ML_F0LS") || !strcmp(name, "SK_MLLS"))
        return modLoaderConfigFallback.maxLogSizeText;
    if (!strcmp(name, "ML_F0RA") || !strcmp(name, "SK_MLRA"))
        return modLoaderConfigFallback.autoRefresh ? GXTConfig::Get("FEM_ON") : GXTConfig::Get("FEM_OFF");
    return nullptr;
}

const char* NativePages::DeletePageText(const char* key) {
        if (!key) return nullptr;
        if (photoRemovedPageId >= 0 &&
            FrontEndMenuManager.m_nCurrentMenuPage == photoRemovedPageId) {
            if (strcmp(key, "FEP_QUI") == 0) return GXTConfig::Get("SK_GTITL");
            if (strcmp(key, "FEQ_SRE") == 0)
                return GXTConfig::Get("SK_GREM_OK");
            if (strcmp(key, "SK_ROK") == 0) return GXTConfig::Get("SK_GOK");
            return nullptr;
        }
        if (cameraSuccessPageId >= 0 &&
            FrontEndMenuManager.m_nCurrentMenuPage == cameraSuccessPageId) {
            if (strcmp(key, "FEP_QUI") == 0) return GXTConfig::Get("SK_GTITL");
            if (strcmp(key, "FEQ_SRE") == 0)
                return GXTConfig::Get("SK_GSAVE_OK");
            if (strcmp(key, "SK_COK") == 0) return GXTConfig::Get("SK_GOK");
            return nullptr;
        }
        if (deleteTestPageId < 0) return nullptr;
        const int page = FrontEndMenuManager.m_nCurrentMenuPage;
        if (page != deleteTestPageId &&
            page != deleteChoicePageId) return nullptr;
        if (strcmp(key, "FEP_QUI") == 0) return GXTConfig::Get("SK_GDEL_TITL");
        if (strcmp(key, "SK_DONE") == 0) return GXTConfig::Get("SK_DONE");
        if (strcmp(key, "SK_DALL") == 0) return GXTConfig::Get("SK_DALL");
        if (strcmp(key, "FEQ_SRE") == 0) {
            if (page == deleteChoicePageId)
                return GXTConfig::Get("SK_GDEL_CHOICE");
            return deleteScope == 1
                ? GXTConfig::Get("SK_GDEL_ALL_Q")
                : GXTConfig::Get("SK_GDEL_ONE_Q");
        }
        return nullptr;
    }

bool NativePages::IsDeletePage(const CMenuManager* menu) {
        return menu && deleteTestPageId >= 0 &&
            (menu->m_nCurrentMenuPage == deleteTestPageId ||
             menu->m_nCurrentMenuPage == deleteChoicePageId);
    }

void NativePages::ClampDeleteSelection(CMenuManager* menu) {
        if (!IsDeletePage(menu) || deleteNoRow < 0 ||
            deleteYesRow < 0) return;
        const int row = menu->m_nCurrentMenuEntry;
        if (row != deleteNoRow && row != deleteYesRow) {
            // Only NO and YES are interactive. Default to NO.
            menu->m_nCurrentMenuEntry = deleteNoRow;
            menu->m_nHoverOption = deleteNoRow;
        }
    }

#endif
