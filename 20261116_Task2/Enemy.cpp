#include "Enemy.h"
#include <iostream>

// コンストラクタ
Enemy::Enemy()
{
    hp = 100;
}

// ダメージ処理
void Enemy::Damage(int damage)
{
    if (!IsAlive())
    {
        return;
    }

    hp -= damage;

    if (hp < 0)
    {
        hp = 0;
    }

    std::cout << damage << "ダメージを与えた！"
        << std::endl;
}

// HP取得
int Enemy::GetHp() const
{
    return hp;
}

// 生存確認
bool Enemy::IsAlive() const
{
    return hp > 0;
}