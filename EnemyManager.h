#pragma once
#include "CollisionManager.h"
#include "Enemy.h"
#include "EnemyData.h"
#include "SpawnEventData.h"
#include "ExpGem.h"

class Enemy;
class CollisionManager;

class EnemyManager
{
public:
	EnemyManager();
	~EnemyManager();

	// 初期化
	void Initialize(CollisionManager* collisionManamger, const BoxCollider& bounds);

	//デフォルトデータの登録(CSVファイルが読み込めなかった場合のテスト用)
	void SetupDefaultData();

	//データの読み込み
	bool LoadEnemyMasterData(const string& filePath);
	bool LoadSpawnScheduleData(const string& filePath);

	// 敵の更新
	void Update(const Vector3& targetPosition);
	void Draw();

	// 敵の削除
	int CleanupDeadEnemies();

	// 敵のクリア
	void ClearAll();

	//難易度調整用セッター
	void SetSpawnInterval(float interval);
	void SetMaxEnemies(size_t maxCount);

	//経験値アイテムの更新
	bool UpdateExpGems(Player& player); //このフレームでレベルアップしたか
	void CleanupCollectedExpGems();

	float GetElapsedTime() { return elapsedTime; }

private:
	//スポーン実行処理
	void SpawnEnemy(const EnemyData& data, const Vector3& spawnPosition, float hpMult, float speedMult);
	void ExecuteSpawnEvent(const SpawnEventData& eventData, const Vector3& playerPosition);

	//パターン別の座標計算
	Vector3 CaluculateFourSidesSpawnPos(const Vector3& playerPosition);
	Vector3 CaluculateHordeOffsetPos(const Vector3& centerPosition, float clusterRadius);

	//時間経過による強化倍率の計算
	float CalculateHpMultiplier(int enemyId) const;
	float CaluculateSpeedMultiplier(int enemyId) const;
	
private:
	vector<Enemy*> enemies;
	CollisionManager* pCollisionManager = nullptr;
	BoxCollider stageBounds{};

	//スポーン制御変数
	float spawnTimer = 0.0f;
	float spawnInterval = 2.0f; //スポーン間隔（秒）
	float minSpawnDistance = 50.0f; //プレイヤーからの最小スポーン距離
	float enemyGroundY = 20.0f; //敵の地面の高さ

	//マスターデータ＆スケジュール
	unordered_map<int, EnemyData> enemyMasterTable;
	vector<SpawnEventData> spawnSchedule;

	//経過時間・制限管理
	float elapsedTime = 0.0f; //経過時間（秒）
	size_t maxEnemies = 50; //最大同時出現数
	
	vector<ExpGem*> expGems; //経験値アイテムのリスト

	mt19937 rng;
};