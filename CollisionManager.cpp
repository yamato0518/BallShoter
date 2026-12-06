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
	Collision::ResolveSphereBox(pPlayer->GetMutableCollider(), stageBounds);

	//敵と壁の衝突判定
	for (Enemy* enemy : enemies)
	{
		if (enemy == nullptr || enemy->IsDead()) continue;

		//押し戻し前の座標を記録
		Vector3 prevPos = enemy->GetCollider().center;

		//壁の内側へ押し戻す
		Collision::ResolveSphereBox(enemy->GetMutableCollider(), stageBounds);

		//押し戻し後の座標を取得
		Vector3 newPos = enemy->GetCollider().center;

		PhysicsBody& phys = enemy->GetPhysics();
		Vector3 velocity = phys.GetVelocity();
		bool bounced = false;
		float impactSpeed = 0.0f;

		//X軸方向の衝突判定
		if (abs(newPos.x - prevPos.x) > 0.001f)
		{
			impactSpeed = max(impactSpeed, abs(velocity.x));
			velocity.x = -velocity.x * wallRestitution;
			bounced = true;
		}

		//Z軸方向の衝突判定
		if(abs(newPos.z - prevPos.z) > 0.001f)
		{
			impactSpeed = max(impactSpeed, abs(velocity.z));
			velocity.z = -velocity.z * wallRestitution;
			bounced = true;
		}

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
	const Vector3 forward = pPlayer->GetCamDir();
	const float maxReach = pPlayer->GetMeleeOuterRadius();
	const float casHalfAngle = cos(pPlayer->GetMeleeHalfAngleRad());

	const int damage = pPlayer->GetMeleeDamage();
	const int knockbackPower = pPlayer->GetMeleeKnockbackPower();
	const float lauchPowr = pPlayer->GetMeleeLaunchPower();

	for (Enemy* enemy : enemies)
	{
		if (enemy == nullptr || enemy->IsDead()) continue;

		// 近接攻撃で既にヒット済みの敵はスキップ
		if (pPlayer->HasHitEnemyInCurrentSwing(enemy)) continue;

		//プレイヤーから敵への水平ベクトル
		Vector3 toEnemy = enemy->GetCollider().center - playerPos;
		toEnemy.y = 0.0f; // y軸方向の影響を無視

		float distance = toEnemy.Length();
		float enemyRadius = enemy->GetCollider().radius;

		//扇のリーチ以内か判定
		if (distance > maxReach + enemyRadius) continue;

		//扇の角度内か判定
		bool isHit = false;
		Vector3 blowDir = forward;

		if (distance <= 0.001f)
		{
			isHit = true;
		}
		else
		{
			Vector3 dirToEnemy = toEnemy.Normalize();
			float dot = forward.x * dirToEnemy.x +  forward.z * dirToEnemy.z;

			if(dot >= casHalfAngle)
			{
				isHit = true;
				blowDir = dirToEnemy;
			}
		}

		//ヒット時の処理
		if (isHit)
		{
			pPlayer->RegisterHitEnemy(enemy);
			SoundManager::Instance().PlaySEMeleeHit();
			enemy->SetChainCount(1);
			enemy->TakeDamage(damage, false, DamageType::Melee);
			Vector3 impulse = (blowDir * knockbackPower) + Vector3(0.0f, lauchPowr, 0.0f);
			impulse.y = 0.0f; // y方向の吹き飛ばしは無効化
			enemy->GetPhysics().AddImpulse(impulse);
		}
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

			Vector3 posA = a->GetCollider().center;
			Vector3 posB = b->GetCollider().center;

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
				Vector3 velA = physA.GetVelocity();
				Vector3 velB = physB.GetVelocity();

				Vector3 relativeVel = velB - velA;

				float velAlongNormal = relativeVel.x * contact.normal.x + relativeVel.y * contact.normal.y + relativeVel.z * contact.normal.z;

				if (velAlongNormal < 0.0f)
				{
					//衝突時の反射
					ResolveVelocity(*a, *b, contact);

					//連鎖ダメージの適用
					ApplyChainDamage(*a, *b, isKnockbackA, isKnockbackB, abs(velAlongNormal));
				}
			}
		}
	}
}

void CollisionManager::ApplyPositionCorrection(Enemy& a, Enemy& b, const Collision::Contact& c)
{
	PhysicsBody& physA = a.GetPhysics();
	PhysicsBody& physB = b.GetPhysics();

	float massA = physA.GetMass();
	float massB = physB.GetMass();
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
		int bonusDamage = static_cast<int>(chainDamage * a.GetPhysics().GetMass() * nextChain);
		b.TakeDamage(max(1,bonusDamage), false, DamageType::Chain);
	}

	if (knockB)
	{
		int bonusDamage = static_cast<int>(chainDamage * b.GetPhysics().GetMass() * nextChain);
		a.TakeDamage(max(1, bonusDamage), false, DamageType::Chain);
	}
}