
#include "Feather.h"
#include "DxLib.h"
#include <cmath>

Feather::Feather()
{
    X = 0.0f;
    Y = 0.0f;

    velocityX = 0.0f;
    velocityY = 0.0f;

    angle = 0.0f;
    speed = 1.0f;

    graph = -1;
    alive = false;
}

void Feather::Initialize(
    int graphHandle,
    float startX,
    float startY,
    float targetX,
    float targetY,
    float angleOffset)
{
    graph = graphHandle;

    X = startX;
    Y = startY;

    speed = 1.0f;
    alive = true;

    // プレイヤーの方向を計算
    float dx = targetX - startX;
    float dy = targetY - startY;

    // -tan(X/Y)で角度を決める
    angle = atan2f(dy, dx);

    // 扇状に広げる角度を追加
    angle += angleOffset;

    // 移動速度を計算
    velocityX = cosf(angle) * speed;
    velocityY = sinf(angle) * speed;
}

void Feather::Update()
{
    if (!alive) return;

    X += velocityX;
    Y += velocityY;

    // 画面外に出たら消滅
    if (X < -200 || X > 2120 ||
        Y < -200 || Y > 1280)
    {
        alive = false;
    }
}

void Feather::Draw()
{
    if (!alive) return;

    DrawRotaGraph(
        (int)X,
        (int)Y,
        0.5,
        angle,
        graph,
        TRUE
    );
}

bool Feather::IsAlive() const
{
    return alive;
}

float Feather::GetX() const
{
    return X;
}

float Feather::GetY() const
{
    return Y;
}

float Feather::GetRadius() const
{
    return 15.0f;
}

void Feather::Kill()
{
    alive = false;
}