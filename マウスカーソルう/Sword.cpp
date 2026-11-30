#include "Sword.h"
#include "DxLib.h"
#include <string>
#include <cmath>
#include<math.h>

namespace
{
    float PointToSegmentDistance(
        float px, float py,
        float ax, float ay,
        float bx, float by)
    {
        float abX = bx - ax;
        float abY = by - ay;

        float apX = px - ax;
        float apY = py - ay;

        float lengthSquared = abX * abX + abY * abY;

        if (lengthSquared == 0.0f)
        {
            float dx = px - ax;
            float dy = py - ay;
            return sqrtf(dx * dx + dy * dy);
        }

        float t = (apX * abX + apY * abY) / lengthSquared;

        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;

        float closestX = ax + t * abX;
        float closestY = ay + t * abY;

        float dx = px - closestX;
        float dy = py - closestY;

        return sqrtf(dx * dx + dy * dy);
    }
}

// 円周率
#define DX_PI_F 3.14159265358979323846f
// 剣の初期化
void Sword::Initialize(
	int graphHandle,
	float startX,
	float startY,
	float startAngle,
	float exRate,
	float moveEasing,
	bool isAttacking
)
{
    // 剣関係
	graph = graphHandle;

	x = startX;
	y = startY;

	oldX = startX;
	oldY = startY;

	angle = startAngle;
	targetAngle = startAngle;
	rotationSpeed = 0.1f;
	scale = exRate;

	velocity = 0.0f;
	attackSpeed = 8.0f;

	easing = moveEasing;
	attack = isAttacking;

    // 剣の当たり判定関係
    float swordLength = -540.0f * scale;

    oldStartX = x;
    oldStartY = y;

    oldEndX = x + swordLength * cosf(angle);
    oldEndY = y + swordLength * sinf(angle);

    specialActive = false;
    specialX = 0.0f;
    specialY = 0.0f;
    specialTimer = 0;
}

// 剣の移動・角度

