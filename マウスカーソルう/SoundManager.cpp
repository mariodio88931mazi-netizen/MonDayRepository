#include "SoundManager.h"
#include "DxLib.h"

namespace
{
    int attackSound = -1;
    int damageSound = -1;
    int gameOverSound = -1;
    int specialSound = -1;

    int bgmSound = -1;
    int bossBgmSound = -1;
    int gameOverBgmSound = -1;
    int gameClearSound = -1;
    int titleSound = -1;
    int clickSound = -1;
    int spstartSound = -1;
}

bool SoundManager::Initialize()
{
    attackSound = LoadSoundMem("sound/Attack.mp3");
    damageSound = LoadSoundMem("sound/damage.mp3");
    gameOverSound = LoadSoundMem("sound/GameOver.mp3");
    specialSound = LoadSoundMem("sound/SpAttack.mp3");

    bgmSound = LoadSoundMem("sound/BGM.mp3");
    bossBgmSound = LoadSoundMem("sound/BossBGM.mp3");
    gameOverBgmSound = LoadSoundMem("sound/GameOverBGM.mp3");
    gameClearSound = LoadSoundMem("sound/GameClear.mp3");
    titleSound = LoadSoundMem("sound/Title.mp3");
    clickSound = LoadSoundMem("sound/Click.mp3");
    spstartSound = LoadSoundMem("sound/SpStart.mp3");

    return attackSound != -1 &&
        damageSound != -1 &&
        gameOverSound != -1 &&
        specialSound != -1 &&
        bgmSound != -1 &&
        gameOverBgmSound != -1 &&
        gameClearSound != -1 &&
        titleSound != -1 &&
        clickSound != -1 &&
        spstartSound != -1;
}

void SoundManager::PlayAttack()
{
    PlaySoundMem(attackSound, DX_PLAYTYPE_BACK);
}

void SoundManager::PlayDamage()
{
    PlaySoundMem(damageSound, DX_PLAYTYPE_BACK);
}

void SoundManager::PlaySpecial()
{
    PlaySoundMem(specialSound, DX_PLAYTYPE_BACK);
}

void SoundManager::PlayBGM()
{
    PlaySoundMem(bgmSound, DX_PLAYTYPE_LOOP);
}

void SoundManager::StopBGM()
{
    StopSoundMem(bgmSound);
}

void SoundManager::PlayBossBGM()
{
    PlaySoundMem(bossBgmSound, DX_PLAYTYPE_LOOP);
}

void SoundManager::StopBossBGM()
{
    StopSoundMem(bossBgmSound);
}

void SoundManager::PlayGameOver()
{
    PlaySoundMem(gameOverSound, DX_PLAYTYPE_BACK);
}

void SoundManager::PlayGameOverBGM()
{
    PlaySoundMem(gameOverBgmSound, DX_PLAYTYPE_LOOP);
}

void SoundManager::PlayGameClear()
{
    PlaySoundMem(gameClearSound, DX_PLAYTYPE_BACK);
}

void SoundManager::SpStart()
{
    PlaySoundMem(spstartSound, DX_PLAYTYPE_BACK);
}

void SoundManager::PlayClick()
{
    if (clickSound == -1) return;

    PlaySoundMem(clickSound, DX_PLAYTYPE_BACK);
}

void SoundManager::PlayTitle()
{
    if (titleSound == -1) return;

    if (!CheckSoundMem(titleSound))
    {
        PlaySoundMem(titleSound, DX_PLAYTYPE_LOOP);
    }
}

void SoundManager::StopTitle()
{
    if (titleSound != -1)
    {
        StopSoundMem(titleSound);
    }
}

void SoundManager::Finalize()
{
    DeleteSoundMem(attackSound);
    DeleteSoundMem(damageSound);
    DeleteSoundMem(gameOverSound);
    DeleteSoundMem(specialSound);

    DeleteSoundMem(bgmSound);
    DeleteSoundMem(bossBgmSound);
    DeleteSoundMem(gameOverBgmSound);
    DeleteSoundMem(gameClearSound);
}