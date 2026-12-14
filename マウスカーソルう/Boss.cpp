#include "Boss.h"
#include "DxLib.h"
#include <cmath>

// コンストラクタ
Boss::Boss()
{
    maxHp = 0;

    moveTime = 0.0f;
    moveSpeed = 0.005f;

    centerX = 960.0f;
    centerY = 200.0f;

    moveWidth = 450.0f;
    moveHeight = 100.0f;

    trunRL = true;
}

// 初期化
void Boss::Initialize(
    int graphHandle,
    int bossHP,
    float startX,
    float startY,
    float exRate)
{
    maxHp = bossHP;

    Enemy::Initialize(
        graphHandle,
        bossHP,
        startX,
        startY,
        0.0f,
        exRate,
        true
    );

    moveTime = 0.0f;

    centerX = 960.0f;
    centerY = 200.0f;

    trunRL = true;
}

// ボス更新
void Boss::Update()
{
    if (!alive) return;

    // 時間を進める
    moveTime += moveSpeed;

    // ∞字軌道
    float oldX = static_cast<float>(x);

    x = centerX + moveWidth * sinf(moveTime);
    y = centerY + moveHeight * sinf(2.0f * moveTime);

    // 移動方向によって向きを変更
    if (x > oldX)
    {
        trunRL = true;
    }
    else if (x < oldX)
    {
        trunRL = false;
    }
}

// ボス描画
void Boss::Draw()
{
    if (!alive) return;

    if (trunRL)
    {
        DrawRotaGraph(
            static_cast<int>(x),
            static_cast<int>(y),
            scale,
            0.0,
            graph,
            TRUE
        );
    }
    else
    {
        DrawRotaGraph2(
            static_cast<int>(x),
            static_cast<int>(y),
            0,
            0,
            scale,
            0.0,
            graph,
            TRUE,
            TRUE
        );
    }
}

// 当たり判定
float Boss::GetRadius() const
{
    return 70.0f;
}

// 現在HP
int Boss::GetHP() const
{
    return hp;
}

// 最大HP
int Boss::GetMaxHP() const
{
    return maxHp;
}