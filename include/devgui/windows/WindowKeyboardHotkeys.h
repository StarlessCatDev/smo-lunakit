#pragma once

#include "devgui/windows/WindowBase.h"

__attribute__((used)) static const char* windowNameKbHotkeys = "Keyboard Hotkeys";

#define NUM_KEYS 6

class WindowKeyboardHotkeys : public WindowBase {
public:
    WindowKeyboardHotkeys(DevGuiManager* parent, const char* winName, bool isActiveByDefault);

    void updateWin() override;
    bool tryUpdateWinDisplay() override;

    const char* keyNames[NUM_KEYS] = {"Toggle Stage Pause", "Advance Frame Single", "Advance Frame Hold", "Start TAS", "Stop TAS", "Reload Save"};

    char keys[NUM_KEYS][2] = {"", "", "", "", "", ""};

    bool mIsEnabled = false;

private:
    bool isKey(char character, int key);
};
