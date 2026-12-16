#include "Map.h"
#include "SkyUI.h"
#include "Settings.h"
#include <cstdarg>

#ifdef GTASA
static const SkyMapPatchSite kWsfMapSites[4] = {
    { 0x575246, 9,  { 0xD9, 0x47, 0x64, 0x8B, 0x2D, 0x48, 0x70, 0xC1, 0x00 } },
    { 0x573D24, 10, { 0xD9, 0x43, 0x64, 0x55, 0xD8, 0x0D, 0xA0, 0xF0, 0x85, 0x00 } },
    { 0x58337B, 6,  { 0xD9, 0x05, 0xB0, 0x67, 0xBA, 0x00 } },
    { 0x5834A1, 6,  { 0xD9, 0x05, 0xAC, 0x67, 0xBA, 0x00 } },
};

static void KeepDirection(float& step, int& sign) {
    int s = 0;

    if (step == 0.0f) return;
    s = step > 0.0f ? 1 : -1;
    if (sign == 0) sign = s;
    else if (s != sign) step = 0.0f;
}

static float LimitAxis(float cur, float move, float lo, float hi) {
    float next = 0.0f;

    next = cur + move;
    if (next > hi) return cur > hi ? (std::min)(move, 0.0f) : hi - cur;
    if (next < lo) return cur < lo ? (std::max)(move, 0.0f) : lo - cur;
    return move;
}

static float MapVirtualScale() {
    return SCREEN_HEIGHT > 0.0f ? (448.0f / SCREEN_HEIGHT) : 1.0f;
}

static void ClampMapBase(CMenuManager* menu) {
    float virtScale = 0.0f, virtW = 0.0f, virtH = 448.0f;
    float hx = 0.0f, hy = 0.0f, em = 0.0f;
    float loX = 0.0f, hiX = 0.0f, loY = 0.0f, hiY = 0.0f;

    if (!menu || !Map::skyMapEdgeStop) return;
    virtScale = MapVirtualScale();
    virtW = SCREEN_WIDTH * virtScale;
    hx = 0.9329f * menu->m_fMapZoom;
    hy = 0.9700f * menu->m_fMapZoom;
    em = Map::skyMapEdgeMargin;

    if (2.0f * hx <= virtW) {
        loX = hiX = virtW * 0.5f;
    } else {
        loX = virtW - hx - em;
        hiX = hx + em;
    }

    if (2.0f * hy <= virtH) {
        loY = hiY = virtH * 0.5f;
    } else {
        loY = virtH - hy - em;
        hiY = hy + em;
    }

    menu->m_fMapBaseX = (std::min)(hiX, (std::max)(loX, menu->m_fMapBaseX));
    menu->m_fMapBaseY = (std::min)(hiY, (std::max)(loY, menu->m_fMapBaseY));
}

SkyMapDragInputMask::SkyMapDragInputMask(CMenuManager* menu) {
    bool down = false, released = false;

    pad = CPad::GetPad(0);
    if (!pad || !Map::skyMapDragMoved || !Map::DragActive(menu)) return;
    down = pad->NewMouseControllerState.lmb != 0;
    released = !down && pad->OldMouseControllerState.lmb != 0;
    if (!down && !released) return;
    active = true;
    savedNew = down;
    savedOld = pad->OldMouseControllerState.lmb != 0;
    pad->NewMouseControllerState.lmb = 0;
    pad->OldMouseControllerState.lmb = 0;
}

SkyMapDragInputMask::~SkyMapDragInputMask() {
    if (!active) return;
    pad->NewMouseControllerState.lmb = savedNew ? 1 : 0;
    pad->OldMouseControllerState.lmb = savedOld ? 1 : 0;
}

SkyNativeWheelMask::SkyNativeWheelMask(CMenuManager* menu) {
    pad = CPad::GetPad(0);
    if (!pad || !menu || !Map::skyMapZoomEnabled || !Map::skyMapZoomOwnInput ||
        menu->m_nCurrentMenuPage != MENUPAGE_MAP ||
        SkyUI::currentInput != SkyUI::INPUT_STANDARD || SkyUI::menuState != SkyUI::STATE_IDLE ||
        menu->n_nMenuSystemPanelId != -99) return;
    active = true;
    nu = pad->NewMouseControllerState.wheelUp != 0;
    nd = pad->NewMouseControllerState.wheelDown != 0;
    ou = pad->OldMouseControllerState.wheelUp != 0;
    od = pad->OldMouseControllerState.wheelDown != 0;
    pad->NewMouseControllerState.wheelUp = 0;
    pad->NewMouseControllerState.wheelDown = 0;
    pad->OldMouseControllerState.wheelUp = 0;
    pad->OldMouseControllerState.wheelDown = 0;
}

SkyNativeWheelMask::~SkyNativeWheelMask() {
    if (!active) return;
    pad->NewMouseControllerState.wheelUp = nu ? 1 : 0;
    pad->NewMouseControllerState.wheelDown = nd ? 1 : 0;
    pad->OldMouseControllerState.wheelUp = ou ? 1 : 0;
    pad->OldMouseControllerState.wheelDown = od ? 1 : 0;
}

