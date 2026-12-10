#include "CollisionManager.h"
#include "Player.h"
#include "Enemy.h"
#include "DrawBackground.h"
#include "Collision.h"

void CollisionManager::RegisterPlayer(Player* player)
{
	pPlayer = player;
}

void CollisionManager::RegisterEnemy(Enemy* enemy)
{
	if (enemy != nullptr)
	{
		enemies.push_back(enemy);
	}
}



void CollisionManager::ClearEnemies()
{
	enemies.clear();
}	

void CollisionManager::SetStageBounds(const BoxCollider& bounds)
{
	stageBounds = bounds;
}

void CollisionManager::RemoveDeadEnemies()
{
	enemies.erase(
		remove_if(enemies.begin(), enemies.end(),
			[](Enemy* enemy)
			{
				return enemy == nullptr || enemy->IsDead();
			}),
		enemies.end()
	);
}

void CollisionManager::Update()
{
	if (pPlayer == nullptr) return;

	//各オブジェクトと壁の押し戻し
	ResolveWallCollisions();

	//プレイヤーと敵の衝突判定
	CheckEnemyCollisions();

	//敵同士の重なりを解消
	ResolveEnemyOverlaps();

	//プレイヤーの弾丸の衝突判定
	CheckBulletCollisions();

	//近接攻撃の衝突判定
	CheckMeleeCollisions();

	//死んだ敵を削除
	RemoveDeadEnemies();
}

void CollisionManager::ResolveWallCollisions()
{
	//プレイヤーと壁の衝突判定
	SphereCollider& playerCol = pPlayer->GetMutableCollider();
	Collision::Contact contacts[2];
	int n = Collision::SphereInsideBox(playerCol, stageBounds, contacts);
	for (int i = 0; i < n; i++)
	{
		playerCol.center = playerCol.center + contacts[i].normal * contacts[i].depth;
	}

	//敵と壁の衝突判定
	for (Enemy* enemy : enemies)
	{
		if (enemy == nullptr || enemy->IsDead()) continue;

		Collision::Contact contacts[2];
		int n = Collision::SphereInsideBox(enemy->GetCollider(), stageBounds, contacts);
		if (n == 0) continue;

		Vector3 pos = enemy->GetCollider().center;
		PhysicsBody& phys = enemy->GetPhysics();
		Vector3 velocity = phys.GetVelocity();
		bool bounced = false;
		float impactSpeed = 0.0f;

		for (int i = 0; i < n; i++)
		{
			//位置を押し戻す
			pos = pos + contacts[i].normal * contacts[i].depth;

			//壁に向かっている時のみ反射する
			float vn = Vector3::Dot(velocity, contacts[i].normal);
			if (vn < 0.0f)
			{
				impactSpeed = max(impactSpeed, -vn);
				velocity = velocity - contacts[i].normal * ((1.0f + wallRestitution) * vn);
				bounced = true;
			}
		}
		enemy->SetPosition(pos);

		//反射時の処理
		if (bounced)
		{
			phys.SetVelocity(velocity);

			if (impactSpeed > wallDamageSpeedThreshold)
			{
				int wallDamage = static_cast<int>(impactSpeed / wallDamageSpeedUnit); // ダメージ量を速度に応じて計算
				SoundManager::Instance().PlaySEWallImpact(impactSpeed);
				if (wallDamage < 1) wallDamage = 1; // 最低でも1ダメージ
				enemy->TakeDamage(wallDamage, false, DamageType::Wall);
			}
		}
	}

	//弾と壁の衝突判定
	const auto& bullets = pPlayer->GetBullets();
	for (Bullet* bullet : bullets)
	{
		if (bullet != nullptr && !bullet->IsDead())
		{
			if(Collision::CheckSphereInsideBox(bullet->GetCollider(), stageBounds))
			{
				bullet->Kill();
			}
		}
	}
}

