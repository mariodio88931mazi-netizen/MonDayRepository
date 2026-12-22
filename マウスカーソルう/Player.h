#pragma once

class Player
{
private:
    int MaxHP;              // 最大体力
    int HP;                 // HP
    int EXP;                // 経験値
    int Level;              // レベル
    int Powor;              // 攻撃力
    int PulsHP = 0;         // 追加HP

    float X, Y;             // 現在の座標
    float targetX, targetY; // 目標座標
    float move;              // 移動のなめらかさ

    bool alive;              // 生存状態

    int invincibleTimer;     // 無敵時間
    int invincibleDuration;  // 無敵時間の長さ

    bool P_IsHit;


public:
    void Initialize(
        int hp,
        int startx,
        int starty,
        int exp,
        int level,
        int AttackPowor,
        float moveEasing,
        bool alivecheck
    );

    void Draw();
    void Update();
    void LevelUp();

    bool HitCheck();// ダメージ食らった。ダメージエフェクト用
    int TakeDamage(int damage);

    float GetX() const;
    float GetY() const;
    int GetMaxHP() const;
    int GetHP() const;
    float GetPulsHP() const;
    void AddPulsHP(int value);
    bool IsAlive() const;
    bool IsInvincible() const;
};