void Map::SyncFromSettings() {
    skyMapDragEnabled = Settings::map.dragEnabled;
    skyMapDragScale = Settings::map.dragScale;
    skyMapZoomEnabled = Settings::map.zoomEnabled;
    skyMapZoomMax = Settings::map.zoomMax;
    skyMapZoomMin = Settings::map.zoomMin;
    skyMapZoomOwnInput = Settings::map.zoomOwnInput;
    skyMapZoomStep = Settings::map.zoomStep;
    skyMapZoomToCursor = Settings::map.zoomToCursor;
#ifdef _DEBUG
    skyMapZoomDebug = Settings::map.zoomDebug;
    skyMapZoomWatch = Settings::map.zoomWatch;
    skyMapZoomWatchReads = Settings::map.zoomWatchReads;
    skyMapZoomDumpCode = Settings::map.zoomDumpCode;
#endif
    skyMapZoomUnhookWsf = Settings::map.zoomUnhookWsf;
    skyMapLockPosition = Settings::map.lockPosition;
    skyMapZoomSmooth = Settings::map.zoomSmooth;
    skyMapZoomSmoothSpeed = Settings::map.zoomSmoothSpeed;
    skyMapZoomPadSpeed = Settings::map.zoomPadSpeed;
    skyMapPadScrollSpeed = Settings::map.padScrollSpeed;
    skyMapPadScrollRefZoom = Settings::map.padScrollRefZoom;
    skyMapPadScrollGlide = Settings::map.padScrollGlide;
    skyMapEdgeStop = Settings::map.edgeStop;
    skyMapEdgeMargin = Settings::map.edgeMargin;
    skyMapGridSnap = Settings::map.gridSnap;
    skyMapGridThickness = Settings::map.gridThickness;
    skyMapGridFollowCursor = Settings::map.gridFollowCursor;
}

#ifdef _DEBUG
void Map::ZoomLog(const char* fmt, ...) {
    char buf[512] = {};
    std::string logPath;
    FILE* f = nullptr;
    va_list args;
    if (!skyMapZoomDebug || skyZoomDbgLines >= 400) return;
    va_start(args, fmt);
    std::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    logPath = skyMenuOptions.path + ".mapzoom.log";
    if (fopen_s(&f, logPath.c_str(), "a") != 0 || !f) return;
    std::fputs(buf, f);
    std::fclose(f);
    ++skyZoomDbgLines;
}
#endif

bool Map::NavInputActive() {
    CPad* pad = nullptr;

    pad = CPad::GetPad(0);
    if (!pad) return false;
    const auto& k = pad->NewKeyState;
    const auto& st = pad->NewState;
    return k.left || k.right || k.up || k.down ||
        st.DPadLeft || st.DPadRight || st.DPadUp || st.DPadDown ||
        std::abs(static_cast<int>(st.LeftStickX)) > 20 ||
        std::abs(static_cast<int>(st.LeftStickY)) > 20 ||
        pad->NewMouseControllerState.lmb;
}

bool Map::PadInUse() {
    return skyMapLastDevice == 1 || (skyMapLastDevice == 0 && Input::HasPadInHands());
}

void Map::RecordBase(CMenuManager* menu) {
    if (!skyZoomOwned || !menu) return;
#ifdef _DEBUG
    DumpCode();
    if (skyZoomDbgTail > 0)
        ZoomLog("F%d post-draw: zoom=%.3f base=%.2f,%.2f | radar scale=%.3f origin=%.2f,%.2f\n", skyZoomDbgFrame,
            menu->m_fMapZoom, menu->m_fMapBaseX, menu->m_fMapBaseY,
            *reinterpret_cast<const float*>(0xBA67AC), *reinterpret_cast<const float*>(0xBA67B0),
            *reinterpret_cast<const float*>(0xBA67B4));
#endif
    skyZoomPrevBase.x = menu->m_fMapBaseX;
    skyZoomPrevBase.y = menu->m_fMapBaseY;
    skyZoomPrevValid = true;
}

bool Map::DragActive(CMenuManager* menu) {
        return skyMapDragEnabled && menu &&
            menu->m_nCurrentMenuPage == MENUPAGE_MAP &&
            menu->n_nMenuSystemPanelId == -99 &&
            SkyUI::currentInput == SkyUI::INPUT_STANDARD &&
            SkyUI::menuState == SkyUI::STATE_IDLE;
    }

