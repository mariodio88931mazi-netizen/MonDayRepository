#include "Boss.h"

// コンストラクタ
Boss::Boss()
{
    maxHp = 0;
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

    // 通常敵の初期化処理を再利用
    Enemy::Initialize(
        graphHandle,
        bossHP,
        startX,
        startY,
        0.0f,       // 移動速度0：その場に留まる
        exRate,
        true
    );
}

// ボスの更新
void Boss::Update()
{
    if (!alive)
    {
        return;
    }

    // 今は待機するだけ
    // 後から攻撃処理を追加する
}

// ボスの当たり判定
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