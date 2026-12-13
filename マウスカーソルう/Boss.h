#pragma once
#include "Enemy.h"

class Boss : public Enemy
{
private:
    int maxHp;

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

    float GetRadius() const override;

    int GetHP() const;
    int GetMaxHP() const;
};
