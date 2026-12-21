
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
    Hawk,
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

    // 現在のウェーブ
    int currentWaveIndex;

    // 次に出現させる艦隊の番号
    int currentFleetIndex;

    // 全艦隊が出現済みか
    bool allFleetsSpawned;

    // 次の艦隊が出るまでのタイマー
    int fleetSpawnTimer;

    // 艦隊の出現間隔（60FPSなら180 = 3秒）
    const int fleetSpawnInterval = 180;

    bool waitingForBossDefeat;
    bool bossSpawnRequested;
    bool allStagesCleared;

    const StageData* currentData;

    std::vector<StageSpawnData> spawnRequests;

    void LoadStage(int stage);

    // 指定した艦隊を出現させる
    void SpawnFleet(const FleetData& fleet);

    // ウェーブの最初の艦隊を出現させる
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

    // リザルト画面から次のステージへ進む
    void ProceedToNextStage();
};
