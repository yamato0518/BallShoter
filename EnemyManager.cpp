#include "EnemyManager.h"
#include "Enemy.h"
#include "Player.h"
#include "CollisionManager.h"

//1行のCSVの文字列を配列にする補助関数
namespace
{
	vector<string> SplitCSVLine(const string& line)
	{
		vector<string> tokens;
		stringstream ss(line);
		string item;

		while (getline(ss, item, ','))
		{
			if(!item.empty() && item.back() == '\r') // Windowsの改行コード対策
			{
				item.pop_back();
			}
			tokens.push_back(item);
		}
		return tokens;
	}
}


// 敵の種類データ(test)

EnemyManager::EnemyManager()
{
	// 乱数生成器の初期化
	random_device rd;
	rng.seed(rd());
}

EnemyManager::~EnemyManager()
{
	ClearAll();
}

void EnemyManager::Initialize(CollisionManager* collisionManager, const BoxCollider& bounds)
{
	pCollisionManager = collisionManager;
	stageBounds = bounds;
	elapsedTime = 0.0f;

	bool loadedMaster = LoadEnemyMasterData("Data/EnemyTable.csv");
	bool loadedSchedule = LoadSpawnScheduleData("Data/SpawnSchedule.csv");

	if(!loadedMaster || !loadedSchedule)
	{
		cerr << "Failed to load enemy data. Using default test data." << endl;
		SetupDefaultData();
	}
}

//デフォルトデータの登録
void EnemyManager::SetupDefaultData()
{
	enemyMasterTable.clear();
	spawnSchedule.clear();

	//仮の敵データ登録
	enemyMasterTable[0] = { 0, "ZAKO", 1, 1.0f, 20.0f, 1, 10, 255, 0, 0 };
	enemyMasterTable[1] = { 1, "Swarm", 2, 1.0f, 15.0f, 1,5, 0, 255, 0 };
	enemyMasterTable[2] = { 2, "Boss", 10, 0.5f, 30.0f, 10,100, 170, 40, 230 };

	//仮のスポーンスケジュール登録
	//1.5秒ごとにZAKOを1体出現させるイベント
	spawnSchedule.push_back({ 0.0f, -1.0f, 10.0f, 0, SpawnPattern::FourSidesRandom, 2 });

	//開始15秒で12秒ごとに特殊敵が塊で出現
	spawnSchedule.push_back({ 15.0f, -1.0f, 20.0f, 1, SpawnPattern::HordeGroup, 2 });

	//開始30秒でボスが単体で出現
	spawnSchedule.push_back({ 60.0f, -1.0f, 0.0f, 2, SpawnPattern::BossSingle, 1 });
}

//敵マスターデータの読み込み
bool EnemyManager::LoadEnemyMasterData(const string& filePath)
{
	ifstream file(filePath);
	if (!file.is_open())
	{
		cerr << "Failed to open enemy master data file: " << filePath << endl;
		return false;
	}

	enemyMasterTable.clear();
	string line;
	bool isHeader = true;

	while (getline(file, line))
	{
		if (isHeader)
		{
			isHeader = false; // ヘッダー行をスキップ
			continue;
		}
		if (line.empty() || line == "\r") continue; // 空行をスキップ

		vector<string>cols = SplitCSVLine(line);
		if (cols.size() < 11) continue; //列数が足りない場合はスキップ

		EnemyData data;
		data.id            = stoi(cols[0]);
		data.name          = cols[1];
		data.baseHp        = stoi(cols[2]);
		data.baseSpeed     = stof(cols[3]);
		data.radius        = stof(cols[4]);
		data.attackDamage  = stoi(cols[5]);
		data.expValue      = stoi(cols[6]);
		data.mass          = stoi(cols[7]);
		data.colorR        = stoi(cols[8]);
		data.colorG        = stoi(cols[9]);
		data.colorB        = stoi(cols[10]);

		enemyMasterTable[data.id] = data;
	}
	return true;
}

//スポーンスケジュールデータの読み込み
bool EnemyManager::LoadSpawnScheduleData(const string& filePath)
{
	ifstream file(filePath);
	if(!file.is_open())
	{
		cerr << "Failed to open spawn schedule data file: " << filePath << endl;
		return false;
	}

	spawnSchedule.clear();
	string line;
	bool isHeader = true;

	while (getline(file, line))
	{
		if (isHeader)
		{
			isHeader = false; // ヘッダー行をスキップ
			continue;
		}
		if (line.empty() || line == "\r") continue; // 空行をスキップ

		vector<string> cols = SplitCSVLine(line);
		if (cols.size() < 6) continue; //列数が足りない場合はスキップ

		SpawnEventData ev;
		ev.triggerTime     = stof(cols[0]);
		ev.endTime         = stof(cols[1]);
		ev.reperatInterval = stof(cols[2]);
		ev.enemyId         = stoi(cols[3]);
		int patternInt     = stoi(cols[4]);
		ev.pattern         = static_cast<SpawnPattern>(patternInt);
		ev.spawnCount      = stoi(cols[5]);

		spawnSchedule.push_back(ev);
	}
	return true;
}

