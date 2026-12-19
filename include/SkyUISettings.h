#pragma once
#include "SettingsPanel.h"
#include "Settings.h"

class SkyUISettings : public SettingsPanel {
public:
    static const float aspects[6];

    SkyUISettings();
    int Read(size_t i, int padOverride = 0) const override;
    std::string GetFormattedValue(size_t i) const override;
    bool Write(size_t i, int value, int padOverride = 0) override;
    bool StepSelectedOption(int direction) override;
    bool RestoreSelected();
};