void Sword::Update()
{
    // 必殺技中
    if (specialActive)
    {
        // 前フレームの剣の線分を保存
        GetSwordSegment(
            oldStartX, oldStartY,
            oldEndX, oldEndY
        );

        // 必殺技方向へ高速移動
        x += specialX * SPECIAL_SPEED;
        y += specialY * SPECIAL_SPEED;

        attack = true;

        // 残り時間を減らす
        specialTimer--;

        if (specialTimer <= 0)
        {
            specialActive = false;
            attack = false;

            // 通常操作に戻すため座標を更新
            oldX = x;
            oldY = y;
        }

        return;
    }

    // 前フレームの剣の線分を保存
    GetSwordSegment(
        oldStartX, oldStartY,
        oldEndX, oldEndY
    );

    int mouseX;
    int mouseY;

    // マウスの現在位置を取得
    GetMousePoint(&mouseX, &mouseY);

    // 剣の位置を更新
    x += (mouseX - x) * easing;
    y += (mouseY - y) * easing;

    // マウスの方向を計算
    float dx = mouseX - x;
    float dy = mouseY - y;
    targetAngle = atan2f(dy, dx);

    // 剣の角度差を計算
    angleDifference = targetAngle - angle;

    while (angleDifference > DX_PI_F)
    {
        angleDifference -= 2.0f * DX_PI_F;
    }
    while (angleDifference < -DX_PI_F)
    {
        angleDifference += 2.0f * DX_PI_F;
    }

    // 角度を調整
    while (angle > 2.0f * DX_PI_F)
    {
        angle -= 2.0f * DX_PI_F;
    }
    while (angle < -2.0f * DX_PI_F)
    {
        angle += 2.0f * DX_PI_F;
    }

    // 前のフレームからの移動距離を計算
    float moveX = x - oldX;
    float moveY = y - oldY;

    velocity = sqrtf(moveX * moveX + moveY * moveY);

    bool isMousePressed =
        (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;

    if (!isMousePressed)
    {
        // 剣の角度を滑らかに変化
        angle += angleDifference * rotationSpeed;

        // 角度差による攻撃
        if (angleDifference > 0.8f || angleDifference < -0.8f)
        {
            attack = true;
        }
        else
        {
            attack = false;
        }
    }
    else
    {
        // 移動速度による攻撃
        if (velocity >= attackSpeed)
        {
            attack = true;
        }
        else
        {
            attack = false;
        }
    }

    // 次のフレーム用にプレイヤー位置も保存
    oldX = x;
    oldY = y;
}

float Sword::GetX() const
{
	return x;
}
float Sword::GetY() const
{
	return y;
}

// 剣の描画
void Sword::Draw()
{
	DrawRotaGraph2
	(
		static_cast<int>(x),
		static_cast<int>(y),
		625,
		85,
		scale,
		angle,
		graph,
		TRUE
	);

	// デバッグ
	DrawFormatString(10, 560, GetColor(255, 255, 255), "Sword Angle: %f", angle);
	DrawFormatString(10, 580, GetColor(255, 255, 255), "angleDifference: %f", angleDifference);
	DrawFormatString(10, 600, GetColor(255, 255, 255), "tragetangle: %f", targetAngle);
}


void Sword::DrawEffect(float x, float y, float scale, float graph)
{
	DrawGraph
	(
		static_cast<int>(x - 625 * scale),
		static_cast<int>(y - 85 * scale), 
		graph,
		TRUE
	);
}

void Sword::GetOldSwordSegment(
    float& startX, float& startY,
    float& endX, float& endY
) const
{
    startX = oldStartX;
    startY = oldStartY;

    endX = oldEndX;
    endY = oldEndY;
}

void Sword::GetSwordSegment(float& startx, float& starty, float& endx, float& endy) const
{
	// 柄の長さを始点にする
	startx = x;
	starty = y;

	// 画像の中心から剣先までの距離
	float swordLength = -540.0f * scale;
	// 剣の先端の座標を計算
	endx = x + swordLength * cos(angle);
	endy = y + swordLength * sin(angle);
}

float Sword::GetAttack() const
{
	return attack;
}

// 必殺
bool Sword::StartSpecialAttack(float mouseMoveX, float mouseMoveY)
{
    if (specialActive)
    {
        return false;
    }

    float length = sqrtf(
        mouseMoveX * mouseMoveX +
        mouseMoveY * mouseMoveY
    );

    // マウスがほとんど動いていない場合
    if (length < 0.1f)
    {
        return false;
    }

    // マウス移動方向の逆向き
    specialX = -mouseMoveX / length;
    specialY = -mouseMoveY / length;

    specialActive = true;
    specialTimer = SPECIAL_DURATION;

    attack = true;

    return true;
}

bool Sword::IsSpecialAttacking() const
{
    return specialActive;
}

bool Sword::CheckHit(
    float enemyX,
    float enemyY,
    float enemyRadius) const
{
    if (!attack)
    {
        return false;
    }

    // 前フレームの剣
    float oldSX = oldStartX;
    float oldSY = oldStartY;
    float oldEX = oldEndX;
    float oldEY = oldEndY;

    // 現在の剣
    float nowSX, nowSY, nowEX, nowEY;

    GetSwordSegment(
        nowSX, nowSY,
        nowEX, nowEY
    );

    // 剣の根元と先端、それぞれの移動距離
    float rootMove = sqrtf(
        (nowSX - oldSX) * (nowSX - oldSX) +
        (nowSY - oldSY) * (nowSY - oldSY)
    );

    float tipMove = sqrtf(
        (nowEX - oldEX) * (nowEX - oldEX) +
        (nowEY - oldEY) * (nowEY - oldEY)
    );

    // 大きい方の移動距離を使用
    float maxMove = (rootMove > tipMove) ? rootMove : tipMove;

    // 移動距離に応じて判定回数を増やす
    int steps = (int)ceilf(maxMove / 8.0f);

    if (steps < 1)
    {
        steps = 1;
    }

    // 前フレームから現在までを分割して判定
    for (int i = 0; i <= steps; i++)
    {
        float t = (float)i / steps;

        float sx = oldSX + (nowSX - oldSX) * t;
        float sy = oldSY + (nowSY - oldSY) * t;

        float ex = oldEX + (nowEX - oldEX) * t;
        float ey = oldEY + (nowEY - oldEY) * t;

        float distance = PointToSegmentDistance(
            enemyX, enemyY,
            sx, sy,
            ex, ey
        );

        if (distance <= enemyRadius + 12.0f)
        {
            return true;
        }
    }

    return false;
}

void DrawSpecialGauge()
{
    int x = 1600;
    int y = 30;

    int gaugeWidth = 45;
    int gaugeHeight = 18;
    int gaugeGap = 8;

    int white = GetColor(255, 255, 255);
    int yellow = GetColor(255, 210, 40);
    int gray = GetColor(70, 70, 70);

    // タイトル
    DrawString(
        x,
        y - 22,
        "SPECIAL ATTACK",
        white
    );

    // ゲージを5個描画
    for (int i = 0; i < 5; i++)
    {
        int left = x + i * (gaugeWidth + gaugeGap);
        int right = left + gaugeWidth;
        int top = y;
        int bottom = y + gaugeHeight;

        // 背景
        DrawBox(
            left, top,
            right, bottom,
            gray,
            TRUE
        );

        // たまった部分
        if (i < specialGauge)
        {
            DrawBox(
                left, top,
                right, bottom,
                yellow,
                TRUE
            );
        }

        // 枠線
        DrawBox(
            left, top,
            right, bottom,
            white,
            FALSE
        );
    }

    // 現在のゲージ数
    DrawFormatString(
        x,
        y + 25,
        white,
        "%d / %d",
        specialGauge,
        SPECIAL_GAUGE_MAX
    );
}