void Map::UpdateDrag(CMenuManager* menu) {
        static bool dragging = false;
        static int lastX = 0, lastY = 0;
        static float travel = 0.0f;
        static CVector2D vel = { 0.0f, 0.0f };
        static LARGE_INTEGER freq = {}, lastTime = {};
        LARGE_INTEGER now = {};
        float dt = 0.016f, virtScale = 1.0f, dx = 0.0f, dy = 0.0f, damp = 0.0f;
        int mx = 0, my = 0, ddx = 0, ddy = 0;
        CPad* pad = nullptr;

        if (!freq.QuadPart) QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&now);
        dt = lastTime.QuadPart ? static_cast<float>(now.QuadPart - lastTime.QuadPart) / static_cast<float>(freq.QuadPart) : 0.016f;
        lastTime = now;
        dt = (std::min)(0.1f, (std::max)(0.0005f, dt));

        pad = CPad::GetPad(0);
        if (!pad || !DragActive(menu) || !menu->m_bShowMouse) {
            dragging = false;
            travel = 0.0f;
            vel = { 0.0f, 0.0f };
            skyMapDragMoved = false;
            return;
        }

        MenuNav::UpdateMouse(menu);
        virtScale = MapVirtualScale();

        if (!pad->NewMouseControllerState.lmb) {
            dragging = false;
            travel = 0.0f;
            skyMapDragMoved = false;

            if (std::fabs(vel.x) > 1.0f || std::fabs(vel.y) > 1.0f) {
                damp = std::exp(-12.0f * dt);
                menu->m_fMapBaseX += vel.x * dt;
                menu->m_fMapBaseY += vel.y * dt;
                vel.x *= damp;
                vel.y *= damp;
                ClampMapBase(menu);
            } else {
                vel = { 0.0f, 0.0f };
            }
            return;
        }

        mx = menu->m_nMousePosX;
        my = menu->m_nMousePosY;
        if (!dragging) {
            dragging = true;
            lastX = mx;
            lastY = my;
            travel = 0.0f;
            vel = { 0.0f, 0.0f };
            return;
        }

        ddx = mx - lastX;
        ddy = my - lastY;
        lastX = mx;
        lastY = my;
        if (ddx == 0 && ddy == 0) {
            vel.x *= std::exp(-20.0f * dt);
            vel.y *= std::exp(-20.0f * dt);
            return;
        }

        travel += static_cast<float>((ddx < 0 ? -ddx : ddx) + (ddy < 0 ? -ddy : ddy));
        if (travel < 3.0f) return;

        skyMapDragMoved = true;
        dx = static_cast<float>(ddx) * virtScale * skyMapDragScale;
        dy = static_cast<float>(ddy) * virtScale * skyMapDragScale;
        menu->m_fMapBaseX += dx;
        menu->m_fMapBaseY += dy;
        vel.x = dx / dt;
        vel.y = dy / dt;
        ClampMapBase(menu);
    }

#endif

#ifdef GTASA
#ifdef _DEBUG
LONG CALLBACK Map::ZoomWatchHandler(PEXCEPTION_POINTERS ep) {
        if (!ep || ep->ExceptionRecord->ExceptionCode != EXCEPTION_SINGLE_STEP)
            return EXCEPTION_CONTINUE_SEARCH;
        CONTEXT* c = ep->ContextRecord;
        const DWORD hit = c->Dr6 & 0xFu;
        if (!hit) return EXCEPTION_CONTINUE_SEARCH;
        c->Dr6 = 0;
        if (skyWatchLogFile != INVALID_HANDLE_VALUE &&
            FrontEndMenuManager.m_nCurrentMenuPage == MENUPAGE_MAP) {
            const uintptr_t eip = c->Eip;
            const int which = (hit & 1u) ? 0 : ((hit & 2u) ? 1 : 2);
            const char* what = which == 0 ? "zoom" : (which == 1 ? "baseX" : "baseY");
            // SKYUI_MAP_ZOOM_WATCH_READS: with watch_reads = 1 the watch also fires on READS.
            // Every distinct accessing instruction is logged once (not every hit), with 32 bytes
            // of code before it and 16 after, so the surrounding instructions can be decoded.
            bool log = false;
            if (skyMapZoomWatchReads) {
                static uintptr_t seenEip[256] = {};
                static uint8_t seenWhich[256] = {};
                static int seenCount = 0;
                bool dup = false;
                for (int i = 0; i < seenCount; ++i)
                    if (seenEip[i] == eip && seenWhich[i] == which) { dup = true; break; }
                if (!dup && seenCount < 256) {
                    seenEip[seenCount] = eip;
                    seenWhich[seenCount] = static_cast<uint8_t>(which);
                    ++seenCount;
                    log = true;
                }
            } else if (skyWatchLines < 800) {
                InterlockedIncrement(&skyWatchLines);
                log = true;
            }
            if (log) {
                static const char digits[] = "0123456789ABCDEF";
                char hex[160] = {};
                const uint8_t* b = reinterpret_cast<const uint8_t*>(eip) - 32;
                for (int i = 0; i < 48; ++i) {
                    hex[i * 3] = digits[b[i] >> 4];
                    hex[i * 3 + 1] = digits[b[i] & 15];
                    hex[i * 3 + 2] = (i == 31) ? '|' : ' ';
                }
                char line[512];
                const int n = std::snprintf(line, sizeof(line),
                    "F%d %s access, next eip=%08X (%s) | zoom=%.3f base=%.2f,%.2f | bytes=%s\r\n",
                    skyZoomDbgFrame, what, static_cast<unsigned>(eip),
                    (eip >= 0x401000 && eip < 0x860000) ? "GAME" : "SkyUI/other",
                    FrontEndMenuManager.m_fMapZoom, FrontEndMenuManager.m_fMapBaseX,
                    FrontEndMenuManager.m_fMapBaseY, hex);
                DWORD written = 0;
                if (n > 0) WriteFile(skyWatchLogFile, line, static_cast<DWORD>(n), &written, nullptr);
            }
        }
        return EXCEPTION_CONTINUE_EXECUTION;
    }

