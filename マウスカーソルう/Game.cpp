#include <cmath>
#include <vector>
#include <algorithm>
#include <memory>
#include <utility>
#include <cstdlib>
#include <ctime>
#include "DxLib.h"
#include "Game.h"
#include "Enemy.h"
#include "Sword.h"
#include "Bird.h"
#include "Boss.h"
#include "Feather.h"
#include "skeleton.h"
#include "Player.h"
#include "Scene.h"
#include "ImageManager.h"
#include "DamageText.h"
#include "StageManager.h"
#include "CutIn.h"
#include "SwordCamera.h"
#include "MouseControl.h"


// ---------------------------------
// グローバル変数の実体
// ---------------------------------
// ダメージ表示
std::vector<DamageText> damageTexts;

int imgW, imgH;

double bgX = 0.0;
double scrollSpeed = 2.0;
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
    SwordCamera swordCamera;

	bool pendingSpecial = false;
	bool pendingBossSpawn = false;


    std::vector<std::unique_ptr<Enemy>> enemies;

    StageManager stageManager;

    std::vector<Feather> feathers;

    int worldScreen = -1;
}

    /// --------------------------
    /// デバッグ用
    /// --------------------------
    void DrawCollisionDebug()
    {
        // 剣の線分座標
        float startX, startY;
        float endX, endY;

        sword.GetSwordSegment(
            startX, startY,
            endX, endY
        );

        // 剣の当たり判定を赤い線で表示
        DrawLine(
            (int)startX,
            (int)startY,
            (int)endX,
            (int)endY,
            GetColor(255, 0, 0),
            5
        );

        // 剣の根元を黄色い円で表示
        DrawCircle(
            (int)startX,
            (int)startY,
            8,
            GetColor(255, 255, 0),
            TRUE
        );

        // 剣の先端を緑色の円で表示
        DrawCircle(
            (int)endX,
            (int)endY,
            8,
            GetColor(0, 255, 0),
            TRUE
        );

        // 敵の当たり判定を青い円で表示
        for (auto& enemy : enemies)
        {
            if (!enemy->IsAlive())
            {
                continue;
            }

            DrawCircle(
                (int)enemy->GetX(),
                (int)enemy->GetY(),
                (int)enemy->GetRadius(),
                GetColor(0, 150, 255),
                FALSE
            );
        }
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
            10,//hp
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

        swordCamera.Initialize();

        // ステージ初期化
        stageManager.Initialize();

        // カメラ
        worldScreen = MakeScreen(1920, 1080, TRUE);

        int worldWidth = 0;
        int worldHeight = 0;

        GetGraphSize(worldScreen, &worldWidth, &worldHeight);

        printfDx(
            "worldScreen : %d x %d\n",
            worldWidth,
            worldHeight
        );

        int bgWidth = 0;
        int bgHeight = 0;

        GetGraphSize(BackGround, &bgWidth, &bgHeight);

        printfDx(
            "BackGround : %d x %d\n",
            bgWidth,
            bgHeight
        );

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

    //
    //
    //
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

            // ここは現在のSkeleton::Initializeの引数に合わせる
            // まだ実際のコードを確認してから実装する
            break;
        }
        }
    }

    //
    //
    //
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

