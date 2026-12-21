#include "Dxlib.h"
#include "Game.h"
#include "MouseControl.h"

// ステージ選択用変数の実体
bool isPushUp = false;
bool isPushDown = false;
bool isPushEnter = false;

const int stageMax = 3;
int stageSelect = 0;

float mouseSensitivity = 1.0f;

void StartScene()
{
    DrawExtendGraph(
        0, 0,
        1920, 1080,
        BackGround,
        FALSE
    );

    DrawGraph(
        600, 250,
        TitleGraph,
        TRUE
    );

    // マウス座標
    int mouseX = GetGameMouseX();
    int mouseY = GetGameMouseY();
    SetMouseDispFlag(TRUE);

    // ボタンの色
    int startColor = GetColor(60, 60, 60);
    int settingColor = GetColor(60, 60, 60);

    // START GAME
    if (mouseX >= 750 && mouseX <= 1170 &&
        mouseY >= 550 && mouseY <= 630)
    {
        startColor = GetColor(100, 100, 180);
    }

    // SETTINGS
    if (mouseX >= 750 && mouseX <= 1170 &&
        mouseY >= 670 && mouseY <= 750)
    {
        settingColor = GetColor(100, 100, 180);
    }

    DrawBox(
        750, 550, 1170, 630,
        startColor,
        TRUE
    );

    DrawBox(
        750, 670, 1170, 750,
        settingColor,
        TRUE
    );

    DrawString(
        875, 575,
        "START GAME",
        GetColor(255, 255, 255)
    );

    DrawString(
        890, 695,
        "SETTINGS",
        GetColor(255, 255, 255)
    );
}

void GameOver()
{
    // ゲーム画面
    DrawExtendGraph(
        static_cast<int>(0.0),
        0,
        static_cast<int>(1300),
        1080,
        BackGround,
        FALSE);

    DrawFormatString(
        525, 250,
        GetColor(255, 0, 0),
        "GAME OVER"
    );
}

void GameClear()
{
    // ゲームクリア画面
}

void ResultScene(
    int score,
    int defeatedCount,
    int damageTaken,
    bool finalClear)
{
    // 背景を暗くする
    //SetDrawBlendMode(DX_BLENDMODE_ALPHA, 170);
    //DrawBox(
    //    0, 0, 1920, 1080,
    //    GetColor(0, 0, 0),
    //    TRUE
    //);
    //SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

    // リザルトパネル
    //DrawBox(
    //    510, 230, 1410, 850,
    //    GetColor(35, 35, 45),
    //    TRUE
    //);
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, 170);
    DrawBox(
        450, 230, 1400, 830,
        GetColor(0, 0, 0),
        TRUE
    );
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

    if (finalClear)
    {
        DrawString(
            800, 350,
            "FINAL CLEAR!",
            GetColor(255, 220, 80)
        );

        DrawString(
            800, 500,
            "THANK YOU FOR PLAYING!",
            GetColor(255, 255, 255)
        );

        return;
    }

    DrawString(
        800, 300,
        "STAGE CLEAR!",
        GetColor(255, 220, 80)
    );

    DrawFormatString(
        700, 430,
        GetColor(255, 255, 255),
        "SCORE : %d", score
    );

    DrawFormatString(
        700, 500,
        GetColor(255, 255, 255),
        "ENEMIES DEFEATED : %d", defeatedCount
    );

    DrawFormatString(
        700, 570,
        GetColor(255, 255, 255),
        "DAMAGE TAKEN : %d", damageTaken
    );
}

void SettingsScene()
{
    // 背景
    DrawExtendGraph(
        0, 0,
        1920, 1080,
        BackGround,
        FALSE
    );

    SetDrawBlendMode(DX_BLENDMODE_ALPHA, 170);
    DrawBox(
        0, 0, 1920, 1080,
        GetColor(0, 0, 0),
        TRUE
    );
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

    DrawString(
        800, 200,
        "SETTINGS",
        GetColor(255, 255, 255)
    );

    DrawString(
        700, 350,
        "MOUSE SENSITIVITY",
        GetColor(255, 255, 255)
    );

    // 選択中の設定を明るくする
    int slowColor = GetColor(150, 150, 150);
    int normalColor = GetColor(150, 150, 150);
    int fastColor = GetColor(150, 150, 150);

    if (mouseSensitivity == 0.5f)
        slowColor = GetColor(255, 220, 80);

    if (mouseSensitivity == 1.0f)
        normalColor = GetColor(255, 220, 80);

    if (mouseSensitivity == 1.5f)
        fastColor = GetColor(255, 220, 80);

    DrawBox(450, 450, 750, 550, slowColor, FALSE);
    DrawBox(810, 450, 1110, 550, normalColor, FALSE);
    DrawBox(1170, 450, 1470, 550, fastColor, FALSE);

    DrawString(550, 490, "SLOW", slowColor);
    DrawString(900, 490, "NORMAL", normalColor);
    DrawString(1270, 490, "FAST", fastColor);

    DrawString(
        850, 700,
        "BACK",
        GetColor(255, 255, 255)
    );
}

int GetTitleButton(int mouseX, int mouseY)
{
    // START GAME
    if (mouseX >= 750 && mouseX <= 1170 &&
        mouseY >= 550 && mouseY <= 630)
    {
        return 1;
    }

    // SETTINGS
    if (mouseX >= 750 && mouseX <= 1170 &&
        mouseY >= 670 && mouseY <= 750)
    {
        return 2;
    }

    return 0;
}

int GetSettingsButton(int mouseX, int mouseY)
{
    // SLOW
    if (mouseX >= 450 && mouseX <= 750 &&
        mouseY >= 450 && mouseY <= 550)
    {
        return 1;
    }

    // NORMAL
    if (mouseX >= 810 && mouseX <= 1110 &&
        mouseY >= 450 && mouseY <= 550)
    {
        return 2;
    }

    // FAST
    if (mouseX >= 1170 && mouseX <= 1470 &&
        mouseY >= 450 && mouseY <= 550)
    {
        return 3;
    }

    // BACK
    if (mouseX >= 800 && mouseX <= 1100 &&
        mouseY >= 680 && mouseY <= 760)
    {
        return 4;
    }

    return 0;
}