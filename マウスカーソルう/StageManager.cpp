
#include "StageManager.h"
#include <cmath>

namespace
{
    const int MAX_STAGE = 3;

    // --------------------------------
    // 編隊を生成する
    // --------------------------------
    void CreateFormation(
        SpawnPattern pattern,
        StageEnemyType type,
        float centerX,
        float centerY,
        float speed,
        int count,
        std::vector<StageSpawnData>& result)
    {
        result.clear();

        const float spacing = 70.0f;
        const float radius = 150.0f;

        for (int i = 0; i < count; i++)
        {
            float x = centerX;
            float y = centerY;

            switch (pattern)
            {
            case SpawnPattern::V:
                x += (i % 2 == 0 ? -1 : 1)
                    * ((i + 1) / 2) * spacing;
                y += ((i + 1) / 2) * spacing * 0.5f;
                break;

            case SpawnPattern::Horizontal:
                x += (i - (count - 1) / 2.0f) * spacing;
                break;

            case SpawnPattern::Vertical:
                y += (i - (count - 1) / 2.0f) * spacing;
                break;

            case SpawnPattern::Circle:
            {
                float angle =
                    2.0f * 3.14159265f * i / count;

                x += cosf(angle) * radius;
                y += sinf(angle) * radius;
                break;
            }

            case SpawnPattern::Diagonal:
                x += i * spacing;
                y += i * spacing;
                break;

            default:
                break;
            }

            result.push_back({ type, x, y, speed });
        }
    }

    // --------------------------------
    // ステージ1の出現データ
    // --------------------------------

    const StageSpawnData STAGE1_SINGLE[] =
    {
        { StageEnemyType::Bird, -100, 350, 2.0f }
    };

    // ウェーブ1：単体
    const FleetData STAGE1_WAVE1_FLEETS[] =
    {
        {
            SpawnPattern::Single,
            STAGE1_SINGLE, 1,
            StageEnemyType::Bird,
            0, 0, 0, 0
        },

        // ウェーブ1：縦3体
        {
            SpawnPattern::Vertical,
            nullptr, 0,
            StageEnemyType::Bird,
            -100, 350, 2.0f, 3
        },

        // ウェーブ1：縦5体
        {
            SpawnPattern::Vertical,
            nullptr, 0,
            StageEnemyType::Bird,
            -100, 350, 2.0f, 5
        }
    };

    // ウェーブ2：横5体
    const FleetData STAGE1_WAVE2_FLEETS[] =
    {
        {
            SpawnPattern::Horizontal,
            nullptr, 0,
            StageEnemyType::Bird,
            -100, 350, 2.0f, 5
        }
    };

    // ウェーブ3：スケルトン単体
    const StageSpawnData STAGE1_SKELETON[] =
    {
        { StageEnemyType::Skeleton, -100, 350, 1.5f }
    };

    const FleetData STAGE1_WAVE3_FLEETS[] =
    {
        {
            SpawnPattern::Single,
            STAGE1_SKELETON, 1,
            StageEnemyType::Skeleton,
            0, 0, 0, 0
        }
    };

    // ウェーブ4：V字6体
    const FleetData STAGE1_WAVE4_FLEETS[] =
    {
        {
            SpawnPattern::V,
            nullptr, 0,
            StageEnemyType::Bird,
            -100, 350, 2.0f, 6
        }
    };

    const StageWaveData STAGE1_WAVES[] =
    {
        { STAGE1_WAVE1_FLEETS, 3 },
        { STAGE1_WAVE2_FLEETS, 1 },
        { STAGE1_WAVE3_FLEETS, 1 },
        { STAGE1_WAVE4_FLEETS, 1 }
    };

    // --------------------------------
    // ステージ2の出現データ
    // --------------------------------

    const StageSpawnData STAGE2_ENEMIES[] =
    {
        { StageEnemyType::Bird, -100, 150, 2.5f },
        { StageEnemyType::Bird, -100, 350, 2.5f },
        { StageEnemyType::Skeleton, -100, 250, 1.5f },
        { StageEnemyType::Skeleton, -100, 500, 1.5f }
    };

    const FleetData STAGE2_FLEET0[] =
    {
        {
            SpawnPattern::Single,
            &STAGE2_ENEMIES[0], 1,
            StageEnemyType::Bird,
            0, 0, 0, 0
        }
    };