DWORD WINAPI Map::ZoomWatchThread(LPVOID) {
        SuspendThread(skyWatchArgs.thread);
        CONTEXT c = {};
        c.ContextFlags = CONTEXT_DEBUG_REGISTERS;
        if (GetThreadContext(skyWatchArgs.thread, &c)) {
            c.Dr0 = static_cast<DWORD>(skyWatchArgs.a0);
            c.Dr1 = static_cast<DWORD>(skyWatchArgs.a1);
            c.Dr2 = static_cast<DWORD>(skyWatchArgs.a2);
            const DWORD rw = skyMapZoomWatchReads ? 3u : 1u; // 3 = break on read or write
            // Local-enable DR0..DR2, 4 bytes each.
            c.Dr7 = (1u << 0) | (1u << 2) | (1u << 4) |
                    (rw << 16) | (3u << 18) |
                    (rw << 20) | (3u << 22) |
                    (rw << 24) | (3u << 26);
            SetThreadContext(skyWatchArgs.thread, &c);
        }
        ResumeThread(skyWatchArgs.thread);
        CloseHandle(skyWatchArgs.thread);
        return 0;
    }

void Map::InstallZoomWatch() {
        static bool installed = false;
        if (installed || (!skyMapZoomWatch && !skyMapZoomWatchReads)) return;
        installed = true;
        const std::string logPath = skyMenuOptions.path + ".zoomwatch.log";
        skyWatchLogFile = CreateFileA(logPath.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                                      CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (skyWatchLogFile == INVALID_HANDLE_VALUE) return;
        AddVectoredExceptionHandler(1, ZoomWatchHandler);
        HANDLE th = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_SET_CONTEXT,
                               FALSE, GetCurrentThreadId());
        if (!th) return;
        skyWatchArgs = { th,
            reinterpret_cast<uintptr_t>(&FrontEndMenuManager.m_fMapZoom),
            reinterpret_cast<uintptr_t>(&FrontEndMenuManager.m_fMapBaseX),
            reinterpret_cast<uintptr_t>(&FrontEndMenuManager.m_fMapBaseY) };
        HANDLE t = CreateThread(nullptr, 0, ZoomWatchThread, nullptr, 0, nullptr);
        if (t) CloseHandle(t); else CloseHandle(th);
    }
#endif

void Map::InstallZoomRange() {
        if (!skyMapZoomEnabled) return;
        // Each of these four instructions must still carry an absolute pointer into the
        // exe's own data. Anything else means another mod already owns the site (for
        // example MapFix.asi), so leave the whole range alone.
        static const uintptr_t sites[] = { 0x57831C, 0x577E6C, 0x57864C, 0x5784B1 };
        for (uintptr_t site : sites) {
            const uint32_t operand = *reinterpret_cast<const uint32_t*>(site);
            if (operand < 0x00400000u || operand > 0x00E00000u) return;
        }
        plugin::patch::SetFloat(0x57453D, skyMapZoomMax);
        plugin::patch::SetFloat(0x858F48, skyMapZoomMin);
        for (uintptr_t site : sites)
            plugin::patch::SetPointer(site, &skyMapZoomScale);
    }

void Map::UpdateZoom(CMenuManager* menu) {
        static LARGE_INTEGER freq = {}, last = {};
        static int lastDirX = 0, lastDirY = 0;
        LARGE_INTEGER now = {};
        float dt = 0.016f, oldZoom = 0.0f, natZoom = 0.0f, natBaseX = 0.0f, natBaseY = 0.0f;
        float mouseX = 0.0f, mouseY = 0.0f, ax = 0.0f, ay = 0.0f, rn = 0.0f, inv = 0.0f;
        float dx = 0.0f, dy = 0.0f, ex = 0.0f, ey = 0.0f, f = 1.0f, dir = 0.0f, rate = 0.0f;
        float refX = 0.0f, refY = 0.0f, ratio = 1.0f, padScroll = 1.0f;
        float stepX = 0.0f, stepY = 0.0f, glideK = 1.0f, gx = 0.0f, gy = 0.0f;
        float hx = 0.0f, hy = 0.0f, em = 0.0f, loX = 0.0f, hiX = 0.0f, loY = 0.0f, hiY = 0.0f;
        float limX = 0.0f, limY = 0.0f;
        bool wheelUp = false, wheelDown = false, wheel = false, nativeMoved = false;
        bool nav = false, animating = false, rejected = false, cutX = false, cutY = false;
        int dirX = 0, dirY = 0;
        const CPad* sp = nullptr;

        if (!skyMapZoomEnabled || !skyMapZoomOwnInput || !menu ||
            menu->m_nCurrentMenuPage != MENUPAGE_MAP ||
            (SkyUI::currentInput != SkyUI::INPUT_STANDARD && SkyUI::currentInput != SkyUI::INPUT_TAB) || SkyUI::menuState != SkyUI::STATE_IDLE) {
            skyZoomOwned = false;
            skyZoomPrevValid = false;
            skyZoomRejectFrames = 0;
            skyZoomAnchorSet = false; skyPadScrollPend = { 0.0f, 0.0f };
            return;
        }

        if (!freq.QuadPart) QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&now);
        dt = last.QuadPart ? static_cast<float>(now.QuadPart - last.QuadPart) / static_cast<float>(freq.QuadPart) : 0.016f;
        last = now;
        dt = (std::min)(0.1f, (std::max)(0.0005f, dt));

        if (!skyZoomOwned) {
            skyZoomValue = skyZoomTarget = menu->m_fMapZoom;
            skyZoomOwned = true;
            skyZoomAnchorSet = false;
        }
        if (skyZoomK.x <= 0.0f && SCREEN_WIDTH > 0.0f && SCREEN_HEIGHT > 0.0f) {
            skyZoomK.x = MapVirtualScale();
            skyZoomK.y = MapVirtualScale();
        }
        oldZoom = skyZoomValue;
        natZoom = menu->m_fMapZoom;
        natBaseX = menu->m_fMapBaseX;
        natBaseY = menu->m_fMapBaseY;
        mouseX = static_cast<float>(menu->m_nMousePosX);
        mouseY = static_cast<float>(menu->m_nMousePosY);
