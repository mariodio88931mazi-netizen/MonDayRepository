#include <cmath>
#include "CutIn.h"
#include "DxLib.h"

CutIn::CutIn()
{
    state = CutInState::None;
    startTime = 0;
    duration = 0;
    active = false;
}

// 必殺技カットイン開始
void CutIn::StartSpecial()
{
    state = CutInState::Special;
    startTime = GetNowCount();
    duration = SPECIAL_DURATION;
    active = true;
}

// ボス登場カットイン開始
void CutIn::StartBossWarning()
{
    state = CutInState::BossWarning;
    startTime = GetNowCount();
    duration = BOSS_DURATION;
    active = true;
}

void CutIn::Update()
{
    if (!active)
    {
        return;
    }

    int elapsedTime = GetNowCount() - startTime;

    if (elapsedTime >= duration)
    {
        active = false;
        state = CutInState::None;
    }
}

// 描画
void CutIn::Draw()
{
    if (!active)
    {
        return;
    }

    // 必殺技カットイン
    if (state == CutInState::Special)
    {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 150);

        DrawBox(
            0, 0, 1920, 1080,
            GetColor(0, 0, 0),
            TRUE
        );



        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    }

    // ボス登場カットイン
    else if (state == CutInState::BossWarning)
    {
        int elapsedTime = GetNowCount() - startTime;

        // 2秒周期でゆっくり明るさを変化
        float wave = (sinf(elapsedTime * 3.14159f / 1000.0f) + 1.0f) / 2.0f;

        int alpha = 70 + (int)(wave * 50);

        SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);

        DrawBox(
            0, 0, 1920, 1080,
            GetColor(100, 0, 0),
            TRUE
        );

        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

        const char* danger = "!!Danger!!";

        int fontSize = 80;
        SetFontSize(fontSize);

        int textWidth = GetDrawStringWidth(
            danger,
            static_cast<int>(strlen(danger))
        );

        DrawString(
            (1920 - textWidth) / 2,
            500,
            danger,
            GetColor(255, 0, 0)
        );
    }
}

// 演出中かどうか
bool CutIn::IsActive() const
{
    return active;
}

// 演出の種類
CutInState CutIn::GetType() const
{
    return state;
}