#pragma once
#include "BuildConfig.h"
#include "plugin.h"
#include "CMenuManager.h"
#include "GInputNative.h"

class Input {
public:
    static inline IGInputPad* gInputPad = nullptr;
    static inline bool gInputChecked = false;

    static bool ShowControllerPrompts();
    static bool ShowControllerNavigationPrompts();
    static bool HasNativePadActivity();
    static bool ControllerSystemAvailable();
    static bool CameraHeld();
    static bool HasPadInHands();

    static bool GetWheelUp();
    static bool GetWheelDown();
    static bool GetLeft();
    static bool GetRight();
    static bool GetUp();
    static bool GetUpPressed();
    static bool GetDown();
    static bool GetDownPressed();
    static bool GetEnter();
    static bool GetEscGamePadOnly();
    static bool GetLMBPressed();
    static bool GetLMB();
    static bool GetEsc();

    static bool ProcessControllerSettings(CMenuManager* menu);
    static void DrawControllerSettings(CMenuManager* menu);
};