#ifdef _DEBUG
        ++skyZoomDbgFrame;
#endif

        wheelUp = Input::GetWheelUp();
        wheelDown = Input::GetWheelDown();
        wheel = wheelUp || wheelDown;
        nativeMoved = skyZoomPrevValid && oldZoom > 0.0f && std::fabs(natZoom - oldZoom) > 1e-3f;
        nav = NavInputActive();

        if (wheel) {
            ax = (skyMapZoomToCursor ? mouseX : SCREEN_WIDTH * 0.5f) * skyZoomK.x;
            ay = (skyMapZoomToCursor ? mouseY : SCREEN_HEIGHT * 0.5f) * skyZoomK.y;
            if (skyMapZoomToCursor && nativeMoved) {
                rn = natZoom / oldZoom;
                if (std::fabs(rn - 1.0f) > 1e-4f) {
                    inv = 1.0f / (1.0f - rn);
                    dx = (natBaseX - rn * skyZoomPrevBase.x) * inv;
                    dy = (natBaseY - rn * skyZoomPrevBase.y) * inv;
                    ex = std::fabs(dx - ax);
                    ey = std::fabs(dy - ay);
                    if (ex < 0.06f * 853.0f) { if (ex < 0.03f * 853.0f && mouseX > 50.0f) skyZoomK.x += 0.5f * (dx / mouseX - skyZoomK.x); ax = dx; }
                    if (ey < 0.06f * 448.0f) { if (ey < 0.03f * 448.0f && mouseY > 50.0f) skyZoomK.y += 0.5f * (dy / mouseY - skyZoomK.y); ay = dy; }
                }
            }
            if (skyMapZoomToCursor && skyProbeResultValid) {
                ax = skyProbeAnchor.x;
                ay = skyProbeAnchor.y;
                if (mouseX > 50.0f) skyZoomK.x += 0.5f * (ax / mouseX - skyZoomK.x);
                if (mouseY > 50.0f) skyZoomK.y += 0.5f * (ay / mouseY - skyZoomK.y);
            }
            skyZoomAnchor.x = ax;
            skyZoomAnchor.y = ay;
            skyZoomAnchorSet = true;
            skyZoomPadAnchor = false;
            f = 1.0f + skyMapZoomStep * 0.01f;
            skyZoomTarget = wheelUp ? skyZoomTarget * f : skyZoomTarget / f;
            if (!(skyZoomTarget == skyZoomTarget)) skyZoomTarget = skyMapZoomMax;
            skyZoomTarget = (std::min)(skyMapZoomMax, (std::max)(skyMapZoomMin, skyZoomTarget));
        }

        if (skyPadZoomIn > 0.0f || skyPadZoomOut > 0.0f) {
            dir = skyPadZoomIn > 0.0f ? skyPadZoomIn : -skyPadZoomOut;
            if (!wheel) {
                skyZoomAnchor.x = SCREEN_WIDTH * 0.5f * skyZoomK.x;
                skyZoomAnchor.y = SCREEN_HEIGHT * 0.5f * skyZoomK.y;
                skyZoomAnchorSet = true;
                skyZoomPadAnchor = true;
            }
            rate = std::log(1.0f + skyMapZoomStep * 0.01f) * skyMapZoomPadSpeed;
            skyZoomTarget *= std::exp(dir * rate * dt);
            if (!(skyZoomTarget == skyZoomTarget)) skyZoomTarget = skyMapZoomMax;
            skyZoomTarget = (std::min)(skyMapZoomMax, (std::max)(skyMapZoomMin, skyZoomTarget));
        }

        if (skyZoomValue != skyZoomTarget) {
            if (skyMapZoomSmooth) {
                skyZoomValue += (skyZoomTarget - skyZoomValue) * (1.0f - std::exp(-skyMapZoomSmoothSpeed * dt));
                if (std::fabs(skyZoomTarget - skyZoomValue) < skyZoomTarget * 5e-4f) skyZoomValue = skyZoomTarget;
            } else {
                skyZoomValue = skyZoomTarget;
            }
        }
        menu->m_fMapZoom = skyZoomValue;

        animating = skyZoomValue != oldZoom;
        refX = nav ? natBaseX : skyZoomPrevBase.x;
        refY = nav ? natBaseY : skyZoomPrevBase.y;

        if (skyZoomPrevValid) {
            if (animating && skyZoomAnchorSet && oldZoom > 0.0f) {
                ratio = skyZoomValue / oldZoom;
                menu->m_fMapBaseX = skyZoomAnchor.x - (skyZoomAnchor.x - refX) * ratio;
                menu->m_fMapBaseY = skyZoomAnchor.y - (skyZoomAnchor.y - refY) * ratio;
                ClampMapBase(menu);
            } else if (nativeMoved) {
                menu->m_fMapBaseX = skyZoomPrevBase.x;
                menu->m_fMapBaseY = skyZoomPrevBase.y;
                rejected = true;
            } else if (nav && !CPad::GetPad(0)->NewMouseControllerState.lmb) {
                padScroll = skyMapPadScrollSpeed * (std::max)(1.0f,
                    skyMapPadScrollRefZoom > 0.0f ? skyZoomValue / skyMapPadScrollRefZoom : 1.0f);
                sp = CPad::GetPad(0);
                dirX = (sp->NewState.DPadRight || sp->NewState.LeftStickX > 24) ? 1 : ((sp->NewState.DPadLeft || sp->NewState.LeftStickX < -24) ? -1 : 0);
                dirY = (sp->NewState.DPadDown || sp->NewState.LeftStickY > 24) ? 1 : ((sp->NewState.DPadUp || sp->NewState.LeftStickY < -24) ? -1 : 0);
                if (dirX != lastDirX) { skyScrollSignX = 0; lastDirX = dirX; }
                if (dirY != lastDirY) { skyScrollSignY = 0; lastDirY = dirY; }

                stepX = natBaseX - skyZoomPrevBase.x;
                stepY = natBaseY - skyZoomPrevBase.y;
                KeepDirection(stepX, skyScrollSignX);
                KeepDirection(stepY, skyScrollSignY);
                skyPadScrollPend.x += stepX * padScroll;
                skyPadScrollPend.y += stepY * padScroll;
                menu->m_fMapBaseX = skyZoomPrevBase.x;
                menu->m_fMapBaseY = skyZoomPrevBase.y;
            }

            if (!nav) skyScrollSignX = skyScrollSignY = 0;
            if (std::fabs(skyPadScrollPend.x) > 0.001f || std::fabs(skyPadScrollPend.y) > 0.001f) {
                glideK = skyMapPadScrollGlide > 0.0f ? 1.0f - std::exp(-skyMapPadScrollGlide * dt) : 1.0f;
                gx = skyPadScrollPend.x * glideK;
                gy = skyPadScrollPend.y * glideK;
                if (skyMapEdgeStop) {
                    hx = 0.9329f * skyZoomValue;
                    hy = 0.9700f * skyZoomValue;
                    em = skyMapEdgeMargin;
                    loX = (2.0f * hx <= 853.333f) ? 426.667f : 853.333f - hx - em;
                    hiX = (2.0f * hx <= 853.333f) ? 426.667f : hx + em;
                    loY = (2.0f * hy <= 448.0f) ? 224.0f : 448.0f - hy - em;
                    hiY = (2.0f * hy <= 448.0f) ? 224.0f : hy + em;
                    limX = LimitAxis(menu->m_fMapBaseX, gx, loX, hiX);
                    limY = LimitAxis(menu->m_fMapBaseY, gy, loY, hiY);
                    cutX = (limX != gx);
                    cutY = (limY != gy);
                    gx = limX;
                    gy = limY;
                }
                menu->m_fMapBaseX += gx;
                menu->m_fMapBaseY += gy;
                skyPadScrollPend.x = cutX ? 0.0f : skyPadScrollPend.x - gx;
                skyPadScrollPend.y = cutY ? 0.0f : skyPadScrollPend.y - gy;
            }
            if (wheel || nativeMoved || animating) skyZoomRejectFrames = 24;
            else if (nav) skyZoomRejectFrames = 0;
            else if (skyZoomRejectFrames > 0) --skyZoomRejectFrames;
        }
