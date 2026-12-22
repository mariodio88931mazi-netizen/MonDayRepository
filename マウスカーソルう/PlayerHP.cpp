#include "PlayerHP.h"
#include "Player.h"
#include "DxLib.h"

void PlayerHP_Bar(Player* player)
{
    if (player == nullptr)
    {
        return;
    }

    int barX = 20;
    int barY = 100;
    int barHeight = 25;

    int white = GetColor(255, 255, 255);
    int red = GetColor(220, 30, 30);
    int gray = GetColor(60, 60, 60);

    int maxHP = player->GetMaxHP();
    int currentHP = player->GetHP();

    if (maxHP <= 0)
    {
        return;
    }

    int barWidth = maxHP * 10;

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
        "PLAYER HP : %d / %d",
        currentHP, maxHP
    );
}