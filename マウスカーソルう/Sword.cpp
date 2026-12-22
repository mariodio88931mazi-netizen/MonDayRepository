#include "Sword.h"
#include "DxLib.h"
#include "ImageManager.h"
#include "MouseControl.h"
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

namespace
{
    const float MOUSE_SENSITIVITY = 0.5f;
}

// 画像読み込み
int mouseicon = ImageManager::GetMouseIcon();

// 円周率
#define DX_PI_F 3.14159265358979323846f
// 剣の初期化
void Sword::Initialize(
	int graphHandle,
    int power,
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

    strength = power + 4;

	x = startX;
	y = startY;

	oldX = startX;
	oldY = startY;

    oldstrength = strength;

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
    SpTimer = 0;
    SpGauge  = 0;
    gaugeTimer = 0;

    glowtime = 0.0f;
}

// 剣の移動・角度

void Sword::Update()
{
    // 発光アニメーション用の時間
    glowtime += 0.08f;

    // 5秒ごとに必殺ゲージを1増やす
    gaugeTimer++;

    if (gaugeTimer >= 300)
    {
        gaugeTimer = 0;
        AddSpecial();
    }

    if (specialActive)
    {
        // 移動前の剣の線分を保存
        GetSwordSegment(
            oldStartX, oldStartY,
            oldEndX, oldEndY
        );

        // 剣を高速移動
        x += specialX * SPECIAL_SPEED;
        y += specialY * SPECIAL_SPEED;

        SpTimer--;

        if (SpTimer <= 0)
        {
            specialActive = false;
            attack = false;

            // マウスの現在位置に剣を戻す
            int mouseX = GetGameMouseX();
            int mouseY = GetGameMouseY();

            x = (float)mouseX;
            y = (float)mouseY;

            oldX = x;
            oldY = y;

            // 当たり判定の位置もリセット
            GetSwordSegment(
                oldStartX, oldStartY,
                oldEndX, oldEndY
            );

            // 攻撃力リセット
            strength = oldstrength;
        }

        return;
    }

    // 前フレームの剣の線分を保存
    GetSwordSegment(
        oldStartX, oldStartY,
        oldEndX, oldEndY
    );

    int mouseX = GetGameMouseX();
    int mouseY = GetGameMouseY();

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
float Sword::GetStrenngth()const
{
    return strength;
}

float Sword::SpStrength()
{
    strength = strength + UP_SPATK_Add * UP_SPATK_Mul;
    return strength;
}

// 剣の描画
void Sword::Draw()
{
    // 必殺ゲージ最大で光る
	if (specialActive == false && SpGauge == SPECIAL_GAUGE_MAX)
	{
		SpPerform();
	}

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
bool Sword::StartSpecialAttack()
{
    if (specialActive)
    {
        return false;
    }

    if (SpGauge < SPECIAL_GAUGE_MAX) return false;

    SpStrength();

    DrawSpecialEffect();

    // 剣先へ飛ばす
    specialX = -cosf(angle);
    specialY = -sinf(angle);

    specialActive = true;

    SpTimer = SPECIAL_DURATION;

    SpGauge = 0;
    gaugeTimer = 0;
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

void Sword::DrawSpecialGauge() const
{
    int x = 1200;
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
        if (i < SpGauge)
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

        if (SpGauge == 5)
        {
            DrawGraph(1000, 450, mouseicon, TRUE);
        }
    }

    // 現在のゲージ数
    DrawFormatString(
        x,
        y + 25,
        white,
        "%d / %d",
        SpGauge,
        SPECIAL_GAUGE_MAX
    );
}

void Sword::AddSpecial()
{
    if (SpGauge < SPECIAL_GAUGE_MAX)
    {
        SpGauge++;
    }
}

void Sword::DeleteSPGraph()
{
    DeleteGraph(mouseicon);
}

// 必殺技エフェクト
void Sword::DrawSpecialEffect() const
{
    if (!specialActive)
    {
        return;
    }

    // 剣先の座標
    float tipX = x - cosf(angle) * 540.0f * scale;
    float tipY = y - sinf(angle) * 540.0f * scale;

    // エフェクトの色
    int blue = GetColor(0, 200, 255);
    int white = GetColor(220, 255, 255);

    // 発動してからの経過フレーム
    int elapsed = SPECIAL_DURATION - SpTimer;

    // エネルギーの光線
    DrawLine(
        (int)(tipX - specialX * 600),
        (int)(tipY - specialY * 600),
        (int)tipX,
        (int)tipY,
        blue,
        8
    );

    // 輪が広がるアニメーション
    int pulse = elapsed % 12;
    int radius = 15 + pulse * 4;

    DrawCircle(
        (int)tipX,
        (int)tipY,
        radius,
        blue,
        FALSE
    );

    DrawCircle(
        (int)tipX,
        (int)tipY,
        radius / 2,
        white,
        FALSE
    );
}

void Sword::SpPerform() const
{
    // ゲージが最大でなければ光らせない
    if (SpGauge < SPECIAL_GAUGE_MAX)
    {
        return;
    }

    // 必殺技発動中は通常のオーラを消す
    if (specialActive)
    {
        return;
    }

    // 剣の根元と先端
    float startX, startY;
    float endX, endY;

    GetSwordSegment(
        startX, startY,
        endX, endY
    );

    // 光の明滅
    float pulse = (sinf(glowtime) + 1.0f) / 2.0f;

    int alpha = 70 + (int)(100 * pulse);

    // 明滅に合わせて画像サイズも少し変える
    float lightScale = 0.30f + 0.05f * pulse;

    SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);

    DrawRotaGraph(
        static_cast<int>(startX),
        static_cast<int>(startY),
        lightScale,
        0.0f,
        ImageManager::GetBlueLightGraph(),
        TRUE
    );

    // 描画設定を元に戻す
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

// 必殺カットインスポットライト
void Sword::DrawSpecialSpotlight()
{
    // 光の明滅
    glowtime += 0.08f;

    float pulse = (sinf(glowtime) + 1.0f) / 2.0f;

    // 光の大きさ
    float lightScale = 0.65f + 0.10f * pulse;

    // 光の透明度
    int alpha = 100 + (int)(70 * pulse);

    SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);

    // 剣の根本を中心に青い光を描画
    DrawRotaGraph(
        (int)x,
        (int)y,
        lightScale,
        0.0f,
        ImageManager::GetBlueLightGraph(),
        TRUE
    );
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}
bool Sword::CanStartSpecialAttack() const
{
    return !specialActive &&
        SpGauge >= SPECIAL_GAUGE_MAX;
}