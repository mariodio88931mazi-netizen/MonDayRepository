#pragma once
#include "DxLib.h"
class Player;

class Sword
{
private:
    int graph;     // 剣の画像
    int strength;   // 剣の攻撃力
	int exp;       // 剣の経験値
	int level;     // 剣のレベル
	float angle;        // 現在の角度
	float targetAngle;  // 目標の角度
	float rotationSpeed; // 回転速度
    float x, y;         // 剣の現在位置
    float scale;        // 剣の大きさ
    float easing;       // 移動のなめらかさ
	bool attack;        // 攻撃中かどうかのフラグ
	float angleDifference; // 角度の差

    float oldX;
    float oldY;

    float oldstrength;

    float velocity;       // 剣の移動速度
    float attackSpeed;    // 攻撃判定が出る速

    // スイープ判定
    float oldStartX, oldStartY;
    float oldEndX, oldEndY;

    // 必殺
    bool specialActive;
    float specialX;
    float specialY;
    int SpTimer;
    int SpGauge;
    int gaugeTimer;
    float glowtime;
  
    const float SPECIAL_SPEED = 55.0f;
    const int SPECIAL_DURATION = 40;
    const int SPECIAL_GAUGE_MAX = 5;

    // 追加ステータス
    int UP_SPATK_Add = 5;
    int UP_SPATK_Mul = 1.2;
public:
    // 初期化
    void Initialize(
        int graphHandle,
        int power,
        float startX,
        float startY,
        float startAngle,
        float exRate,
        float moveEasing,
        bool isAttacking
    );

	void GetSwordSegment(float& startx, float& starty, float& endx, float& endy) const;

    void GetOldSwordSegment(
        float& startX, float& startY,
        float& endX, float& endY
    ) const;
	// 座標取得(当たり判定用)
    float GetX() const;
	float GetY() const;
    // 攻撃力取得
    float GetStrenngth()const;

    // 移動処理
    void Update();

    // 描画処理
    void Draw();
	void DrawEffect(float x, float y, float scale, float angle);

    // 攻撃可能
	float GetAttack() const;

    // 必殺中攻撃力アップ
    float SpStrength();

    // 必殺技開始
    bool StartSpecialAttack();

    // 必殺技中か
    bool IsSpecialAttacking() const;

    // 敵との当たり判定
    bool CheckHit(float enemyX,
        float enemyY,
        float enemyRadius
    )const;

    // 必殺ゲージ表示
    void DrawSpecialGauge() const;

    // 必殺ゲージ溜め
    void AddSpecial();

    void DeleteSPGraph();

    // 必殺エフェクト
    void DrawSpecialEffect() const;

    // 必殺演出
	void SpPerform() const;

	// 必殺技開始可能か
    bool CanStartSpecialAttack() const;

    // 必殺技カットイン用スポットライト
    void DrawSpecialSpotlight();
};