#pragma once

class Enemy
{
private:
    int hp;

public:
    // コンストラクタ
    Enemy();

    // ダメージ処理
    void Damage(int damage);

    // HP取得
    int GetHp() const;

    // 生存確認
    bool IsAlive() const;
};