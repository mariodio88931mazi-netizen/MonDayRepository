#include "Player.h"
#include "Config.h"
#include "DxLib.h"
#include "Game.h"
#include "MouseControl.h"

void Player::Initialize(
    int hp,
    int startx,
    int starty,
    int exp,
    int level,
    int AttackPowor,
    float moveEasing,
    bool alivecheck
)
{
    MaxHP = hp;
    HP = MaxHP;
    EXP = exp;
    Level = level;
    Powor = AttackPowor;

    X = startx;
    Y = starty;

    targetX = startx;
    targetY = starty;

    move = moveEasing;
    alive = alivecheck;

    // –³“GŽžŠÔ‚Ì‰Šú‰»
    invincibleTimer = 0;
    invincibleDuration = 60;
}

void Player::Update()
{
    if (!alive) return;

    int mouseX = GetGameMouseX();
    int mouseY = GetGameMouseY();

    X += (mouseX - X) * move;
    Y += (mouseY - Y) * move;

    // –³“GŽžŠÔ‚ðŒ¸‚ç‚·
    if (invincibleTimer > 0)
    {
        invincibleTimer--;
    }
}

void Player::Draw()
{
    if (!alive) return;

    // –³“G’†‚Í“_–Å‚³‚¹‚é
    if (invincibleTimer == 0 || invincibleTimer % 10 < 5)
    {
        int Color = GetColor(255, 0, 0);
        DrawCircle(
            static_cast<int>(X),
            static_cast<int>(Y),
            10,
            Color,
            TRUE
        );
    }
}

int Player::TakeDamage(int damage)
{
    // Ž€–S’†E–³“G’†Eƒ_ƒ[ƒW0ˆÈ‰º‚È‚ç‰½‚à‚µ‚È‚¢
    if (!alive || invincibleTimer > 0 || damage <= 0)
    {
        return 0;
    }

    int actualDamage = damage;

    // HPˆÈã‚Ìƒ_ƒ[ƒW‚ðŽó‚¯‚½ê‡
    if (actualDamage > HP)
    {
        actualDamage = HP;
    }

    HP -= actualDamage;

    if (HP <= 0)
    {
        HP = 0;
        alive = false;
    }

    // –ñ1•bŠÔ–³“G
    invincibleTimer = invincibleDuration;

    return actualDamage;
}

void Player::LevelUp()
{

}

void Player::AddPulsHP(int value)
{
    if (value > 0)
    {
        PulsHP += value;
    }
}

float Player::GetX() const
{
    return X;
}

float Player::GetY() const
{
    return Y;
}

int Player::GetMaxHP() const
{
    return P_first_HP + PulsHP;
}

int Player::GetHP() const
{
    return HP;
}

float Player::GetPulsHP() const
{
    return PulsHP;
}

bool Player::IsAlive() const
{
    return alive;
}

bool Player::IsInvincible() const
{
    return invincibleTimer > 0;
}

//bool Player::HitCheck()
//{
//
//}