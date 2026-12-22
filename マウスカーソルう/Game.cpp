#include "DxLib.h"
#include <cmath>
#include <vector>
#include <algorithm>
#include <memory>
#include <utility>
#include <cstdlib>
#include <ctime>

#include "Bird.h"
#include "Boss.h"
#include "BossHP.h"
#include "Config.h"
#include "CutIn.h"
#include "DamageText.h"
#include "Enemy.h"
#include "Feather.h"
#include "Game.h"
#include "ImageManager.h"
#include "MouseControl.h"
#include "Player.h"
#include "PlayerHP.h"
#include "Scene.h"
#include "skeleton.h"
#include "SoundManager.h"
#include "StageManager.h"
#include "Sword.h"
#include "SwordCamera.h"
#include "SwordCollision.h"
#include "SwordExplosion.h"

// ---------------------------------
// グローバル変数の実体
// ---------------------------------
// ダメージ表示
std::vector<DamageText> damageTexts;

int imgW, imgH;

double bgX = 0.0;
double scrollSpeed = 1.0;
int screenWidth = 1920;

int mouseX, mouseY;

double enemyX = -100.0;
double enemyY = 300.0;

double enemySpeed = 1.0;

double currentX = 0.0;
double currentY = 0.0;

double easing = 0.08;

double Rangi = 0.0;
double exRate = 0.2 + Rangi;

double angle = 0.0;

double counttime = 0.0;
float addTime = 0.001f;

bool gameOver = false;

int score = 0;
int addMAXENEMY = 0;

// エフェクトアニメーション
const int EFFECT_SPEED = 5;

int effectFrame = 0;     // 現在の画像番号
int effectCount = 0;     // コマ切り替え用
bool GraphActive = false;

float effectX = 0.0f;
float effectY = 0.0f;

bool effectHitThisAttack = false; // 1回の攻撃でエフェクトがヒットしたかどうかを追跡するフラグ

// マウスの前フレーム座標
int oldMouseX = 0;
int oldMouseY = 0;

// 右クリックの入力状態
bool oldRightClick = false;

// リザルト画面
bool isResultActive = false;
bool isFinalClear = false;

// リザルト情報
int resultScore = 0;
int resultDefeatedCount = 0;
int resultDamageTaken = 0;

// ゲーム中の集計
int defeatedCount = 0;
int damageTaken = 0;
// ---------------------------------
// ゲーム内オブジェクト
// ---------------------------------

namespace
{
    Sword sword;
    Player player;
    CutIn cutin;
    SoundManager soundManager;
    SwordCamera swordCamera;
    SwordExplosion swordExplosion;

	bool pendingSpecial = false;
	bool pendingBossSpawn = false;

    std::vector<std::unique_ptr<Enemy>> enemies;

    StageManager stageManager;

    std::vector<Feather> feathers;

    int worldScreen = -1;
}

void PlayTitleBGM()
{
    soundManager.PlayTitle();
}

void StartGameBGM()
{
    soundManager.StopTitle();
    soundManager.PlayBGM();
}

void ClickSound()
{
    soundManager.PlayClick();
}

// ---------------------------------
// ゲーム初期化
// ---------------------------------
bool GameInitialize()
{
    gameOver = false;

    score = 0;

    isResultActive = false;
    isFinalClear = false;

    resultScore = 0;
    resultDefeatedCount = 0;
    resultDamageTaken = 0;

    defeatedCount = 0;
    damageTaken = 0;

    // 画像読み込み
    if (!ImageManager::Initialize())
    {
        return false;
    }

    // 剣の画像サイズ
    GetGraphSize(
        ImageManager::GetSwordGraph(),
        &imgW,
        &imgH
    );

    GetMousePoint(&oldMouseX, &oldMouseY);
    oldRightClick = false;

    // 剣の初期化
    sword.Initialize(
        ImageManager::GetSwordGraph(),
        1,
        640.0f,
        360.0f,
        angle,
        exRate,
        easing,
        false
    );

    // プレイヤーの初期化
    player.Initialize(
        player.GetMaxHP(),//hp
        640.0f,//ｘ
        360.0f,//ｙ
        0,//exp
        1,//レベル
        1,//攻撃力
        easing,//移動ヌルヌル度
        true//生きてるか
    );

    bgX = 0.0;

    // エフェクトの初期状態
    effectFrame = 0;
    effectCount = 0;
    GraphActive = false;
    effectHitThisAttack = false;

    // ダメージ表記の初期化
    damageTexts.clear();

    enemies.clear();

    feathers.clear();

    // オブジェクト初期化
    swordCamera.Initialize();
    swordExplosion.Initialize();
    stageManager.Initialize();
    if (!soundManager.Initialize())
    {
        return false;
    }

    // カメラ
    worldScreen = MakeScreen(1920, 1080, TRUE);

    if (worldScreen == -1)
    {
        return false;
    }

    GetMousePoint(&oldMouseX, &oldMouseY);
    oldRightClick = false;

    // 追加
    InitializeMouseControl();

    return true;
}

