#include "BuildConfig.h"
#if SKYUI_IS_LCS
#include "plugin.h"
#include "LoadingScreen.h"
#include "CTxdStore.h"
#include "CFileMgr.h"
#include "CTimer.h"
#include "Utility.h"
#include "CScene.h"
#include "CGeneral.h"
#include "CMenuManager.h"
#include "Settings.h"
#include "Timer.h"

#include <algorithm>
#include <iomanip>
#include <list>
#include <numeric>
#include <random>
#include <vector>

#include "dxsdk/d3d9.h"
#pragma comment(lib, "d3d9")

static void LoadingAudioThreadProc() {
    int32_t res = 0;

    if (RsGlobal.quit)
        return;

    if (CLoadingScreen::m_loadSampleToPlay == -1) {
        res = std::uniform_int<int32_t>(0, NUM_LOAD_SAMPLES - 1)(std::mt19937{ std::random_device{}() });
        CLoadingScreen::m_loadSampleToPlay = res;
    }

    while (CLoadingScreen::m_loadingVolumeMult > 0.1f) {
        CLoadingScreen::sampleManager->AddSampleToQueue((uint8_t)(80 * CLoadingScreen::m_loadingVolumeMult), 0, CLoadingScreen::m_loadSampleToPlay, true, {}, 8, false);
        CLoadingScreen::sampleManager->Process();
    }

    CLoadingScreen::sampleManager->StopAllChannels();
}

void CLoadingScreen::Init(bool loaded) {
    if (IsActive()) {
        return;
    }

    if (!loaded) {
        LoadSplashes(false, false);
    }

    m_currDisplayedSplash = -1;
    m_timeSinceLastScreen = GetClockTime();
    m_FadeAlpha = 0;
    m_bActive = true;
}

void CLoadingScreen::Shutdown() {
    int32_t slot;

    if (!IsActive()) {
        return;
    }

    for (auto& splash : m_aSplashes) {
        splash.sprite.Delete();

        slot = CTxdStore::FindTxdSlot(splash.slot.c_str());
        if (slot != -1) {
            CTxdStore::RemoveTxdSlot(slot);
        }
    }

    m_bActive = false;
}

void CLoadingScreen::RenderSplash() {
    CRect rect(-5.0f, -5.0f, SCREEN_WIDTH + 5.0f, SCREEN_HEIGHT + 5.0f);
    CRGBA color(255, 255, 255, 255);

    CSprite2d::InitPerFrame();
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, (void*)rwTEXTUREADDRESSCLAMP);

    if (m_bFading) {
        GetCurrentDisplayedSplash().Draw(rect, color);

        if (m_currDisplayedSplash > 0)
            GetGTALogo().Draw(ScaleX(Settings::loadingScreenLayout.logoPos.x), SCREEN_HEIGHT - ScaleY(Settings::loadingScreenLayout.logoPos.y), ScaleX(Settings::loadingScreenLayout.logoSize.x), ScaleY(Settings::loadingScreenLayout.logoSize.y), color);

        if (m_bFadeInNextSplashFromBlack || m_bFadeOutCurrSplashToBlack) {
            color.Set(0, 0, 0);
            color.a = (m_bFadeInNextSplashFromBlack) ? 255 - m_FadeAlpha : m_FadeAlpha;

            CSprite2d::DrawRect(rect, color);
        }
        else {
            color.a = 255 - m_FadeAlpha;

            m_aSplashes[m_currDisplayedSplash - 1].sprite.Draw(rect, color);

            if (m_currDisplayedSplash - 1 > 0)
                GetGTALogo().Draw(ScaleX(Settings::loadingScreenLayout.logoPos.x), SCREEN_HEIGHT - ScaleY(Settings::loadingScreenLayout.logoPos.y), ScaleX(Settings::loadingScreenLayout.logoSize.x), ScaleY(Settings::loadingScreenLayout.logoSize.y), color);
        }
    }
    else if (!m_bReadyToDelete) {
        GetCurrentDisplayedSplash().Draw(rect, color);

        if (m_currDisplayedSplash > 0)
            GetGTALogo().Draw(ScaleX(Settings::loadingScreenLayout.logoPos.x), SCREEN_HEIGHT - ScaleY(Settings::loadingScreenLayout.logoPos.y), ScaleX(Settings::loadingScreenLayout.logoSize.x), ScaleY(Settings::loadingScreenLayout.logoSize.y), color);
    }
}

