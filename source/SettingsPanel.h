#pragma once

#include <algorithm>
#include <cstring>
#include <string>
#include <vector>

class SettingsPanel {
public:
    virtual ~SettingsPanel() = default;

    struct Option {
        const char* section;
        const char* key;
        const char* label;
        int fallback;
        int min;
        int max;
        int step;
    };

    std::wstring path;
    std::string status;
    int selection = 0;
    bool active = false;
    std::vector<Option> options;

    void MoveSelection(int direction, bool page = false) {
        if (!direction)
            return;

        const int count = static_cast<int>(options.size());

        if (!count) {
            selection = 0;
            return;
        }

        selection = std::clamp(selection, 0, count - 1);

        if (page) {
            const int pages = (count + 6) / 7;
            const int next =
                (selection / 7 + (direction < 0 ? pages - 1 : 1)) % pages;

            selection =
                std::min(next * 7 + selection % 7, count - 1);
        }
        else {
            selection =
                (selection + (direction < 0 ? count - 1 : 1)) % count;
        }
    }

    virtual int Read(size_t i, int padOverride = 0) const = 0;

    virtual std::string ValueLabel(size_t i) const {
        if (i >= options.size())
            return {};

        const auto& o = options[i];
        const int value = Read(i);

        if (o.min == 0 && o.max == 1)
            return value ? "On" : "Off";

        return std::to_string(value);
    }

    virtual bool Write(size_t i, int value, int padOverride = 0) = 0;

    bool Repeatable(size_t i) const {
        if (i >= options.size())
            return false;

        const auto& o = options[i];

        return
            !(o.min == 0 && o.max == 1) &&
            strcmp(o.key, "iPromptMode") &&
            strcmp(o.key, "fMenuAspectRatio");
    }

    virtual bool Change(int direction) {
        if (!direction ||
            selection < 0 ||
            static_cast<size_t>(selection) >= options.size())
            return false;

        direction = direction < 0 ? -1 : 1;

        const auto& o = options[selection];

        int value = Read(selection);

        if (o.min == 0 && o.max == 1)
            value ^= 1;
        else
            value += direction * o.step;

        value = std::clamp(value, o.min, o.max);

        if (value == Read(selection))
            return false;

        return Write(selection, value);
    }
};