//---------------------
// 敵の生成
//---------------------
void SpawnEnemy(const StageSpawnData& data)
{
    switch (data.type)
    {
    case StageEnemyType::Bird:
    {
        auto bird = std::make_unique<Bird>();

        bird->Initialize(
            ImageManager::GetBirdGraph(0),
            5,
            data.x,
            data.y,
            data.speed,
            exRate,
            true
        );

        bird->SetAnimationGraphs(
            ImageManager::GetBirdGraph(0),
            ImageManager::GetBirdGraph(1)
        );

        enemies.push_back(std::move(bird));
        break;
    }

    case StageEnemyType::Skeleton:
    {
        auto skeleton = std::make_unique<Skeleton>();
        break;
    }
    }
}

    // ---------------------------------
    // ゲーム更新
    // ---------------------------------
void GameUpdate()
{
    // ゲーム内マウス座標を更新
    UpdateMouseControl();

    swordCamera.Update();

    // ゲームオーバー後は爆発だけ更新
    if (gameOver)
    {
        swordExplosion.Update();
        return;
    }

    int mouseInput = GetMouseInput();
    bool rightClick = (mouseInput & MOUSE_INPUT_RIGHT) != 0;

    // カットイン中
    if (cutin.IsActive())
    {
        cutin.Update();

        // カットイン終了
        if (!cutin.IsActive())
        {
            // ズームを元に戻す
            swordCamera.EndZoom();

            // 必殺技を発動
            if (pendingSpecial)
            {
                soundManager.PlaySpecial();
                sword.StartSpecialAttack();
                pendingSpecial = false;
            }

            // ボスを生成
            if (pendingBossSpawn)
            {
                soundManager.StopBGM();
                soundManager.PlayBossBGM();
                auto newBoss = std::make_unique<Boss>();

                newBoss->Initialize(
                    ImageManager::GetHawkGraph(),
                    300,
                    250.0f,
                    180.0f,
                    0.5f
                );

                enemies.push_back(std::move(newBoss));

                pendingBossSpawn = false;
            }
        }

        return;
    }

    // ---------------------------------
    // 背景スクロール
    // ---------------------------------

    bgX += scrollSpeed;

    if (bgX >= screenWidth)
    {
        bgX = 0.0;
    }

    // ---------------------------------
    // 必殺技の入力処理
    // ---------------------------------

    int currentMouseX, currentMouseY;
    GetMousePoint(&currentMouseX, &currentMouseY);

    // 右クリックを押した瞬間だけ判定
    if (rightClick && !oldRightClick)
    {
        if (sword.CanStartSpecialAttack())
        {
            soundManager.SpStart();
            cutin.StartSpecial();
            pendingSpecial = true;

            swordCamera.StartZoom(
                sword.GetX(),
                sword.GetY()
            );

            oldRightClick = rightClick;
            return;
        }
    }

    // 次のフレーム用に保存
    oldMouseX = currentMouseX;
    oldMouseY = currentMouseY;
    oldRightClick = rightClick;

    // ---------------------------------
    // オブジェクト更新
    // ---------------------------------
    for (auto& enemy : enemies)
    {
        enemy->Update();
    }

    if (!gameOver)
    {
        sword.Update();
        player.Update();
    }


    for (auto& feather : feathers)
    {
        feather.Update();
    }
    feathers.erase(
        std::remove_if(
            feathers.begin(),
            feathers.end(),
            [](const Feather& feather)
            {
                return !feather.IsAlive();
            }
        ),
        feathers.end()
    );
    // ステージ更新
    stageManager.Update();

    // ボス出現要求を確認
    if (stageManager.ConsumeBossSpawnRequest())
    {
        if (stageManager.GetCurrentBossType() == BossType::Hawk)
        {
            cutin.StartBossWarning();
            pendingBossSpawn = true;
            return;
        }
    }

    // 通常敵の出現要求を取得
    for (const auto& data : stageManager.GetSpawnRequests())
    {
        SpawnEnemy(data);
    }

    // 出現重複させない
    stageManager.ClearSpawnRequests();

    // ---------------------------------
    // ボスの羽攻撃
    // ---------------------------------

    for (auto& enemy : enemies)
    {
        Boss* boss = dynamic_cast<Boss*>(enemy.get());

        if (boss == nullptr) continue;
        if (!boss->IsAlive()) continue;

        // 羽の発射要求を取得
        if (boss->BossFeather())
        {
            float bossX = boss->GetX();
            float bossY = boss->GetY();

            float playerX = player.GetX();
            float playerY = player.GetY();

            // 扇状に5枚発射
            const float angles[5] =
            {
                -0.5236f,
                -0.2618f,
                 0.0f,
                 0.2618f,
                 0.5236f
            };

            for (int i = 0; i < 5; i++)
            {
                Feather feather;

                feather.Initialize(
                    ImageManager::GetFeaTherGraph(),
                    bossX,
                    bossY,
                    playerX,
                    playerY,
                    angles[i]
                );

                feathers.push_back(feather);
            }
        }
    }

    // ---------------------------------
    // エフェクトアニメーション更新
    // ---------------------------------

    if (GraphActive)
    {
        effectCount++;

        // 5フレームごとに次の画像へ
        if (effectCount >= EFFECT_SPEED)
        {
            effectCount = 0;
            effectFrame++;

            // 最後の画像まで再生したら終了
            if (effectFrame >= ImageManager::GetEffectMax())
            {
                GraphActive = false;
            }
        }
    }

    //-------------------------
    // 剣当たり判定取得
    //-------------------------
    if (!sword.GetAttack())
    {
        effectHitThisAttack = false;
    }

    // 通常攻撃は1回だけ、必殺技は何度でも命中可能
    if (sword.GetAttack() &&
        (sword.IsSpecialAttacking() || !effectHitThisAttack))
    {
        Enemy* hitEnemy = SwordCollision(&sword, enemies);

        if (hitEnemy != nullptr)
        {
            int actualDamage =
                hitEnemy->TakeDamage(sword.GetStrenngth());
            soundManager.PlayAttack();
            if (actualDamage > 0 && !hitEnemy->IsAlive())
            {
                score += 100;
                defeatedCount++;
                sword.AddSpecial();
            }

            if (actualDamage > 0)
            {
                DamageText text;

                text.Initialize(
                    actualDamage,
                    hitEnemy->GetX(),
                    hitEnemy->GetY() - 60,
                    255, 0, 0
                );

                damageTexts.push_back(text);
            }

            effectX = hitEnemy->GetX();
            effectY = hitEnemy->GetY();

            effectFrame = 0;
            effectCount = 0;
            GraphActive = true;

            // 通常攻撃だけ命中制限をかける
            if (!sword.IsSpecialAttacking())
            {
                effectHitThisAttack = true;
            }
        }
    }

    // ---------------------------------
    // プレイヤーと敵の接触判定
    // ---------------------------------
    for (auto& enemy : enemies)
    {
        if (!player.IsAlive()) break;
        if (!enemy->IsAlive()) continue;

        float dx = player.GetX() - enemy->GetX();
        float dy = player.GetY() - enemy->GetY();

        float distance = sqrtf(dx * dx + dy * dy);

        const float playerRadius = 10.0f;

        if (!player.IsInvincible())
        {
            if (distance < playerRadius + enemy->GetRadius())
            {
                soundManager.PlayDamage();

                int actualDamage = player.TakeDamage(2);

                // プレイヤー死亡
                if (!player.IsAlive())
                {
                    if (!player.IsAlive())
                    {
                        // 火葬
                        swordExplosion.Start(
                            ImageManager::GetSwordExplosionGraph(),
                            player.GetX(),
                            player.GetY()
                        );

                        // ゲームオーバー音
                        soundManager.PlayGameOver();
                        soundManager.PlayGameOverBGM();

                        gameOver = true;
                        return;
                    }
                }

                if (actualDamage > 0)
                {
                    damageTaken += actualDamage;
                }
                // 実際にダメージを受けた場合だけ表示
                if (actualDamage > 0)
                {
                    DamageText text;
                    text.Initialize(
                        actualDamage,
                        player.GetX(),
                        player.GetY() - 40,
                        0,
                        0,
                        255
                    );
                    damageTexts.push_back(text);
                }
            }
        }
    }

    for (auto& feather : feathers)
    {
        if (!feather.IsAlive())continue;
        if (!player.IsAlive())break;

        float dx = player.GetX() - feather.GetX();
        float dy = player.GetY() - feather.GetY();

        float distance = sqrtf(dx * dx + dy * dy);

        const float playerRadius = 10.0f;

        if (!player.IsInvincible() &&
            distance < playerRadius + feather.GetRadius())
        {
            int actualDamage = player.TakeDamage(2);

            // プレイヤー死亡
            if (!player.IsAlive())
            {
                if (!player.IsAlive())
                {
                    // 火葬
                    swordExplosion.Start(
                        ImageManager::GetSwordExplosionGraph(),
                        player.GetX(),
                        player.GetY()
                    );

                    // ゲームオーバー音
                    soundManager.PlayGameOver();
                    soundManager.PlayGameOverBGM();

                    gameOver = true;
                    return;
                }
            }

            soundManager.PlayDamage();
            if (actualDamage > 0)
            {
                DamageText text;

                text.Initialize(
                    actualDamage,
                    player.GetX(),
                    player.GetY() - 40,
                    0,
                    0,
                    255
                );

                damageTexts.push_back(text);
            }

            // 当たった羽を消す
            feather.Kill();
        }
    }

    // ---------------------------------
    // ボス撃破判定
    // ---------------------------------
    bool bossDefeated = false;

    for (const auto& enemy : enemies)
    {
        // Boss型かどうかを判定
        Boss* bossEnemy = dynamic_cast<Boss*>(enemy.get());

        if (bossEnemy != nullptr && !enemy->IsAlive())
        {
            bossDefeated = true;
            break;
        }
    }

    // ボスを倒したらステージ進行
    if (bossDefeated)
    {
        stageManager.NotifyBossDefeated();

        isResultActive = true;

        // 最終ステージか判定
        isFinalClear = stageManager.IsAllStagesCleared();
        // 最終ステージクリアなら音を再生
        if (isFinalClear)
        {
            soundManager.StopBGM();
            soundManager.StopBossBGM();
            soundManager.PlayGameClear();
        }

        // リザルト情報を保存
        resultScore = score;
        resultDefeatedCount = defeatedCount;
        resultDamageTaken = damageTaken;
    }

    // ---------------------------------
    // 倒された敵を削除
    // ---------------------------------
    enemies.erase(
        std::remove_if(
            enemies.begin(),
            enemies.end(),
            [](const std::unique_ptr<Enemy>& enemy)
            {
                return !enemy->IsAlive();
            }
        ),
        enemies.end()
    );

    // 通常の艦隊が全滅した場合だけ通知
    if (!bossDefeated && enemies.empty())
    {
        stageManager.NotifyFleetDefeated();
    }
    // ---------------------------------
    // ダメージ表記の更新
    // ---------------------------------

    for (auto& text : damageTexts)
    {
        text.Update();
    }

    // 表示時間が終了したものを削除
    damageTexts.erase(
        std::remove_if(
            damageTexts.begin(),
            damageTexts.end(),
            [](const DamageText& text)
            {
                return !text.IsActive();
            }
        ),
        damageTexts.end()
    );
}
   