    const FleetData STAGE2_FLEET1[] =
    {
        {
            SpawnPattern::Single,
            &STAGE2_ENEMIES[1], 1,
            StageEnemyType::Bird,
            0, 0, 0, 0
        }
    };

    const FleetData STAGE2_FLEET2[] =
    {
        {
            SpawnPattern::Single,
            &STAGE2_ENEMIES[2], 1,
            StageEnemyType::Skeleton,
            0, 0, 0, 0
        }
    };

    const FleetData STAGE2_FLEET3[] =
    {
        {
            SpawnPattern::Single,
            &STAGE2_ENEMIES[3], 1,
            StageEnemyType::Skeleton,
            0, 0, 0, 0
        }
    };

    const StageWaveData STAGE2_WAVES[] =
    {
        { STAGE2_FLEET0, 1 },
        { STAGE2_FLEET1, 1 },
        { STAGE2_FLEET2, 1 },
        { STAGE2_FLEET3, 1 }
    };

    // --------------------------------
    // ステージ3の出現データ
    // --------------------------------

    const StageSpawnData STAGE3_ENEMIES[] =
    {
        { StageEnemyType::Bird, -100, 200, 3.0f },
        { StageEnemyType::Bird, -100, 400, 3.0f },
        { StageEnemyType::Skeleton, -100, 300, 2.0f },
        { StageEnemyType::Skeleton, -100, 500, 2.0f }
    };

    const FleetData STAGE3_FLEET0[] =
    {
        {
            SpawnPattern::Single,
            &STAGE3_ENEMIES[0], 1,
            StageEnemyType::Bird,
            0, 0, 0, 0
        }
    };

    const FleetData STAGE3_FLEET1[] =
    {
        {
            SpawnPattern::Single,
            &STAGE3_ENEMIES[1], 1,
            StageEnemyType::Bird,
            0, 0, 0, 0
        }
    };

    const FleetData STAGE3_FLEET2[] =
    {
        {
            SpawnPattern::Single,
            &STAGE3_ENEMIES[2], 1,
            StageEnemyType::Skeleton,
            0, 0, 0, 0
        }
    };

    const FleetData STAGE3_FLEET3[] =
    {
        {
            SpawnPattern::Single,
            &STAGE3_ENEMIES[3], 1,
            StageEnemyType::Skeleton,
            0, 0, 0, 0
        }
    };

    const StageWaveData STAGE3_WAVES[] =
    {
        { STAGE3_FLEET0, 1 },
        { STAGE3_FLEET1, 1 },
        { STAGE3_FLEET2, 1 },
        { STAGE3_FLEET3, 1 }
    };

    // --------------------------------
    // ステージ2・3の登録
    // --------------------------------

    const StageData STAGES[MAX_STAGE - 1] =
    {
        {
            STAGE2_WAVES,
            sizeof(STAGE2_WAVES) / sizeof(STAGE2_WAVES[0]),
            BossType::Daitouryo
        },
        {
            STAGE3_WAVES,
            sizeof(STAGE3_WAVES) / sizeof(STAGE3_WAVES[0]),
            BossType::Dragon
        }
    };

    // ステージ1の登録
    const StageData STAGE1_DATA =
    {
        STAGE1_WAVES,
        sizeof(STAGE1_WAVES) / sizeof(STAGE1_WAVES[0]),
        BossType::Samurai
    };
}

// --------------------------------
// 初期化
// --------------------------------
void StageManager::Initialize()
{
    currentStage = 1;

    currentWaveIndex = 0;
    currentFleetIndex = 0;

    waitingForFleetClear = false;
    waitingForBossDefeat = false;
    bossSpawnRequested = false;
    allStagesCleared = false;

    spawnRequests.clear();

    LoadStage(currentStage);

    // 最初の艦隊を出現させる
    SpawnCurrentFleet();
}

// --------------------------------
// ステージ読み込み
// --------------------------------
void StageManager::LoadStage(int stage)
{
    currentWaveIndex = 0;
    currentFleetIndex = 0;

    waitingForFleetClear = false;
    waitingForBossDefeat = false;
    bossSpawnRequested = false;

    spawnRequests.clear();

    if (stage < 1 || stage > MAX_STAGE)
    {
        currentData = nullptr;
        allStagesCleared = true;
        return;
    }

    if (stage == 1)
    {
        currentData = &STAGE1_DATA;
    }
    else
    {
        currentData = &STAGES[stage - 2];
    }
}

