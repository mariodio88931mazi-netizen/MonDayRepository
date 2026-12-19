#include "SwordCamera.h"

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

    zooming = false;
}

void SwordCamera::StartZoom(float targetX, float targetY)
{
    x = targetX;
    y = targetY;

    targetZoom = 1.4f;

    zooming = true;
}

void SwordCamera::Update()
{
    if (!zooming)
    {
        return;
    }

    // èôÅXÇ…ägëÂ
    zoom += (targetZoom - zoom) * 0.1f;

    // ñ⁄ïWî{ó¶Ç…ãﬂÇ√Ç¢ÇΩÇÁí‚é~
    if (targetZoom - zoom < 0.01f)
    {
        zoom = targetZoom;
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
