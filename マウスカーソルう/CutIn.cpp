#include "CutIn.h"
#include "DxLib.h"

// コンストラクタ
CutIn::CutIn()
{
    state = CutInState::None;
    timer = 0;
    active = false;
}

// 必殺技カットイン開始
void CutIn::StartSpecial()
{
    state = CutInState::Special;
    timer = SPECIAL_DURATION;
    active = true;
}

// ボス登場カットイン開始
void CutIn::StartBossWarning()
{
    state = CutInState::BossWarning;
    timer = BOSS_DURATION;
    active = true;
}

// 更新
void CutIn::Update()
{
    if (!active)
    {
        return;
    }

    timer--;

    if (timer <= 0)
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
        int alpha = 100 + (timer % 10) * 10;

        if (alpha > 200)
        {
            alpha = 200;
        }

        // 赤い点滅
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);

        DrawBox(
            0, 0, 1920, 1080,
            GetColor(100, 0, 0),
            TRUE
        );

        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

        // Danger文字
        const char* danger = "!!!Danger!!!";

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