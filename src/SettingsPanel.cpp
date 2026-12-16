#include "SettingsPanel.h"
#include <algorithm>
#include <cstring>

void SettingsPanel::MoveSelection(int direction, bool page) {
    int count = 0, pages = 0, next = 0;
    if (!direction)
        return;

    count = static_cast<int>(options.size());
    if (!count) {
        selection = 0;
        return;
    }

    selection = std::clamp(selection, 0, count - 1);
    if (page) {
        pages = (count + 6) / 7;
        next = (selection / 7 + (direction < 0 ? pages - 1 : 1)) % pages;
        selection = std::min(next * 7 + selection % 7, count - 1);
    } else {
        selection = (selection + (direction < 0 ? count - 1 : 1)) % count;
    }
}

std::string SettingsPanel::GetFormattedValue(size_t i) const {
    int value = 0;
    if (i >= options.size())
        return {};
    value = Read(i);
    if (options[i].min == 0 && options[i].max == 1)
        return value ? "On" : "Off";
    return std::to_string(value);
}

bool SettingsPanel::CanHoldToRepeat(size_t i) const {
    if (i >= options.size())
        return false;
    const Option& o = options[i];
    return !(o.min == 0 && o.max == 1) &&
           strcmp(o.key, "iPromptMode") &&
           strcmp(o.key, "fMenuAspectRatio");
}

bool SettingsPanel::StepSelectedOption(int direction) {
    int value = 0;
    if (!direction || selection < 0 || static_cast<size_t>(selection) >= options.size())
        return false;

    direction = direction < 0 ? -1 : 1;
    const Option& o = options[selection];
    value = Read(selection);
    if (o.min == 0 && o.max == 1)
        value ^= 1;
    else
        value += direction * o.step;
    value = std::clamp(value, o.min, o.max);
    if (value == Read(selection))
        return false;
    return Write(selection, value);
}
