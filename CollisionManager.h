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
	void ApplyPositionCorrection(Enemy& a, Enemy& b, const Collision::Contact& c); //衝突後の位置の補正
	float ResolveVelocity(Enemy& a, Enemy& b, const Collision::Contact& c); //跳ね返りのインパルスを加える
	void ApplyChainDamage(Enemy& a, Enemy& b, bool knockA, bool knockB, float impactSpeed); //連鎖ダメージを与える(少なくとも一方が吹き飛んでいるときのみ呼ぶ）
	bool SphereInFan(const Vector3& origin, const Vector3& forward, float reach, float cosHalfAngle, const SphereCollider& target, Vector3& outDir); //敵が近接攻撃の扇の範囲にいるか

private:
	Player* pPlayer = nullptr;
	vector<Enemy*> enemies;
	BoxCollider stageBounds{};

	const float wallRestitution = 0.85f; // 壁との反発係数
	const float wallDamageSpeedThreshold = 200.0f; // 壁に衝突したときにダメージを与える速度閾値
	const float wallDamageSpeedUnit = 200.0f; // 壁に衝突したときのダメージ計算のための速度単位
	const float knockbackSpeedThreshold = 150.0f; // 敵が吹き飛んでいる状態の速度閾値
	const float chainDamageSpeedUnit = 150.0f; //速さがこの値増えるごとに、基礎ダメージ増加
	const float minLaunchSpeed = 300.0f; //吹き飛ぶ速さの最低値
	const float massResistance = 0.3f; //吹き飛びやすさ
};