void EnemyManager::SpawnEnemy(const EnemyData& data, const Vector3& spawnPosition, float hpMult, float speedMult)
{
	Vector3 adjustedPos = spawnPosition;
	adjustedPos.y = data.radius; //敵の地面の高さに調整


	Enemy* newEnemy = new Enemy(data, hpMult, speedMult);
	newEnemy->SetPosition(adjustedPos);
	enemies.push_back(newEnemy);

	if (pCollisionManager != nullptr)
	{
		pCollisionManager->RegisterEnemy(newEnemy);
	}
}

void EnemyManager::Update(const Vector3& targetPosition)
{
	// スポーンタイマーの更新
	elapsedTime += FRAME_RATE;
	
	//スケジュールイベントの進行チェック
	for (auto& event : spawnSchedule)
	{
		if (elapsedTime < event.triggerTime) continue; //まだ開始時間に達していない

		if (event.endTime > 0.0f && elapsedTime > event.endTime) continue; //終了時間を過ぎている場合はスキップ

		if (event.reperatInterval <= 0.0f)
		{
			if (!event.isTriggeredOnce)
			{
				ExecuteSpawnEvent(event, targetPosition);
				event.isTriggeredOnce = true;
			}
		}
		else
		{
			event.internalTimer += FRAME_RATE;
			if (event.internalTimer >= event.reperatInterval)
			{
				ExecuteSpawnEvent(event, targetPosition);
				event.internalTimer = 0.0f;
			}
		}
	}

	//敵の更新
	for(Enemy* enemy : enemies)
	{
		if(enemy != nullptr && !enemy->IsDead())
		{
			enemy->Update(targetPosition);
		}
	}
}

void EnemyManager::ExecuteSpawnEvent(const SpawnEventData& eventData, const Vector3& playerPosition)
{
	//マスターテーブルに存在しないIDならスキップ
	auto it = enemyMasterTable.find(eventData.enemyId);
	if (it == enemyMasterTable.end()) return;

	const EnemyData& data = it->second;
	float hpMul = CalculateHpMultiplier(data.id);
	float speedMul = CaluculateSpeedMultiplier(data.id);

	//群れの場合はまず基準となる点を決める
	Vector3 hordeCenter = CaluculateFourSidesSpawnPos(playerPosition);

	for (int i = 0; i < eventData.spawnCount; i++)
	{
		if (enemies.size() >= maxEnemies) break; //最大数に達していたらスキップ

		Vector3 spawnPos{};
		switch (eventData.pattern)
		{
		case SpawnPattern::FourSidesRandom:
		case SpawnPattern::BossSingle:
			spawnPos = CaluculateFourSidesSpawnPos(playerPosition);
			break;

		case SpawnPattern::HordeGroup:
			spawnPos = CaluculateHordeOffsetPos(hordeCenter, 60.f);
			break;
		}
		SpawnEnemy(data, spawnPos, hpMul, speedMul);
	}
}

//四方からランダムに出現する座標を計算
Vector3 EnemyManager::CaluculateFourSidesSpawnPos(const Vector3& playerPosition)
{
	const float margin = 35.0f; //ステージの端からの余白
	const float minX = stageBounds.minPos.x + margin;
	const float maxX = stageBounds.maxPos.x - margin;
	const float minZ = stageBounds.minPos.z + margin;
	const float maxZ = stageBounds.maxPos.z - margin;

	uniform_int_distribution<int> sideDist(0, 3); // 0:左, 1:右, 2:上, 3:下
	uniform_real_distribution<float> randX(minX, maxX);
	uniform_real_distribution<float> randZ(minZ, maxZ);

	Vector3 candidate{}; // 候補座標
	const float minSafeDistance = 180.0f; // プレイヤーからの最小距離

	for (int attempt = 0; attempt < 8; attempt++)
	{
		int side = sideDist(rng);

		switch (side)
		{
		case 0: //左
			candidate = { randX(rng), 0.0f, maxZ };
			break;
		case 1: //右
			candidate = { randX(rng), 0.0f, minZ };
			break;
		case 2:
			candidate = { minX, 0.0f, randZ(rng) };
			break;
		case 3:
			candidate = { maxX, 0.0f, randZ(rng) };
			break;
		}

		Vector3 diff = candidate - playerPosition;
		diff.y = 0.0f; // y軸方向の距離は無視

		if (diff.Length() >= minSafeDistance)
		{
			return candidate;
		}
	}
	return candidate; // 最後の候補を返す
}