#ifdef _DEBUG
        if (wheel || nativeMoved || skyZoomDbgTail > 0) {
            ZoomLog("F%d %s mouse=%d,%d | game: zoom=%.3f base=%.2f,%.2f | prevBase=%.2f,%.2f oldZoom=%.3f | anchor=%.2f,%.2f k=%.4f,%.4f | ours: zoom=%.3f target=%.3f base=%.2f,%.2f rej=%d nav=%d\n",
                skyZoomDbgFrame, wheelUp ? "WHEEL_UP" : (wheelDown ? "WHEEL_DOWN" : (nativeMoved ? "(game-moved)" : "(after)")),
                menu->m_nMousePosX, menu->m_nMousePosY,
                natZoom, natBaseX, natBaseY, skyZoomPrevBase.x, skyZoomPrevBase.y, oldZoom,
                skyZoomAnchor.x, skyZoomAnchor.y, skyZoomK.x, skyZoomK.y,
                skyZoomValue, skyZoomTarget, menu->m_fMapBaseX, menu->m_fMapBaseY, rejected ? 1 : 0, nav ? 1 : 0);
            skyZoomDbgTail = (wheel || nativeMoved) ? 3 : skyZoomDbgTail - 1;
        }
#endif
    }

void Map::PadZoomBeforeProcess(CMenuManager* menu) {
        static POINT lastCursor = {};
        static bool haveCursor = false;
        CPad* pad = nullptr;
        POINT cp = {};
        bool mouseAct = false, padAct = false;
        int l2 = 0, r2 = 0;
        constexpr int kThreshold = 24;

        skyPadZoomIn = skyPadZoomOut = 0.0f;
        if (!menu || !menu->m_bMenuActive) return;
        pad = CPad::GetPad(0);
        if (!pad) return;
        {
            const auto& ps = pad->NewState;
            const auto& ms = pad->NewMouseControllerState;
            mouseAct = ms.lmb || ms.wheelUp || ms.wheelDown;
            if (GetCursorPos(&cp)) {
                if (haveCursor && (std::abs(cp.x - lastCursor.x) > 1 || std::abs(cp.y - lastCursor.y) > 1)) mouseAct = true;
                lastCursor = cp;
                haveCursor = true;
            }
            padAct = ps.DPadUp || ps.DPadDown || ps.DPadLeft || ps.DPadRight ||
                ps.LeftShoulder1 || ps.LeftShoulder2 || ps.RightShoulder1 || ps.RightShoulder2 ||
                ps.ButtonCross || ps.ButtonCircle || ps.ButtonSquare || ps.ButtonTriangle ||
                ps.Start || ps.Select ||
                std::abs(static_cast<int>(ps.LeftStickX)) > 24 || std::abs(static_cast<int>(ps.LeftStickY)) > 24;
            if (mouseAct) skyMapLastDevice = 2;
            else if (padAct) skyMapLastDevice = 1;
        }
        if (menu->m_nCurrentMenuPage != MENUPAGE_MAP) return;
        if (skyMapZoomPadSpeed <= 0.0f || !skyMapZoomEnabled || !skyMapZoomOwnInput) return;
        if ((SkyUI::currentInput == SkyUI::INPUT_STANDARD || SkyUI::currentInput == SkyUI::INPUT_TAB) && SkyUI::menuState == SkyUI::STATE_IDLE) {
            l2 = pad->NewState.LeftShoulder2;
            r2 = pad->NewState.RightShoulder2;
            if (l2 >= kThreshold && r2 < kThreshold) skyPadZoomIn = l2 / 255.0f;
            else if (r2 >= kThreshold && l2 < kThreshold) skyPadZoomOut = r2 / 255.0f;
        }
        pad->NewState.LeftShoulder2 = 0;
        pad->NewState.RightShoulder2 = 0;
    }

