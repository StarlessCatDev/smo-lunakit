#include "devgui/windows/WindowKeyboardHotkeys.h"

#include "nn/hid.h"

#include "game/Scene/StageSceneStateOption.h"
#include "game/Scene/StageSceneStatePauseMenu.h"

#include "custom/game/Scene/StageScene.h"

#include "Imgui.hpp"
#include "devgui/DevGuiManager.h"
#include "devgui/windows/WindowBase.h"
#include "devgui/windows/WindowStagePause.h"
#include "devgui/windows/WindowTAS.h"
#include "ghost/GhostManager.h"
#include "helpers/GetHelper.h"
#include "helpers/InputHelper.h"
#include "imgui.h"
#include "smo-tas/STAS.h"

WindowKeyboardHotkeys::WindowKeyboardHotkeys(DevGuiManager* parent, const char* winName, bool isActiveByDefault)
    : WindowBase(parent, winName, isActiveByDefault) {}

bool WindowKeyboardHotkeys::tryUpdateWinDisplay() {
    if (!WindowBase::tryUpdateWinDisplay())
        return false;

    ImGui::Checkbox("Enable", &mIsEnabled);
    if (ImGui::IsItemHovered())
        ImGui::SetItemTooltip("Only enabled after setting all the keys");
    ImGui::PushItemWidth(20);
    for (int i = 0; i < NUM_KEYS; i++)
        ImGui::InputText(keyNames[i], keys[i], 2, ImGuiInputTextFlags_CharsNoBlank | ImGuiInputTextFlags_AutoSelectAll);
    ImGui::PopItemWidth();

    return true;
}

bool WindowKeyboardHotkeys::isKey(char character, int key) {
    return character != 0 && keys[key][0] != 0 && keys[key][0] == character;
}

void WindowKeyboardHotkeys::updateWin() {
    WindowBase::updateWin();
    if (!mIsEnabled)
        return;

    char character = 0;
    char hold = 0;
    for (auto& mapping : imgui::key_mappings) {
        if (InputHelper::isKeyPress(mapping.hidKey))
            character = mapping.lowerChar;
        if (InputHelper::isKeyHold(mapping.hidKey))
            hold = mapping.lowerChar;
        else if (InputHelper::isKeyRelease(mapping.hidKey))
            hold = 0;
    }

    if (isKey(character, 0)) {  // Toggle Stage Pause
        WindowStagePause* win = DevGuiManager::instance()->getWindow<WindowStagePause>(windowNameStagePause);
        if (win)
            win->tryTogglePause();
    }
    if (isKey(character, 1)) {  // Advance Frame Single
        WindowStagePause* win = DevGuiManager::instance()->getWindow<WindowStagePause>(windowNameStagePause);
        if (win)
            win->requestAdvance();
    }
    if (isKey(hold, 2)) {  // Advance Frame Hold
        WindowStagePause* win = DevGuiManager::instance()->getWindow<WindowStagePause>(windowNameStagePause);
        if (win)
            win->requestAdvance();
    }
    if (isKey(character, 3)) {  // Start TAS
        STAS* tas = STAS::instance();
        WindowTAS* win = DevGuiManager::instance()->getWindow<WindowTAS>(windowNameTas);

        if (tas && win) {
            tas->mIsSpeedupDone = false;
            if (win->isStartTAS)
                tas->tryStartScript();
            if (win->isStartRecord)
                GhostManager::instance()->tryStartRecord();
            if (win->isStartReplay)
                GhostManager::instance()->tryStartReplay();
        }
    }
    if (isKey(character, 4)) {  // Stop TAS
        STAS* tas = STAS::instance();
        WindowTAS* win = DevGuiManager::instance()->getWindow<WindowTAS>(windowNameTas);

        if (tas && win) {
            tas->endScript();
            GhostManager::instance()->endRecord();
            GhostManager::instance()->endReplay();
        }
    }
    if (isKey(character, 5)) {  // Reload Save
        if (StageScene* scene = tryGetStageScene(); scene) {
            if (GameDataHolder* holder = tryGetGameDataHolder(); holder) {
                scene->mStagePauseMenu->mStateOption->mIsLoadData = true;
                holder->requestSetPlayingFileId(holder->getPlayingFileId());
                scene->kill();
            }
        }
    }
}