// ---------------------------------
// ゲーム描画
// --------------------------------
void GameDraw()
{
    // 描画先を一時画面に変更
    SetDrawScreen(worldScreen);

    // 画面をクリア
    ClearDrawScreen();

    // 背景1枚目
    DrawExtendGraph
    (
        static_cast<int>(bgX),
        0,
        static_cast<int>(bgX + screenWidth),
        1080,
        BackGround,
        FALSE
    );

    // 背景2枚目
    DrawExtendGraph
    (
        static_cast<int>(bgX - screenWidth),
        0,
        static_cast<int>(bgX),
        1080,
        BackGround,
        FALSE
    );

    DrawFormatString(
        20, 160,
        GetColor(255, 255, 0),
        "bgX : %.1f / screenWidth : %d",
        bgX, screenWidth
    );

    // キャラクター描画
    for (auto& enemy : enemies)
    {
        enemy->Draw();
    }

    // 羽の描画
    for (auto& feather : feathers)
    {
        feather.Draw();
    }

    // エフェクトを表示
    if (GraphActive)
    {
        DrawRotaGraph
        (
            (int)effectX,
            (int)effectY,
            1.0,
            0.0,
            ImageManager::GetEffectGraph(effectFrame),
            TRUE
        ); 
        // HIT表示
        DrawFormatString
        (
            600, 600,
            GetColor(255, 0, 0),
            "HIT!"
        );
    }

    // ダメージ表記
    for (auto& text : damageTexts)
    {
        text.Draw();
    }

    //---------------------------
    // カットイン描画
    //---------------------------

    if (cutin.IsActive())
    {
        cutin.Draw();

        if (cutin.GetType() == CutInState::Special)
        {
            sword.DrawSpecialSpotlight();
        }
    }

    // 剣を最後に描画して明るく見せる
    if (!gameOver)
    {
        sword.Draw();
        player.Draw();
    }

    // 爆発エフェクト
    swordExplosion.Draw();

    // ---------------------------------
    // カメラを使ってメイン画面に表示
    // ---------------------------------

    SetDrawScreen(DX_SCREEN_BACK);

    int drawWidth = 0;
    int drawHeight = 0;

    // 実際の描画先サイズを取得
    GetDrawScreenSize(&drawWidth, &drawHeight);

    float zoom = swordCamera.GetZoom();

    float viewWidth = 1920.0f / zoom;
    float viewHeight = 1080.0f / zoom;

    float left = swordCamera.GetX() - viewWidth / 2.0f;
    float top = swordCamera.GetY() - viewHeight / 2.0f;

    left = fmaxf(0.0f, fminf(left, 1920.0f - viewWidth));
    top = fmaxf(0.0f, fminf(top, 1080.0f - viewHeight));

    DrawRectExtendGraph(
        0, 0,
        1920, 1080,
        (int)left,
        (int)top,
        (int)(left + viewWidth),
        (int)(top + viewHeight),
        worldScreen,
        TRUE
    );
    // ---------------------------------
    // ボスHPバー
    // ---------------------------------
    for (auto& enemy : enemies)
    {
        Boss* bossEnemy = dynamic_cast<Boss*>(enemy.get());

        if (bossEnemy != nullptr && bossEnemy->IsAlive())
        {
            BossHP_Bar(bossEnemy);
        }
    }

    //
    // プレイヤーのHPバー
    //
    PlayerHP_Bar(&player);

    SetFontSize(25);

    sword.DrawSpecialGauge();

    DrawFormatString(
        1000, 50,
        GetColor(255, 0, 0),
        "score : %d", score
    );

    // リザルト画面
    if (isResultActive)
    {
        ResultScene(
            resultScore,
            resultDefeatedCount,
            resultDamageTaken,
            isFinalClear
        );
    }

    // ゲームオーバー画面
    if (gameOver)
    {
        GameOver();
    }
}

// ---------------------------------
// ゲーム終了処理
// ---------------------------------
void GameFinalize()
{
    soundManager.Finalize();

    if (worldScreen != -1)
    {
        DeleteGraph(worldScreen);
        worldScreen = -1;
    }

    ImageManager::Finalize();
}

// 取得関数
bool IsGameOver()
{
    soundManager.StopBGM();
    return gameOver;
}