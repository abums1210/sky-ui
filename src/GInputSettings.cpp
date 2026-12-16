#include "GInputSettings.h"
#include "ConfigHelper.h"
#include <algorithm>
#include <cstring>

static std::string NarrowPath(const std::wstring& w) {
    int len = 0;
    std::string out;
    if (w.empty()) return out;
    len = WideCharToMultiByte(CP_ACP, 0, w.c_str(), static_cast<int>(w.size()), nullptr, 0, nullptr, nullptr);
    if (len <= 0) return out;
    out.resize(len);
    WideCharToMultiByte(CP_ACP, 0, w.c_str(), static_cast<int>(w.size()), &out[0], len, nullptr, nullptr);
    return out;
}

GInputSettings::GInputSettings() {
    options = {
#ifdef GTASA
        {"Pad1", "ControlsSet", "Control layout", 1, 1, 2, 1},
#else
        {"Pad1", "ControlsSet", "Control layout", 1, 1, 5, 1},
#endif
        {"GInput", "Vibration", "Vibration", 1, 0, 1, 1},
#ifdef GTASA
        {"SkyUI", "Pad", "Edit player controller", 1, 1, 2, 1},
#endif
        {"Pad1", "InvertLook", "Invert look", 0, 0, 1, 1},
        {"Pad1", "LeftStickSensitivity", "Left stick sensitivity", 100, 0, 200, 5},
        {"Pad1", "RightStickSensitivity", "Right stick sensitivity", 100, 0, 200, 5},
        {"Pad1", "LeftStickDeadzone", "Left stick deadzone", 24, 0, 95, 1},
        {"Pad1", "RightStickDeadzone", "Right stick deadzone", 27, 0, 95, 1},
        {"Pad1", "InvertLeftXAxis", "Invert left X axis", 0, 0, 1, 1},
        {"Pad1", "InvertLeftYAxis", "Invert left Y axis", 0, 0, 1, 1},
        {"Pad1", "InvertRightXAxis", "Invert right X axis", 0, 0, 1, 1},
        {"Pad1", "InvertRightYAxis", "Invert right Y axis", 0, 0, 1, 1},
        {"Pad1", "SwapLeftAxes", "Swap left axes", 0, 0, 1, 1},
        {"Pad1", "SwapRightAxes", "Swap right axes", 0, 0, 1, 1},
        {"Pad1", "Southpaw", "Southpaw", 0, 0, 1, 1},
        {"Pad1", "SwapSticksDuringAiming", "Swap sticks when aiming", 0, 0, 1, 1},
        {"GInput", "PlayStationButtons", "PlayStation button prompts", 0, 0, 1, 1},
#ifdef GTASA
        {"GInput", "FreeAim", "Free aim", 0, 0, 1, 1},
        {"GInput", "MapPadOneToPadTwo", "First controller to player 2", 0, 0, 1, 1},
#else
        {"Pad1", "SAStyleSniperZoom", "SA-style sniper zoom", 1, 0, 1, 1},
        {"Pad1", "DrivebyWithAnalog", "Drive-by with analog stick", 0, 0, 1, 1},
        {"Pad1", "HotkeyToDriveby", "Drive-by hotkey", 0, 0, 1, 1},
#endif
        {"GInput", "DisableOnFocusLost", "Disable pad when unfocused", 1, 0, 1, 1},
        {"GInput", "CheatsFromPad", "Controller cheats", 1, 0, 1, 1},
        {"GInput", "GuideLaunchesOverlay", "Guide opens Steam overlay", 1, 0, 1, 1},
        {"GInput", "ApplyMissionSpecificFixes", "Mission control fixes", 1, 0, 1, 1},
        {"GInput", "ApplyGXTFixes", "GInput help text fixes", 1, 0, 1, 1},
        {"Pad1", "FaceButtonsSensitivity", "Pressure buttons (SCP)", 50, 1, 100, 5},
        {"Pad1", "SixaxisSensitivity", "Sixaxis sensitivity (SCP)", 150, 1, 300, 5},
        {"Pad1", "SixaxisCarSteering", "Sixaxis car steering", 0, 0, 1, 1},
#ifndef GTA3
        {"Pad1", "SixaxisBikeSteering", "Sixaxis bike steering", 0, 0, 1, 1},
#endif
        {"Pad1", "SixaxisBoatSteering", "Sixaxis boat steering", 0, 0, 1, 1},
        {"Pad1", "SixaxisHeliSteering", "Sixaxis helicopter steering", 0, 0, 1, 1},
        {"Pad1", "SixaxisPlaneSteering", "Sixaxis plane steering", 0, 0, 1, 1},
#ifdef GTASA
        {"Pad1", "SixaxisReloading", "Sixaxis reloading", 1, 0, 1, 1},
        {"Pad1", "SixaxisHydraulics", "Sixaxis hydraulics", 0, 0, 1, 1},
#endif
    };
}

