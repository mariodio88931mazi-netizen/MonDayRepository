#include "ImageManager.h"
#include "DxLib.h"
#include <cstdio>

// 画像ハンドル
int SwordGraph;
int BackGround;
int TitleGraph;
int MouseIcon;
int HawkGraph;
int FeatherGraph;
int BlueLightGraph;
int GameOverGraph;
int ExplosionGraph;
int TakomuraGraph;
int TakomuraNeckGraph;

const int BIRD_MAX = 2;
int Enemy_BIRD[BIRD_MAX];

const int EFFECT_MAX = 5;
int effectGraph[EFFECT_MAX];

// 画像読み込み
bool ImageManager::Initialize()
{
    SwordGraph = LoadGraph("img/sord.png");
    BackGround = LoadGraph("img/BackGround.png");
    TitleGraph = LoadGraph("img/Title.png");
    MouseIcon = LoadGraph("img/Mouseicon.png");
    FeatherGraph = LoadGraph("img/enemy/neck_takomura.png");// Feather.png
    BlueLightGraph = LoadGraph("img/effect/BlueLight.png");
    GameOverGraph = LoadGraph("img/GameOver.png");
    ExplosionGraph = LoadGraph("img/Explosion.png");
    TakomuraGraph = LoadGraph("img/ememy/Takomura.png");


    // 鷹のボス画像
    HawkGraph = LoadGraph("img/enemy/takomura.png");// Boss_hawk_Idol1.png

    if (SwordGraph == -1        ||
        BackGround == -1        ||
        TitleGraph == -1        ||
        MouseIcon == -1         ||
        HawkGraph == -1         ||
        FeatherGraph == -1      ||
        BlueLightGraph == -1    ||
        GameOverGraph == -1     ||
        ExplosionGraph == -1)
    {
        return false;
    }

    // 鳥画像
    for (int i = 0; i < BIRD_MAX; i++)
    {
        char fileName[100];

        sprintf_s(fileName, "img/enemy/BIRD%d.png", i);

        Enemy_BIRD[i] = LoadGraph(fileName);

        if (Enemy_BIRD[i] == -1)
        {
            return false;
        }
    }

    // エフェクト画像
    for (int i = 0; i < EFFECT_MAX; i++)
    {
        char fileName[100];

        sprintf_s(
            fileName,
            "img/effect/swordeffect%d.png",
            i
        );

        effectGraph[i] = LoadGraph(fileName);

        if (effectGraph[i] == -1)
        {
            return false;
        }
    }

    return true;
}

// 画像解放
void ImageManager::Finalize()
{
    DeleteGraph(SwordGraph);
    DeleteGraph(BackGround);
    DeleteGraph(TitleGraph);
    DeleteGraph(MouseIcon);
    DeleteGraph(HawkGraph);
    DeleteGraph(FeatherGraph);
	DeleteGraph(BlueLightGraph);

    for (int i = 0; i < BIRD_MAX; i++)
    {
        DeleteGraph(Enemy_BIRD[i]);
    }

    for (int i = 0; i < EFFECT_MAX; i++)
    {
        DeleteGraph(effectGraph[i]);
    }
}

int ImageManager::GetSwordGraph()
{
    return SwordGraph;
}

int ImageManager::GetBackGround()
{
    return BackGround;
}

int ImageManager::GetBirdGraph(int index)
{
    if (index < 0 || index >= BIRD_MAX)
    {
        return -1;
    }

    return Enemy_BIRD[index];
}

int ImageManager::GetHawkGraph()
{
    return HawkGraph;
}

int ImageManager::GetEffectGraph(int index)
{
    if (index < 0 || index >= EFFECT_MAX)
    {
        return -1;
    }

    return effectGraph[index];
}

int ImageManager::GetEffectMax()
{
    return EFFECT_MAX;
}

int ImageManager::GetTitleGraph()
{
    return TitleGraph;
}

int ImageManager::GetMouseIcon()
{
    return MouseIcon;
}

int ImageManager::GetFeaTherGraph()
{
    return FeatherGraph;
}

int ImageManager::GetBlueLightGraph()
{
	return BlueLightGraph;
}

int ImageManager::GetGameOverGraph()
{
    return GameOverGraph;
}

int ImageManager::GetSwordExplosionGraph()
{
    return ExplosionGraph;
}

int ImageManager::GetUrabosu()
{
    return 
}