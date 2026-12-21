#include "DxLib.h"
#include "MouseControl.h"
#include "Scene.h"

namespace
{
    // ゲーム内のマウス座標
    float gameMouseX = 0.0f;
    float gameMouseY = 0.0f;

    // 前フレームの物理マウス座標
    int oldPhysicalX = 0;
    int oldPhysicalY = 0;
}

void InitializeMouseControl()
{
    int mouseX, mouseY;
    GetMousePoint(&mouseX, &mouseY);

    oldPhysicalX = mouseX;
    oldPhysicalY = mouseY;

    gameMouseX = (float)mouseX;
    gameMouseY = (float)mouseY;
}

void UpdateMouseControl()
{
    int mouseX, mouseY;
    GetMousePoint(&mouseX, &mouseY);

    // 物理マウスの移動量
    int moveX = mouseX - oldPhysicalX;
    int moveY = mouseY - oldPhysicalY;

    // 感度を反映
    gameMouseX += moveX * mouseSensitivity;
    gameMouseY += moveY * mouseSensitivity;

    // 画面外に出ないようにする
    if (gameMouseX < 0) gameMouseX = 0;
    if (gameMouseX > 1919) gameMouseX = 1919;

    if (gameMouseY < 0) gameMouseY = 0;
    if (gameMouseY > 1079) gameMouseY = 1079;

    // 次のフレーム用に保存
    oldPhysicalX = mouseX;
    oldPhysicalY = mouseY;
}

int GetGameMouseX()
{
    return (int)gameMouseX;
}

int GetGameMouseY()
{
    return (int)gameMouseY;
}