void Map::ApplyWsfHooks(bool wantUnhook) {
        static uint8_t saved[4][10] = {};
        static bool haveSaved[4] = {};
        static int state = -1;
        int want = 0, i = 0;
        uint8_t* p = nullptr;
        const uint8_t* src = nullptr;
        const char* what = nullptr;
        DWORD old = 0;

        want = wantUnhook ? 1 : 0;
        if (state == want) return;
        state = want;
        for (i = 0; i < 4; ++i) {
            const SkyMapPatchSite& s = kWsfMapSites[i];
            p = reinterpret_cast<uint8_t*>(s.addr);
            src = nullptr;
            what = nullptr;
            if (want == 1) {
                if (std::memcmp(p, s.stock, s.len) == 0) what = "already stock";
                else if (p[0] == 0xE9) {
                    std::memcpy(saved[i], p, s.len);
                    haveSaved[i] = true;
                    src = s.stock;
                    what = "stock bytes written";
                } else what = "left alone (not a jump)";
            } else if (haveSaved[i]) {
                src = saved[i];
                what = "widescreen-fix bytes restored";
            } else {
                continue;
            }
            if (src) {
                if (VirtualProtect(p, s.len, PAGE_EXECUTE_READWRITE, &old)) {
                    std::memcpy(p, src, s.len);
                    VirtualProtect(p, s.len, old, &old);
                    FlushInstructionCache(GetCurrentProcess(), p, s.len);
                } else {
                    what = "VirtualProtect failed";
                }
            }
#ifdef _DEBUG
            ZoomLog("wsf-hook %08X: %s\n", static_cast<unsigned>(s.addr), what);
#else
            (void)what;
#endif
        }
    }

void Map::ProbeBeforeProcess(CMenuManager* menu) {
        CPad* pad = nullptr;
        bool up = false, down = false;

        skyProbeActive = false;
        skyProbeResultValid = false;
        if (!skyMapZoomEnabled || !skyMapZoomOwnInput || !menu || !skyZoomOwned || !skyZoomPrevValid ||
            menu->m_nCurrentMenuPage != MENUPAGE_MAP ||
            SkyUI::currentInput != SkyUI::INPUT_STANDARD || SkyUI::menuState != SkyUI::STATE_IDLE)
            return;
        pad = CPad::GetPad(0);
        if (!pad) return;
        up = pad->NewMouseControllerState.wheelUp != 0;
        down = pad->NewMouseControllerState.wheelDown != 0;
        if (!up && !down) return;

        skyProbeSavedZoom = menu->m_fMapZoom;
        skyProbeSavedBase.x = menu->m_fMapBaseX;
        skyProbeSavedBase.y = menu->m_fMapBaseY;
        skyProbeZoomUsed = (std::min)(skyMapZoomMax, (std::max)(skyMapZoomMin, 600.0f));
        skyProbeDir = up ? 1 : -1;
        menu->m_fMapZoom = skyProbeZoomUsed;
        menu->m_fMapBaseX = SKY_PROBE_CX;
        menu->m_fMapBaseY = SKY_PROBE_CY;
        skyProbeActive = true;
    }

