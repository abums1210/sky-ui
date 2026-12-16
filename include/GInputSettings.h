#pragma once
#include "SettingsPanel.h"
#include <windows.h>
#include <string>
#include <vector>

class GInputSettings : public SettingsPanel {
public:
    virtual ~GInputSettings() = default;

    int selectedPad = 1;
    std::vector<Option> options;

    GInputSettings();

    static std::wstring Wide(const char* s);
    void MoveSelection(int direction, bool page = false) override;
    bool Init(HMODULE module);
    const char* Section(const Option& o, int padOverride = 0) const;
    int Read(size_t i, int padOverride = 0) const override;
    std::string GetFormattedValue(size_t i) const override;
    bool Write(size_t i, int value, int padOverride = 0) override;
    bool CanHoldToRepeat(size_t i) const override;
    bool StepSelectedOption(int direction) override;
};
