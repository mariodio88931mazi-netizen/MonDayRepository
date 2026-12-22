#include "SwordExplosion.h"
#include "DxLib.h"

namespace
{
    const int FRAME_WIDTH = 512;
    const int FRAME_HEIGHT = 512;

    const int FRAME_MAX = 5;
    const int FRAME_SPEED = 5;
}

void SwordExplosion::Initialize()
{
    graph = -1;

    x = 0.0f;
    y = 0.0f;

    frame = 0;
    frameCount = 0;

    active = false;
}

void SwordExplosion::Start(
    int graphHandle,
    float startX,
    float startY)
{
    graph = graphHandle;

    x = startX;
    y = startY;

    frame = 0;
    frameCount = 0;

    active = true;
}

void SwordExplosion::Update()
{
    if (!active)
    {
        return;
    }

    frameCount++;

    // 5フレームごとに次のコマへ
    if (frameCount >= FRAME_SPEED)
    {
        frameCount = 0;
        frame++;

        // 最後まで再生したら終了
        if (frame >= FRAME_MAX)
        {
            active = false;
        }
    }
}

void SwordExplosion::Draw() const
{
    if (!active || graph == -1)
    {
        return;
    }

    int srcX = 0;
    int srcY = 0;

    // スプライトシート内の切り出し位置
    switch (frame)
    {
    case 0:
        srcX = 0;
        srcY = 0;
        break;

    case 1:
        srcX = 512;
        srcY = 0;
        break;

    case 2:
        srcX = 1024;
        srcY = 0;
        break;

    case 3:
        srcX = 0;
        srcY = 512;
        break;

    case 4:
        srcX = 1024;
        srcY = 512;
        break;
    }

    // 爆発を描画
    DrawRectGraph(
        (int)x - 256,
        (int)y - 256,
        srcX,
        srcY,
        srcX + FRAME_WIDTH,
        srcY + FRAME_HEIGHT,
        graph,
        TRUE
    );
}

bool SwordExplosion::IsActive() const
{
    return active;
}
