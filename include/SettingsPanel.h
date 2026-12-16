#pragma once

#include <string>
#include <vector>

struct SettingsOption {
    const char* section;
    const char* key;
    const char* label;
    int fallback;
    int min;
    int max;
    int step;
};

class SettingsPanel {
public:
    using Option = SettingsOption;

    virtual ~SettingsPanel() = default;

    std::wstring path;
    std::string status;
    int selection = 0;
    bool active = false;
    std::vector<Option> options;

    virtual void MoveSelection(int direction, bool page = false);
    virtual int Read(size_t i, int padOverride = 0) const = 0;
    virtual std::string GetFormattedValue(size_t i) const;
    virtual bool Write(size_t i, int value, int padOverride = 0) = 0;
    virtual bool CanHoldToRepeat(size_t i) const;
    virtual bool StepSelectedOption(int direction);
};