// ---------------------------------
// ゲーム更新
// ---------------------------------
    void GameUpdate()
    {
        if (gameOver) return;

        // ゲーム内マウス座標を更新
        UpdateMouseControl();

        swordCamera.Update();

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
                    sword.StartSpecialAttack();
                    pendingSpecial = false;
                }

                // ボスを生成
                if (pendingBossSpawn)
                {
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
        sword.Update();
        player.Update();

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

        // ---------------------------------
        // 剣の攻撃判定
        // ---------------------------------

        if (!sword.GetAttack())
        {
            effectHitThisAttack = false;
        }

        //&& !effectHitThisAttack
        if (sword.GetAttack())
        {
            // ---------------------------------
            // 前フレームと現在の剣の線分を取得
            // ---------------------------------

            float oldStartX, oldStartY;
            float oldEndX, oldEndY;

            float startX, startY;
            float endX, endY;

            sword.GetOldSwordSegment(
                oldStartX, oldStartY,
                oldEndX, oldEndY
            );

            sword.GetSwordSegment(
                startX, startY,
                endX, endY
            );

            // ---------------------------------
            // 剣が移動した距離を計算
            // ---------------------------------

            float rootMove = sqrtf(
                (startX - oldStartX) * (startX - oldStartX) +
                (startY - oldStartY) * (startY - oldStartY)
            );

            float tipMove = sqrtf(
                (endX - oldEndX) * (endX - oldEndX) +
                (endY - oldEndY) * (endY - oldEndY)
            );

            // 根元と先端のうち、大きい移動距離を使う
            float maxMove = (rootMove > tipMove) ? rootMove : tipMove;

            // 約8ピクセル間隔で途中の剣を調べる
            int steps = (int)ceilf(maxMove / 8.0f);

            if (steps < 1)
            {
                steps = 1;
            }

            // ---------------------------------
            // 敵とのスイープ判定
            // ---------------------------------

            for (auto& enemy : enemies)
            {
                if (!enemy->IsAlive()) continue;

                const float enemyRadius = enemy->GetRadius();
                const float swordRadius = 12.0f;

                bool hit = false;

                // 前フレームから現在までの剣を順番に調べる
                for (int i = 0; i <= steps; i++)
                {
                    float t = (float)i / steps;

                    // 剣の根元を補間
                    float sampleStartX =
                        oldStartX + (startX - oldStartX) * t;

                    float sampleStartY =
                        oldStartY + (startY - oldStartY) * t;

                    // 剣の先端を補間
                    float sampleEndX =
                        oldEndX + (endX - oldEndX) * t;

                    float sampleEndY =
                        oldEndY + (endY - oldEndY) * t;

                    // 途中の剣と敵との距離を調べる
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
                        hit = true;
                        break;
                    }
                }

                // ---------------------------------
                // ヒットした場合の処理
                // ---------------------------------

                if (hit)
                {
                    int actualDamage =
                        enemy->TakeDamage(sword.GetStrenngth());

                    if (actualDamage > 0 && !enemy->IsAlive())
                    {
                        score += 100;
                        defeatedCount++;

                        // 敵を1体倒すごとにゲージを1増やす
                        sword.AddSpecial();
                    }

                    // 実際にダメージを与えた場合だけ表示
                    if (actualDamage > 0)
                    {
                        DamageText text;

                        text.Initialize(
                            actualDamage,
                            enemy->GetX(),
                            enemy->GetY() - 60,
                            255,
                            0,
                            0
                        );

                        damageTexts.push_back(text);
                    }

                    // ヒットエフェクト
                    effectX = enemy->GetX();
                    effectY = enemy->GetY();

                    effectFrame = 0;
                    effectCount = 0;
                    GraphActive = true;

                    // この攻撃では再度ヒットしない
                    effectHitThisAttack = true;

                    break;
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
                    int actualDamage = player.TakeDamage(2);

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
// ---------------------------------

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
    sword.Draw();
    player.Draw();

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
    // UIはズームの外で描画
    // ---------------------------------

    // ---------------------------------
    // ボスHPバー
    // ---------------------------------

    for (auto& enemy : enemies)
    {
        Boss* bossEnemy = dynamic_cast<Boss*>(enemy.get());

        if (bossEnemy != nullptr && bossEnemy->IsAlive())
        {
            int barX = 500;
            int barY = 850;
            int barWidth = 920;
            int barHeight = 25;

            int white = GetColor(255, 255, 255);
            int red = GetColor(220, 30, 30);
            int gray = GetColor(60, 60, 60);

            int maxHP = bossEnemy->GetMaxHP();
            int currentHP = bossEnemy->GetHP();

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
}

// ---------------------------------
// ゲーム終了処理
// ---------------------------------
void GameFinalize()
{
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
    return gameOver;
}
