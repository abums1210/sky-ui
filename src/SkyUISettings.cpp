#include "SkyUISettings.h"
#include "MenuOptions.h"
#include <algorithm>
#include <cmath>

const float SkyUISettings::aspects[6] = { 0.0f, 4.0f/3.0f, 16.0f/10.0f, 16.0f/9.0f, 21.0f/9.0f, 32.0f/9.0f };

SkyUISettings::SkyUISettings(SkyMenuOptions& optionsConfig) : config(optionsConfig) {
    path = L"SkyUI";
    options = {
        {"UI", "PromptMode", "Button prompts", 0, 0, 2, 1},
        {"UI", "TabTextScale", "Tab text size (%)", 100, 65, 125, 5},
        {"UI", "HelpTextScale", "Help text size (%)", 100, 65, 125, 5},
        {"UI", "ForceFixedAspectRatio", "Use display aspect ratio", 1, 0, 1, 1},
        {"UI", "MenuAspectRatio", "Menu aspect preset", 0, 0, 5, 1},
        {"UI", "ShowGInputHint", "Show GInput settings link", 1, 0, 1, 1},
#ifndef GTASA
        {"UI", "ReduceMotion", "Reduce menu motion", 0, 0, 1, 1},
        {"UI", "AnimationSpeed", "Animation speed (%)", 100, 25, 400, 25},
#endif
    };
}

int SkyUISettings::Read(size_t i, int) const {
    int j = 0;
    const std::string key = options.at(i).key;
    if (key == "PromptMode") return Settings::ui.promptMode;
    if (key == "TabTextScale") return int(std::lround(Settings::ui.tabScale * 100));
    if (key == "HelpTextScale") return int(std::lround(Settings::ui.helpScale * 100));
    if (key == "ForceFixedAspectRatio") return Settings::ui.displayAspect;
    if (key == "ShowGInputHint") return Settings::ui.showGInputHint;
    if (key == "ReduceMotion") return Settings::ui.reduceMotion;
    if (key == "AnimationSpeed") return int(std::lround(Settings::ui.animationSpeed * 100));
    for (j = 0; j < 6; ++j) {
        if (std::abs(Settings::ui.aspectOverride - aspects[j]) < 0.0001f)
            return j;
    }
    return 6;
}

std::string SkyUISettings::GetFormattedValue(size_t i) const {
    static const char* aspectLabels[] = { "Automatic", "4:3", "16:10", "16:9", "21:9", "32:9", "Custom INI" };
    const std::string key = options.at(i).key;
    const int value = Read(i);
    if (key == "PromptMode") return value == 0 ? "Automatic" : value == 1 ? "Keyboard / mouse" : "Controller";
    if (key == "MenuAspectRatio") return aspectLabels[std::clamp(value, 0, 6)];
    if (options[i].max == 1) return value ? "On" : "Off";
    return std::to_string(value) + "%";
}

bool SkyUISettings::Write(size_t i, int value, int) {
    float number = 0.0f;
    int millionths = 0;
    std::string key, text, fraction;
    bool isFloat = false;
    if (i >= options.size() || config.path.empty()) {
        status = "SkyUI INI unavailable";
        return false;
    }
    const Option& option = options[i];
    value = std::clamp(value, option.min, option.max);
    if (Read(i) == value) return false;
    number = float(value);
    key = option.key;
    if (key == "MenuAspectRatio") {
        number = aspects[value];
        isFloat = true;
    } else if (key == "TabTextScale" || key == "HelpTextScale" || key == "AnimationSpeed") {
        number /= 100.0f;
        isFloat = true;
    }

    text = std::to_string(value);
    if (isFloat) {
        millionths = int(std::lround(number * 1000000.0f));
        text = std::to_string(millionths / 1000000) + ".";
        fraction = std::to_string(millionths % 1000000);
        text += std::string(6 - fraction.size(), '0') + fraction;
    }
    if (!Settings::WriteUIOption(option.key, text.c_str())) {
        status = "Could not save SkyUI INI";
        return false;
    }
    if (key == "PromptMode") { Settings::ui.promptMode = value; config.promptMode = value; }
    else if (key == "TabTextScale") { Settings::ui.tabScale = number; config.tabScale = number; }
    else if (key == "HelpTextScale") { Settings::ui.helpScale = number; config.helpScale = number; }
    else if (key == "ForceFixedAspectRatio") { Settings::ui.displayAspect = value != 0; config.displayAspect = value != 0; }
    else if (key == "ShowGInputHint") { Settings::ui.showGInputHint = value != 0; config.showGInputHint = value != 0; }
    else if (key == "ReduceMotion") { Settings::ui.reduceMotion = value != 0; config.reduceMotion = value != 0; }
    else if (key == "AnimationSpeed") { Settings::ui.animationSpeed = number; config.animationSpeed = number; }
    else { Settings::ui.aspectOverride = number; config.aspectOverride = number; }
    status = "Saved - applied";
    return true;
}

bool SkyUISettings::StepSelectedOption(int direction) {
    int current = 0, next = 0;
    if (!direction || selection < 0 || size_t(selection) >= options.size()) return false;
    if (std::string(options[selection].key) == "MenuAspectRatio") {
        current = Read(selection);
        next = direction < 0 ? (current + 5) % 6 : (current + 1) % 6;
        return Write(selection, current == 6 ? (direction < 0 ? 5 : 0) : next);
    }
    return SettingsPanel::StepSelectedOption(direction);
}

bool SkyUISettings::RestoreSelected() {
    return selection >= 0 && size_t(selection) < options.size() && Write(selection, options[selection].fallback);
}
