
#pragma once
#include <vector>

// 敵の種類
enum class StageEnemyType
{
    Bird,
    Skeleton
};

// ボスの種類
enum class BossType
{
    Samurai,
    Daija,
    Daitouryo,
    Dragon
};

// 出現パターン
enum class SpawnPattern
{
    Single,
    V,
    Horizontal,
    Vertical,
    Circle,
    Diagonal
};

// 敵1体の情報
struct StageSpawnData
{
    StageEnemyType type;
    float x;
    float y;
    float speed;
};

// 1隊分の出現情報
struct FleetData
{
    SpawnPattern pattern;

    // 単体・個別配置用
    const StageSpawnData* enemies;
    int enemyCount;

    // 編隊用
    StageEnemyType formationType;
    float centerX;
    float centerY;
    float speed;
    int formationCount;
};

// 1ウェーブ分の情報
struct StageWaveData
{
    // このウェーブに含まれる艦隊
    const FleetData* fleets;
    int fleetCount;
};

// 1ステージの情報
struct StageData
{
    const StageWaveData* waves;
    int waveCount;

    BossType boss;
};

class StageManager
{
private:
    int currentStage;

    // 現在進行中のウェーブ・艦隊
    int currentWaveIndex;
    int currentFleetIndex;

    // 現在の艦隊が全滅するのを待っているか
    bool waitingForFleetClear;

    bool waitingForBossDefeat;
    bool bossSpawnRequested;
    bool allStagesCleared;

    const StageData* currentData;

    std::vector<StageSpawnData> spawnRequests;

    void LoadStage(int stage);

    // 現在の艦隊を出現させる
    void SpawnCurrentFleet();

public:
    void Initialize();
    void Update();

    // 艦隊全滅通知
    void NotifyFleetDefeated();

    // ボス関連
    bool ConsumeBossSpawnRequest();
    void NotifyBossDefeated();

    // 出現要求取得
    const std::vector<StageSpawnData>&
        GetSpawnRequests() const;

    BossType GetCurrentBossType() const;
    int GetCurrentStage() const;

    bool IsWaitingForBossDefeat() const;
    bool IsAllStagesCleared() const;

    void ClearSpawnRequests();
};