std::wstring GInputSettings::Wide(const char* s) {
    return std::wstring(s, s + strlen(s));
}

void GInputSettings::MoveSelection(int direction, bool page) {
    int count = 0, pages = 0, next = 0;
    if (!direction) return;
    count = static_cast<int>(options.size());
    if (!count) { selection = 0; return; }
    selection = std::clamp(selection, 0, count - 1);
    if (page) {
        pages = (count + 6) / 7;
        next = (selection / 7 + (direction < 0 ? pages - 1 : 1)) % pages;
        selection = (std::min)(next * 7 + selection % 7, count - 1);
    } else {
        selection = (selection + (direction < 0 ? count - 1 : 1)) % count;
    }
}

bool GInputSettings::Init(HMODULE module) {
    wchar_t buffer[32768] = {};
    DWORD n = 0, attributes = 0;
    size_t dot = 0, slash = 0;

    active = false;
    selection = 0;
    selectedPad = 1;
    path.clear();
    status.clear();
    n = module ? GetModuleFileNameW(module, buffer, 32768) : 0;
    if (!n || n >= 32768) return false;
    path.assign(buffer, n);
    dot = path.find_last_of(L'.');
    slash = path.find_last_of(L"\\/");
    if (dot == std::wstring::npos || (slash != std::wstring::npos && dot < slash)) { path.clear(); return false; }
    path.replace(dot, std::wstring::npos, L".ini");
    attributes = GetFileAttributesW(path.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_DIRECTORY)) {
        path.clear();
        status = "GInput INI missing beside its ASI";
        return false;
    }
    return true;
}

const char* GInputSettings::Section(const Option& o, int padOverride) const {
    return !strcmp(o.section, "Pad1") && (padOverride ? padOverride : selectedPad) == 2 ? "Pad2" : o.section;
}

int GInputSettings::Read(size_t i, int padOverride) const {
    if (i >= options.size()) return 0;
    const Option& o = options[i];
    if (!strcmp(o.section, "SkyUI")) return selectedPad;
    if (path.empty()) return o.fallback;
    ConfigHelper cfg(NarrowPath(path));
    return cfg.ReadClampedInt(Section(o, padOverride), o.key, o.fallback, o.min, o.max);
}

std::string GInputSettings::GetFormattedValue(size_t i) const {
    int value = 0;
    if (i >= options.size()) return {};
    const Option& o = options.at(i);
    value = Read(i);
    if (!strcmp(o.key, "ControlsSet")) {
        if (value == o.max) return "GTA IV";
#ifdef GTASA
        return "Classic";
#else
        return "Classic " + std::to_string(value);
#endif
    }
    if (o.min == 0 && o.max == 1) return value ? "On" : "Off";
    return std::to_string(value);
}

bool GInputSettings::Write(size_t i, int value, int padOverride) {
    std::wstring backup;
    if (i >= options.size()) { status = "Invalid setting"; return false; }
    if (path.empty()) { status = "GInput settings unavailable"; return false; }
    const Option& o = options.at(i);
    value = std::clamp(value, o.min, o.max);
    if (!strcmp(o.section, "SkyUI")) { selectedPad = value; status.clear(); return true; }
    backup = path + L".skyui.bak";
    if (!CopyFileW(path.c_str(), backup.c_str(), TRUE) && GetLastError() != ERROR_FILE_EXISTS) {
        status = "Could not back up GInput INI";
        return false;
    }
    ConfigHelper cfg(NarrowPath(path));
    if (!cfg.WriteRaw(Section(o, padOverride), o.key, std::to_string(value).c_str())) {
        status = "Could not save GInput INI";
        return false;
    }
    status = "Saved";
    return true;
}

bool GInputSettings::CanHoldToRepeat(size_t i) const {
    if (i >= options.size()) return false;
    const Option& o = options[i];
    return !(o.min == 0 && o.max == 1) && strcmp(o.key, "ControlsSet") &&
           strcmp(o.section, "SkyUI") && strcmp(o.key, "iPromptMode") && strcmp(o.key, "fMenuAspectRatio");
}

bool GInputSettings::StepSelectedOption(int direction) {
    int value = 0;
    if (!direction || selection < 0 || static_cast<size_t>(selection) >= options.size()) return false;
    direction = direction < 0 ? -1 : 1;
    const Option& o = options.at(selection);
    value = Read(selection);
    if (o.min == 0 && o.max == 1) value ^= 1;
    else if (selection == 0 || !strcmp(o.section, "SkyUI")) value = value + direction < o.min ? o.max : value + direction > o.max ? o.min : value + direction;
    else value += direction * o.step;
    value = std::clamp(value, o.min, o.max);
    if (value == Read(selection)) return false;
    return Write(selection, value);
}
