#pragma once

class SoundManager
{
public:
    static bool Initialize();
    static void Finalize();

    static void PlayAttack();
    static void PlayDamage();
    static void PlaySpecial();

    static void PlayBGM();
    static void StopBGM();
    static void PlayTitle();

    static void PlayBossBGM();
    static void StopBossBGM();

    static void PlayGameOver();
    static void PlayGameOverBGM();
    static void PlayGameClear();
    static void PlayClick();
    static void StopTitle();
    static void SpStart();
};