void CLoadingScreen::LoadSplashes(bool starting, bool nvidia) {
    int32_t numSplashes, i, slot;
    uint8_t screenIdx[NUM_SPLASHES];
    LARGE_INTEGER pc;
    std::string slotName, txdName;

    numSplashes = starting ? 1 : (NUM_SPLASHES);
    std::iota(std::begin(screenIdx), std::end(screenIdx), 0);

    QueryPerformanceCounter(&pc);
    srand(pc.u.LowPart);

    if (!starting)
        std::shuffle(std::begin(screenIdx) + 1, std::end(screenIdx) - 1, std::mt19937{ std::random_device{}() });

    CFileMgr::SetDir("TXD\\");

    std::fill(m_aSplashes.begin(), m_aSplashes.end(), LoadSc());

    for (i = 0; i < numSplashes; i++) {
        if (starting) {
            slotName = nvidia ? "nvidia" : "eax";
        }
        else if (i >= numSplashes - 1) {
            slotName = "gtalogo";
        }
        else {
            slotName = std::format("loadsc{}", screenIdx[i]);
        }

        txdName = slotName;
        txdName += ".txd";

        slot = CTxdStore::AddTxdSlot(slotName.c_str());
        CTxdStore::LoadTxd(slot, txdName.c_str());
        CTxdStore::AddRef(slot);
        CTxdStore::PushCurrentTxd();
        CTxdStore::SetCurrentTxd(slot);

        m_aSplashes[i].slot = slotName;
        m_aSplashes[i].sprite.SetTexture((char*)slotName.c_str());

        CTxdStore::PopCurrentTxd();
    }
    CFileMgr::SetDir("");
}

float CLoadingScreen::GetClockTime(bool ignorePauseTime) {
    float time = (float)RsTimer() / 1000.0f;
    return ignorePauseTime ? time : time - m_PauseTime;
}

void CLoadingScreen::Continue() {
    if (!IsActive())
        return;

    m_bWantToPause = false;
    if (m_bPaused) {
        m_bPaused = false;
        m_PauseTime = GetClockTime() - m_ClockTimeOnPause + m_PauseTime;
    }
}

void CLoadingScreen::RenderLoadingBar() {
    if (m_TimeBarAppeared == 0.0f) {
        m_TimeBarAppeared = GetClockTime();
    }

    if (m_bLegalScreen || gfLoadingPercentage <= 0.0f || gfLoadingPercentage >= 100.0f)
        return;

    DrawProgressBar(
        ScaleX(Settings::loadingScreenLayout.barPos.x),
        SCREEN_HEIGHT - ScaleY(Settings::loadingScreenLayout.barPos.y),
        ScaleX(Settings::loadingScreenLayout.barSize.x),
        ScaleY(Settings::loadingScreenLayout.barSize.y),
        gfLoadingPercentage / 100.0f,
        Settings::loadingScreenLayout.barFillColor,
        Settings::loadingScreenLayout.barBgColor);
}

void CLoadingScreen::StartFading() {
    m_bFading = true;
    m_FadeAlpha = 0;
    m_StartFadeTime = GetClockTime(false);
}

void CLoadingScreen::DisplayPCScreen() {
    if (RwCameraBeginUpdate(Scene.m_pCamera)) {
        SkyDefinedState2d();
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void*)(TRUE));
        RenderSplash();
        if (m_currDisplayedSplash > 0 && (!m_bFading || m_currDisplayedSplash != 1)) {
            RenderLoadingBar();
        }
        RwCameraEndUpdate(Scene.m_pCamera);
        RwCameraShowRaster(Scene.m_pCamera, RsGlobal.ps->window, rwRASTERFLIPDONTWAIT);
    }
}

