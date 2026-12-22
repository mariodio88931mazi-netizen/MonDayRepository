
#include "SwordCollision.h"
#include "Sword.h"
#include "Enemy.h"
#include <cmath>

// 点と線分の距離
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


// 剣の攻撃判定
Enemy* SwordCollision(
    Sword* sword,
    std::vector<std::unique_ptr<Enemy>>& enemies)
{
    if (sword == nullptr) return nullptr;

    if (!sword->GetAttack()) return nullptr;

    float oldStartX, oldStartY;
    float oldEndX, oldEndY;

    float startX, startY;
    float endX, endY;

    sword->GetOldSwordSegment(
        oldStartX, oldStartY,
        oldEndX, oldEndY
    );

    sword->GetSwordSegment(
        startX, startY,
        endX, endY
    );

    float rootMove = sqrtf(
        (startX - oldStartX) * (startX - oldStartX) +
        (startY - oldStartY) * (startY - oldStartY)
    );

    float tipMove = sqrtf(
        (endX - oldEndX) * (endX - oldEndX) +
        (endY - oldEndY) * (endY - oldEndY)
    );

    float maxMove = (rootMove > tipMove) ? rootMove : tipMove;

    int steps = (int)ceilf(maxMove / 8.0f);

    if (steps < 1) steps = 1;

    for (auto& enemy : enemies)
    {
        if (!enemy->IsAlive()) continue;

        float enemyRadius = enemy->GetRadius();
        float swordRadius = 12.0f;

        for (int i = 0; i <= steps; i++)
        {
            float t = (float)i / steps;

            float sampleStartX =
                oldStartX + (startX - oldStartX) * t;

            float sampleStartY =
                oldStartY + (startY - oldStartY) * t;

            float sampleEndX =
                oldEndX + (endX - oldEndX) * t;

            float sampleEndY =
                oldEndY + (endY - oldEndY) * t;

            float distance = PointToSegmentDistance(
                enemy->GetX(),
                enemy->GetY(),
                sampleStartX,
                sampleStartY,
                sampleEndX,
                sampleEndY
            );

            if (distance <= enemyRadius + swordRadius)
            {
                return enemy.get();
            }
        }
    }

    return nullptr;
}