void CollisionManager::CheckEnemyCollisions()
{
	if (pPlayer == nullptr || pPlayer->IsDead()||pPlayer->IsInvincible()) return;
	Collision::Contact contact;
	for (Enemy* enemy : enemies)
	{
		if (enemy == nullptr || enemy->IsDead()) continue;

		if (Collision::SphereVsSphere(pPlayer->GetCollider(), enemy->GetCollider(), contact))
		{
			pPlayer->TakeDamage(enemy->GetAttackDamage(), true);
			enemy->TakeDamage(pPlayer->GetBulletDamage(), false);
			break;
		}
	}
}

void CollisionManager::CheckBulletCollisions()
{
	if (pPlayer == nullptr) return;

	//弾リストを参照
	const auto& bullets = pPlayer->GetBullets();

	Collision::Contact contact;
	for (Bullet* bullet : bullets)
	{
		if (bullet == nullptr || bullet->IsDead()) continue;
		
		for (Enemy* enemy : enemies)
		{
			if (enemy == nullptr || enemy->IsDead()) continue;
			
			if (Collision::SphereVsSphere(bullet->GetCollider(), enemy->GetCollider(), contact))
			{
				bullet->Kill();
				enemy->TakeDamage(pPlayer->GetBulletDamage(), false, DamageType::Normal);
				break;
			}
		}
	}
}

void CollisionManager::CheckMeleeCollisions()
{
	if (pPlayer == nullptr || pPlayer->IsDead() || !pPlayer->IsMeleeActive()) return;

	const Vector3 playerPos = pPlayer->GetCollider().center;
	Vector3 forward = pPlayer->GetCamDir();
	forward.y = 0.0f;
	forward = forward.Normalize();
	const float maxReach = pPlayer->GetMeleeOuterRadius();
	const float cosHalfAngle = cos(pPlayer->GetMeleeHalfAngleRad());

	const int damage = pPlayer->GetMeleeDamage();
	const int knockbackPower = pPlayer->GetMeleeKnockbackPower();
	const float lauchPowr = pPlayer->GetMeleeLaunchPower();

	for (Enemy* enemy : enemies)
	{
		if (enemy == nullptr || enemy->IsDead()) continue;

		// 近接攻撃で既にヒット済みの敵はスキップ
		if (pPlayer->HasHitEnemyInCurrentSwing(enemy)) continue;

		Vector3 blowDir;
		if (!SphereInFan(playerPos, forward, maxReach, cosHalfAngle, enemy->GetCollider(), blowDir)) continue;

		//ヒット時の処理
		pPlayer->RegisterHitEnemy(enemy);
		SoundManager::Instance().PlaySEMeleeHit();
		enemy->SetChainCount(1);
		enemy->TakeDamage(damage, false, DamageType::Melee);
		PhysicsBody& phys = enemy->GetPhysics();
		float mass = phys.GetMass();

		float launchSpeed = knockbackPower / (1.0f + massResistance * (mass - 1.0f));
		launchSpeed = max(launchSpeed, minLaunchSpeed);

		Vector3 impulse = blowDir * (launchSpeed * mass);
		impulse.y = 0.0f; // y方向の吹き飛ばしは無効化
		enemy->GetPhysics().AddImpulse(impulse);
	}
}

void CollisionManager::ResolveEnemyOverlaps()
{
	const size_t enemyCount = enemies.size();
	if (enemyCount < 2) return; // 敵が2体未満の場合は重なり解消の必要なし

	Collision::Contact contact;

	for (size_t i = 0; i < enemyCount; i++)
	{
		Enemy* a = enemies[i];
		if (a == nullptr || a->IsDead()) continue;

		for (size_t j = i + 1; j < enemies.size(); j++)
		{
			Enemy* b = enemies[j];
			if (b == nullptr || b->IsDead()) continue;

			//敵同士の衝突判定
			if (!Collision::SphereVsSphere(a->GetCollider(), b->GetCollider(), contact)) continue;

			//めり込みの解消
			ApplyPositionCorrection(*a, *b, contact);

			//吹き飛ばしの連鎖
			PhysicsBody& physA = a->GetPhysics();
			PhysicsBody& physB = b->GetPhysics();

			bool isKnockbackA = physA.IsKnockbackState(knockbackSpeedThreshold);
			bool isKnockbackB = physB.IsKnockbackState(knockbackSpeedThreshold);

			if (isKnockbackA || isKnockbackB)
			{
				float impactSpeed = ResolveVelocity(*a, *b, contact);
				if (impactSpeed > 0.0f) ApplyChainDamage(*a, *b, isKnockbackA, isKnockbackB, impactSpeed);
			}
		}
	}
}