void CLoadingScreen::DisplayPCScreenFix(double targetDuration, uint8_t* alpha, bool direction, float* attenuation) {
    std::chrono::high_resolution_clock::time_point startTime, currentTime;
    double frameDuration, elapsedTime;
    float amplitude;

    startTime = std::chrono::high_resolution_clock::now();
    frameDuration = 1.0 / RsGlobal.maxFPS;

    while (true) {
        currentTime = std::chrono::high_resolution_clock::now();
        elapsedTime = std::chrono::duration<double>(currentTime - startTime).count();

        if (elapsedTime >= targetDuration)
            break;

        if (alpha) {
            if (!direction)
                *alpha = 255 - (uint8_t)((elapsedTime / targetDuration) * 255);
            else
                *alpha = (uint8_t)((elapsedTime / targetDuration) * 255);
        }

        if (attenuation && alpha) {
            if (m_bFadeOutCurrSplashToBlack) {
                amplitude = m_bFadeOutCurrSplashToBlack ? (255.0f - *alpha) / 255.0f : 1.0f;
                m_loadingVolumeMult = amplitude;
            }
        }

        DisplayPCScreen();

        std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(frameDuration * 1000)));
    }
}

void CLoadingScreen::DoPCTitleFadeOut() {
    m_bFadeInNextSplashFromBlack = true;
    m_currDisplayedSplash = 0;
    m_bFading = true;

    m_FadeAlpha = 255;

    DisplayPCScreenFix(SPLASH_DURATION, nullptr, false, nullptr);

    DisplayPCScreenFix(FADE_DURATION, &m_FadeAlpha, false, nullptr);

    m_FadeAlpha = 0;
    m_bFadeInNextSplashFromBlack = true;
}

void CLoadingScreen::DoPCTitleFadeIn() {
    m_bFadeInNextSplashFromBlack = true;
    m_currDisplayedSplash = 0;
    m_bFading = true;

    DisplayPCScreenFix(FADE_DURATION, &m_FadeAlpha, true, nullptr);

    m_FadeAlpha = 255;

    DisplayPCScreen();

    m_bFading = false;
}

void CLoadingScreen::DoPCScreenChange(bool finish) {
    if (!loadingThread.joinable() && m_loadingVolumeMult > 0.0f) {
        loadingThread = std::thread(LoadingAudioThreadProc);
    }

    m_bFading = true;

    if (finish) {
        m_bFadeOutCurrSplashToBlack = true;
    }
    else {
        m_currDisplayedSplash = std::max((m_currDisplayedSplash + 1) % (std::size(m_aSplashes) - 1), (uint32_t)1);
    }

    m_FadeAlpha = 0;

    DisplayPCScreenFix(SPLASH_DURATION, nullptr, false, nullptr);

    DisplayPCScreenFix(FADE_DURATION, &m_FadeAlpha, true, &m_loadingVolumeMult);

    m_FadeAlpha = 255;
    DisplayPCScreen();

    m_bFadeInNextSplashFromBlack = false;
    m_bFading = false;

    if (finish) {
        m_loadingVolumeMult = 0.0f;
        if (loadingThread.joinable()) {
            loadingThread.join();
        }
        Shutdown();
    }
}

void CLoadingScreen::NewChunkLoaded() {
    float now, delta;

    if (!IsActive())
        return;

    ++m_numChunksLoaded;
    if (m_chunkBarAppeared != -1) {
        gfLoadingPercentage = (float)(m_numChunksLoaded - m_chunkBarAppeared) / ((float)NUM_CHUNKS - (float)m_chunkBarAppeared) * 100.0f;
    }

    now = GetClockTime();
    delta = now - m_timeSinceLastScreen;

    if (m_numChunksLoaded == NUM_CHUNKS) {
        return DoPCScreenChange(true);
    }

    if (m_currDisplayedSplash && delta < SCREEN_CHANGE_TIME) {
        DisplayPCScreen();
    }
    else {
        DoPCScreenChange(false);
        m_timeSinceLastScreen = now;

        if (m_chunkBarAppeared == -1) {
            m_chunkBarAppeared = m_numChunksLoaded;
        }
    }
}
#endif
