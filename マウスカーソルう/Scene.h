#pragma once
#include "DxLib.h"

extern int stageSelect;
extern const int stageMax;

extern bool isPushEnter;
extern bool isPushDown;
extern bool isPushUp;

enum Scene {
    Start,
    Settings,  // 設定画面
    Init,
    Game,
    End
};

void StartScene();
int GetTitleButton(int mouseX, int mouseY);
int GetSettingsButton(int mouseX, int mouseY);
void SettingsScene();

void GameOver();
void GameClear();

void ResultScene(int score, int stage, int damageTaken, bool finalClear);





// マウス感度
extern float mouseSensitivity;