Vector3 EnemyManager::CaluculateHordeOffsetPos(const Vector3& centerPositoin, float clusterRadius)
{
	uniform_real_distribution<float> angleDist(0.0f, 6.28318530718f); // 0 ~ 2π
	uniform_real_distribution<float> radiusDist(0.0f, clusterRadius);

	float angle = angleDist(rng);
	float radius = radiusDist(rng);

	Vector3 pos = centerPositoin;
	pos.x += cos(angle) * radius;
	pos.z += sin(angle) * radius;

	// ステージの範囲内に収める
	const float margin = 25.0f;
	pos.x = clamp(pos.x, stageBounds.minPos.x + margin, stageBounds.maxPos.x - margin);
	pos.z = clamp(pos.z, stageBounds.minPos.z + margin, stageBounds.maxPos.z - margin);

	return pos;
}

//時間経過による強化倍率の計算
float EnemyManager::CalculateHpMultiplier(int enemyId) const
{
	if (enemyId == 0)
	{
		return 1.0f + (elapsedTime / 60.0f) * 0.1f; // 1分ごとに10%増加
	}
	return 1.0f + (elapsedTime / 60.0f) * 0.05f; // 1分ごとに5%増加
}

float EnemyManager::CaluculateSpeedMultiplier(int enemyId) const
{
	if (enemyId == 0)
	{
		float mult = 1.0f + (elapsedTime / 60.0f) * 0.2f; // 1分ごとに20%増加
		return min(mult, 3.0f); // 最大3倍まで
	}
	return 1.0f;
}

void EnemyManager::Draw()
{
	for (Enemy* enemy : enemies)
	{
		if(enemy != nullptr && !enemy->IsDead())
		{
			enemy->Draw();
		}
	}

	for (const ExpGem* gem : expGems)
	{
		if(gem != nullptr && !gem->IsCollected())
		{
			gem->Draw();
		}
	}
}

int EnemyManager::CleanupDeadEnemies()
{
	int deadCount = 0;

	enemies.erase(
		remove_if(enemies.begin(), enemies.end(),
			[this, &deadCount](Enemy* enemy)
			{
				if (enemy != nullptr && enemy->IsDead())
				{
					expGems.push_back(new ExpGem(enemy->GetCollider().center, enemy->GetExpValue()));
					
					delete enemy;
					deadCount++;
					return true;
				}
				return false;
			}),
		enemies.end()
	);
	return deadCount;
}

void EnemyManager::ClearAll()
{
	for (Enemy* enemy : enemies)
	{
		delete enemy;
	}
	enemies.clear();

	for (ExpGem* gem : expGems)
	{
		delete gem;
	}
	expGems.clear();
}

void EnemyManager::SetSpawnInterval(float interval)
{
	spawnInterval = interval;
}

void EnemyManager::SetMaxEnemies(size_t maxCount)
{
	maxEnemies = maxCount;
}

bool EnemyManager::UpdateExpGems(Player& player)
{
	bool didLevelUp = false; // このフレームでレベルアップしたかどうかのフラグ
	const Vector3& playerPos = player.GetCollider().center;
	const float magnetRange = player.GetMagnetRange();
	const float pickupRange = player.GetCollider().radius + 10.0f; // プレイヤーの半径に10を足した範囲で回収

	for (ExpGem* gem : expGems)
	{
		if (gem == nullptr || gem->IsCollected()) continue;

		gem->Update(playerPos, magnetRange, pickupRange);

		// プレイヤーが経験値を取得した場合の処理
		if (gem->IsCollected())
		{
			if (player.AddExp(gem->GetExpAmount()))
			{
				didLevelUp = true; // レベルアップした場合はフラグを立てる
			}
		}
	}
	return didLevelUp;
}

void EnemyManager::CleanupCollectedExpGems()
{
	expGems.erase(
		remove_if(expGems.begin(), expGems.end(),
			[](ExpGem* gem) {
				if (gem != nullptr && gem->IsCollected())
				{
					delete gem;
					return true;
				}
				return false;
			}),
		expGems.end()
	);
}