void CollisionManager::ApplyPositionCorrection(Enemy& a, Enemy& b, const Collision::Contact& c)
{
	PhysicsBody& physA = a.GetPhysics();
	PhysicsBody& physB = b.GetPhysics();
	float invMassA = physA.GetInverseMass();
	float invMassB = physB.GetInverseMass();
	float invMassSum = invMassA + invMassB;

	if (invMassSum > 0.0f)
	{
		Vector3 correction = c.normal * (c.depth / invMassSum);
		a.SetPosition(a.GetCollider().center - correction * invMassA);
		b.SetPosition(b.GetCollider().center + correction * invMassB);
	}
}

float CollisionManager::ResolveVelocity(Enemy& a, Enemy& b, const Collision::Contact& c)
{
	PhysicsBody& physA = a.GetPhysics();
	PhysicsBody& physB = b.GetPhysics();

	Vector3 velA = physA.GetVelocity();
	Vector3 velB = physB.GetVelocity();
	Vector3 relativeVel = velB - velA;
	float velAlongNormal = Vector3::Dot(relativeVel, c.normal); //法線方向の成分を求める
	if (velAlongNormal >= 0.0f) return 0;

	float e = max(physA.GetRestitution(), physB.GetRestitution());
	float invMassA = physA.GetInverseMass();
	float invMassB = physB.GetInverseMass();
	float invMassSum = invMassA + invMassB;
	float j = -(1.0f + e) * velAlongNormal / invMassSum; //衝突インパルスの大きさ
	Vector3 impulse = c.normal * j; //衝突インパルスのベクトル
	physA.AddImpulse(impulse * -1.0f);
	physB.AddImpulse(impulse);
	return abs(velAlongNormal);
}

void CollisionManager::ApplyChainDamage(Enemy& a, Enemy& b, bool knockA, bool knockB, float impactSpeed)
{
	if (impactSpeed < knockbackSpeedThreshold) return;

	//連鎖数の設定
	int nextChain = 1;
	if (knockA && !knockB)
	{
		nextChain = a.GetChainCount() + 1;
		b.SetChainCount(nextChain);
	}
	else if (!knockA && knockB)
	{
		nextChain = b.GetChainCount() + 1;
		a.SetChainCount(nextChain);
	}
	else
	{
		nextChain = max(a.GetChainCount(), b.GetChainCount()) + 1;
		a.SetChainCount(nextChain);
		b.SetChainCount(nextChain);
	}

	SoundManager::Instance().PlaySEChainHit(nextChain);

	//連鎖ダメージの計算
	int chainDamage = static_cast<int>(impactSpeed / chainDamageSpeedUnit);
	if (chainDamage < 1) chainDamage = 1;

	if (knockA)
	{
		int bonusDamage = static_cast<int>((chainDamage + a.GetPhysics().GetMass()) * nextChain);
		b.TakeDamage(max(1,bonusDamage), false, DamageType::Chain);
	}

	if (knockB)
	{
		int bonusDamage = static_cast<int>((chainDamage + b.GetPhysics().GetMass()) * nextChain);
		a.TakeDamage(max(1, bonusDamage), false, DamageType::Chain);
	}
}

bool CollisionManager::SphereInFan(const Vector3& origin, const Vector3& forward, float reach, float cosHalfAngle, const SphereCollider& target, Vector3& outDir)
{
	//目標へのベクトル
	Vector3 toTarget = target.center - origin;
	toTarget.y = 0.0f;

	float distSq = toTarget.LengthSq();
	float targetRadius = target.radius;

	if (distSq > (reach + targetRadius) * (reach + targetRadius)) return false;

	if (distSq < 0.0001f) 
	{
		outDir = forward;
		return true;
	}
	Vector3 dirToTarget = toTarget.Normalize();
	float dot = Vector3::Dot(forward, dirToTarget);
	if (dot >= cosHalfAngle)
	{
		outDir = dirToTarget;
		return true;
	}
	return false;
}