#pragma once

enum class CutInState
{
    None,
    Special,
    BossWarning
};

class CutIn
{
private:
    CutInState state;

    int timer;
    bool active;

    const int SPECIAL_DURATION = 30;
    const int BOSS_DURATION = 60;

public:
    CutIn();

    void StartSpecial();
    void StartBossWarning();

    void Update();
    void Draw();

    bool IsActive() const;
    CutInState GetType() const;
};