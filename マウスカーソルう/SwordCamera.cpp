#include "SwordCamera.h"
#include <cmath>

SwordCamera::SwordCamera()
{
    Initialize();
}

void SwordCamera::Initialize()
{
    zoom = 1.0f;
    targetZoom = 1.0f;

    x = 960.0f;
    y = 540.0f;

    targetX = 960.0f;
    targetY = 540.0f;

    zooming = false;
}

void SwordCamera::StartZoom(float targetX, float targetY)
{
    float zoomValue = 1.4f;

    float viewWidth = 1920.0f / zoomValue;
    float viewHeight = 1080.0f / zoomValue;

    // カメラが画面外を映さないように制限
    float halfWidth = viewWidth / 2.0f;
    float halfHeight = viewHeight / 2.0f;

    x = targetX;
    y = targetY;

    if (x < halfWidth)
        x = halfWidth;

    if (x > 1920.0f - halfWidth)
        x = 1920.0f - halfWidth;

    if (y < halfHeight)
        y = halfHeight;

    if (y > 1080.0f - halfHeight)
        y = 1080.0f - halfHeight;

    targetX = x;
    targetY = y;

    targetZoom = zoomValue;
    zooming = true;
}

void SwordCamera::Update()
{
    if (!zooming)
    {
        return;
    }

    // ズーム倍率を補間
    zoom += (targetZoom - zoom) * 0.1f;

    // カメラ位置を補間
    x += (targetX - x) * 0.1f;
    y += (targetY - y) * 0.1f;

    // 目標に十分近づいたら停止
    if (fabsf(targetZoom - zoom) < 0.01f &&
        fabsf(targetX - x) < 1.0f &&
        fabsf(targetY - y) < 1.0f)
    {
        zoom = targetZoom;
        x = targetX;
        y = targetY;
        zooming = false;
    }
}

float SwordCamera::GetZoom() const
{
    return zoom;
}

float SwordCamera::GetX() const
{
    return x;
}

float SwordCamera::GetY() const
{
    return y;
}

bool SwordCamera::IsZooming() const
{
    return zooming;
}

void SwordCamera::EndZoom()
{
    targetZoom = 1.0f;
    targetX = 960.0f;
    targetY = 540.0f;

    zooming = true;
}