#pragma once
#include "Enemy.h"

class Boss : public Enemy
{
private:
    int maxHp;

    float moveTime;
    float moveSpeed;
    float centerX;
    float centerY;
    float moveWidth;
    float moveHeight;

    bool trunRL;

    int featherTimer;
    int featherInterval;
    bool featherRequest;

public:
    Boss();

    void Initialize(
        int graphHandle,
        int bossHP,
        float startX,
        float startY,
        float exRate
    );

    void Update() override;
    void Draw() override;

    float GetRadius() const override;

    int GetHP() const;
    int GetMaxHP() const;

    int BossFeather();
};