void Map::ProbeAfterProcess(CMenuManager* menu) {
        float zg = 0.0f, bx = 0.0f, by = 0.0f, zp = 0.0f;
        float rn = 0.0f, inv = 0.0f, ax = 0.0f, ay = 0.0f;
        bool signOk = false;

        if (!skyProbeActive || !menu) return;
        skyProbeActive = false;
        zg = menu->m_fMapZoom;
        bx = menu->m_fMapBaseX;
        by = menu->m_fMapBaseY;
        zp = skyProbeZoomUsed;
        menu->m_fMapZoom = skyProbeSavedZoom;
        menu->m_fMapBaseX = skyProbeSavedBase.x;
        menu->m_fMapBaseY = skyProbeSavedBase.y;

        if (menu->m_nCurrentMenuPage != MENUPAGE_MAP || !(zg == zg) || zp <= 0.0f) return;
        rn = zg / zp;
        signOk = skyProbeDir > 0 ? rn > 1.0f : rn < 1.0f;
        if (!signOk || std::fabs(rn - 1.0f) > 0.3f || std::fabs(rn - 1.0f) < 1e-4f) return;
        inv = 1.0f / (1.0f - rn);
        ax = (bx - rn * SKY_PROBE_CX) * inv;
        ay = (by - rn * SKY_PROBE_CY) * inv;
        if (!(ax == ax) || !(ay == ay) || ax < -50.0f || ax > 903.0f || ay < -50.0f || ay > 498.0f) return;
        skyProbeAnchor.x = ax;
        skyProbeAnchor.y = ay;
        skyProbeResultValid = true;
    }

void Map::ClampNativeZoom(CMenuManager* menu) {
        float z = 0.0f, zc = 0.0f, rn = 0.0f, ratio = 0.0f, inv = 0.0f, ax = 0.0f, ay = 0.0f;

        if (!skyMapZoomEnabled || skyMapZoomOwnInput || !menu ||
            menu->m_nCurrentMenuPage != MENUPAGE_MAP ||
            SkyUI::currentInput != SkyUI::INPUT_STANDARD || SkyUI::menuState != SkyUI::STATE_IDLE) {
            skyClampPrevValid = false;
            return;
        }
        z = menu->m_fMapZoom;
        if (!(z == z) || z <= 0.0f)
            z = skyClampPrevValid ? skyClampPrevZoom : skyMapZoomMax;
        zc = (std::min)(skyMapZoomMax, (std::max)(skyMapZoomMin, z));
        if (zc != menu->m_fMapZoom) {
            if (skyClampPrevValid && skyClampPrevZoom > 0.0f) {
                rn = z / skyClampPrevZoom;
                ratio = zc / skyClampPrevZoom;
                if (std::fabs(rn - 1.0f) > 1e-4f) {
                    inv = 1.0f / (1.0f - rn);
                    ax = (menu->m_fMapBaseX - rn * skyClampPrevBase.x) * inv;
                    ay = (menu->m_fMapBaseY - rn * skyClampPrevBase.y) * inv;
                    menu->m_fMapBaseX = ax - (ax - skyClampPrevBase.x) * ratio;
                    menu->m_fMapBaseY = ay - (ay - skyClampPrevBase.y) * ratio;
                } else {
                    menu->m_fMapBaseX = skyClampPrevBase.x;
                    menu->m_fMapBaseY = skyClampPrevBase.y;
                }
            }
            menu->m_fMapZoom = zc;
        }
        skyClampPrevZoom = menu->m_fMapZoom;
        skyClampPrevBase.x = menu->m_fMapBaseX;
        skyClampPrevBase.y = menu->m_fMapBaseY;
        skyClampPrevValid = true;
    }

void Map::UnhookWsfClamp() {
        static bool done = false;
        uint8_t* p = nullptr;
        const char* result = nullptr;
        DWORD old = 0;

        if (done || !skyMapZoomUnhookWsf) return;
        done = true;
        for (const SkyMapPatchSite& s : kWsfMapSites) {
            p = reinterpret_cast<uint8_t*>(s.addr);
            result = "left alone (not a jump)";
            if (std::memcmp(p, s.stock, s.len) == 0) {
                result = "already stock";
            } else if (p[0] == 0xE9) {
                if (VirtualProtect(p, s.len, PAGE_EXECUTE_READWRITE, &old)) {
                    std::memcpy(p, s.stock, s.len);
                    VirtualProtect(p, s.len, old, &old);
                    FlushInstructionCache(GetCurrentProcess(), p, s.len);
                    result = "restored to stock";
                } else {
                    result = "VirtualProtect failed";
                }
            }
#ifdef _DEBUG
            ZoomLog("unhook %08X: %s\n", static_cast<unsigned>(s.addr), result);
#else
            (void)result;
#endif
        }
    }

#ifdef _DEBUG
void Map::DumpCode() {
        static bool done = false;
        static const SkyMapDumpRange ranges[] = {
            { 0x575100, 0x1000 },
            { 0x57B750, 0x500 },
            { 0x573D00, 0x300 },
            { 0x5773D0, 0x400 },
            { 0x583300, 0x600 }
        };
        std::string binPath;
        FILE* f = nullptr;

        if (done || !skyMapZoomDumpCode) return;
        done = true;
        binPath = skyMenuOptions.path + ".mapcode.bin";
        if (fopen_s(&f, binPath.c_str(), "wb") != 0 || !f) return;
        for (const SkyMapDumpRange& r : ranges) {
            std::fwrite(&r, sizeof(r), 1, f);
            std::fwrite(reinterpret_cast<const void*>(static_cast<uintptr_t>(r.start)), 1, r.size, f);
        }
        std::fclose(f);
    }
#endif

#endif
