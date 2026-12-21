#include "BossHP.h"
#include "Boss.h"
#include "DxLib.h"


void BossHP_Bar(Boss* boss)
{
    
    if (boss != nullptr && boss->IsAlive())
    {
        int barX = 500;
        int barY = 850;
        int barWidth = 920;
        int barHeight = 25;

        int white = GetColor(255, 255, 255);
        int red = GetColor(220, 30, 30);
        int gray = GetColor(60, 60, 60);

        int maxHP = boss->GetMaxHP();
        int currentHP = boss->GetHP();

        if (maxHP > 0)
        {
        float ratio = (float)currentHP / maxHP;
        int currentWidth = (int)(barWidth * ratio);

        DrawBox(
            barX, barY,
            barX + barWidth, barY + barHeight,
            gray, TRUE
            );

        DrawBox(
            barX, barY,
            barX + currentWidth, barY + barHeight,
            red, TRUE
            );

        DrawBox(
            barX, barY,
            barX + barWidth, barY + barHeight,
            white, FALSE
            );

        DrawFormatString(
            barX, barY + 30,
            white,
            "HAWK HP : %d / %d",
            currentHP, maxHP
            );
        }
    }
}