// --------------------------------
// 現在の艦隊を出現させる
// --------------------------------
void StageManager::SpawnCurrentFleet()
{
    spawnRequests.clear();

    if (currentData == nullptr)
    {
        return;
    }

    if (currentWaveIndex >= currentData->waveCount)
    {
        return;
    }

    const StageWaveData& wave =
        currentData->waves[currentWaveIndex];

    if (currentFleetIndex >= wave.fleetCount)
    {
        return;
    }

    const FleetData& fleet =
        wave.fleets[currentFleetIndex];

    if (fleet.pattern == SpawnPattern::Single)
    {
        // 単体・個別配置
        for (int i = 0; i < fleet.enemyCount; i++)
        {
            spawnRequests.push_back(fleet.enemies[i]);
        }
    }
    else
    {
        // 編隊生成
        std::vector<StageSpawnData> formation;

        CreateFormation(
            fleet.pattern,
            fleet.formationType,
            fleet.centerX,
            fleet.centerY,
            fleet.speed,
            fleet.formationCount,
            formation
        );

        for (const auto& enemy : formation)
        {
            spawnRequests.push_back(enemy);
        }
    }

    waitingForFleetClear = true;
}

// --------------------------------
// 艦隊全滅通知
// --------------------------------
void StageManager::NotifyFleetDefeated()
{
    // 艦隊出現中でなければ何もしない
    if (!waitingForFleetClear)
    {
        return;
    }

    waitingForFleetClear = false;

    const StageWaveData& wave =
        currentData->waves[currentWaveIndex];

    // 次の艦隊へ
    currentFleetIndex++;

    if (currentFleetIndex < wave.fleetCount)
    {
        SpawnCurrentFleet();
        return;
    }

    // このウェーブの艦隊がすべて終了
    currentWaveIndex++;
    currentFleetIndex = 0;

    // 次のウェーブがある
    if (currentWaveIndex < currentData->waveCount)
    {
        SpawnCurrentFleet();
        return;
    }

    // 全ウェーブ終了。ボス出現
    bossSpawnRequested = true;
    waitingForBossDefeat = true;
}

// --------------------------------
// 更新
// --------------------------------
void StageManager::Update()
{
    // 時間制御は使用しない。
    // 艦隊の進行は NotifyFleetDefeated() で行う。
}

// --------------------------------
// 出現要求取得
// --------------------------------
const std::vector<StageSpawnData>&
StageManager::GetSpawnRequests() const
{
    return spawnRequests;
}

// --------------------------------
// 出現要求クリア
// --------------------------------
void StageManager::ClearSpawnRequests()
{
    spawnRequests.clear();
}

// --------------------------------
// ボス出現要求
// --------------------------------
bool StageManager::ConsumeBossSpawnRequest()
{
    if (!bossSpawnRequested)
    {
        return false;
    }

    bossSpawnRequested = false;
    return true;
}

// --------------------------------
// ボス撃破通知
// --------------------------------
void StageManager::NotifyBossDefeated()
{
    if (!waitingForBossDefeat)
    {
        return;
    }

    if (currentStage >= MAX_STAGE)
    {
        waitingForBossDefeat = false;
        allStagesCleared = true;
        return;
    }

    currentStage++;

    LoadStage(currentStage);

    // 次のステージの最初の艦隊を出現
    SpawnCurrentFleet();
}

// --------------------------------
// ボスの種類
// --------------------------------
BossType StageManager::GetCurrentBossType() const
{
    if (currentData == nullptr)
    {
        return BossType::Samurai;
    }

    return currentData->boss;
}

// --------------------------------
// ステージ番号
// --------------------------------
int StageManager::GetCurrentStage() const
{
    return currentStage;
}

// --------------------------------
// ボス撃破待ち
// --------------------------------
bool StageManager::IsWaitingForBossDefeat() const
{
    return waitingForBossDefeat;
}

// --------------------------------
// 全ステージクリア
// --------------------------------
bool StageManager::IsAllStagesCleared() const
{
    return allStagesCleared;
}
