#pragma once
#include "PhysicsBody.h"
#include "DamagePopupManager.h"


class Character
{
public:
	Character();
	virtual ~Character();


	virtual void Update() = 0; // 純粋仮想関数
	virtual void Draw() = 0; // 純粋仮想関数

	virtual void TakeDamage(int damage, bool isPlayer, DamageType damageType = DamageType::Normal); // ダメージを受ける
	void UpdateInvincible(float deltaTime); // 無敵時間の更新
	void DrawGroundShadow(const Vector3& position, float radius) const;

	void SetPosition(const Vector3& newPos); // 位置の設定
	static void SetDamagePopupManager(DamagePopupManager* manager); // ダメージポップアップマネージャーの設定
	
	const Vector3& GetVelocity() const { return velocity; } 
	const float GetSpeed() const { return speed; }
	const float GetRadius() const { return radius; }
	SphereCollider& GetMutableCollider() { return collider; }
	const SphereCollider& GetCollider() const { return collider; }
	PhysicsBody& GetPhysics() { return physics; }
	const PhysicsBody& GetPhysics() const { return physics; }

	bool IsDead() const { return isDead; }
	bool IsInvincible() const { return invincibleTimer > 0.0f; }


protected:
	SphereCollider collider;
	Vector3 velocity;
	PhysicsBody physics;
	static DamagePopupManager* s_pPopupManager; // ダメージポップアップマネージャーへの静的ポインタ

	int maxHp; // 最大HP
	int hp; // 現在のHP
	float invincibleTimer; // 無敵時間のタイマー
	bool isDead; // 死亡状態
	float radius; // キャラクターの半径
	float speed; // キャラクターの移動速度
};