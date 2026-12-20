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

    int startTime;
    int duration;
    bool active;

    const int SPECIAL_DURATION = 600; // 0.6秒
    const int BOSS_DURATION = 1800;    // 1,8秒

public:
    CutIn();

    void StartSpecial();
    void StartBossWarning();

    void Update();
    void Draw();

    bool IsActive() const;
    CutInState GetType() const;
};