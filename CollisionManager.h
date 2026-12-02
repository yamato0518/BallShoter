#pragma once
#include "Collision.h"

class Player;
class Enemy;
class DrawBackground;

class CollisionManager
{
public:
	CollisionManager() = default;
	~CollisionManager() = default;	

	void RegisterPlayer(Player* player); //プレイヤーの登録
	void RegisterEnemy(Enemy* enemy); //敵の登録
	void ClearEnemies(); //敵のクリア
	void SetStageBounds(const BoxCollider& bounds); //ステージの境界を設定
	void RemoveDeadEnemies(); //死んだ敵を削除

	void Update(); //衝突判定の更新

private:
	void ResolveWallCollisions(); //壁との衝突判定
	void CheckEnemyCollisions(); //敵との衝突判定
	void CheckBulletCollisions(); //弾丸との衝突判定
	void CheckMeleeCollisions(); //近接攻撃との衝突判定
	void ResolveEnemyOverlaps(); //敵同士の重なりを解消

private:
	Player* pPlayer = nullptr;
	vector<Enemy*> enemies;
	BoxCollider stageBounds{};

	const float wallRestitution = 0.85f; // 壁との反発係数
	const float wallDamageSpeedThreshold = 200.0f; // 壁に衝突したときにダメージを与える速度閾値
	const float wallDamageSpeedUnit = 200.0f; // 壁に衝突したときのダメージ計算のための速度単位
};