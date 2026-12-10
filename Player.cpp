#include "Player.h"

Player::Player() : Character()
{
	collider = { {0.0f, 20.0f, 0.0f }, 20.f}; // 初期位置を原点に設定
	speed = 300.0f; // 移動速度
	radius = 20.0f; // プレイヤーの半径
	maxHp = 100; // プレイヤーの体力
	hp = maxHp; // 現在の体力を最大体力に設定
	velocity = { 0.0f, 0.0f, 0.0f }; // 初期速度をゼロに設定
	color = GetColor(0, 255, 0); // プレイヤーの色を赤に設定
	level = 1; // 初期レベルを1に設定
	currentExp = 0; // 現在の経験値を0に設定
	nextLevelExp = 30; // 次のレベルに必要な経験値を30に設定
	magnetRange = 110.0f; // プレイヤーの吸い寄せ範囲を100に設定
	bulletDamage = 1; // 弾丸の攻撃力を1に設定
	
	//近接攻撃のパラメータを初期化
	meleeCooldown = 0.5f; // 近接攻撃のクールダウン時間
	meleeCooldownTimer = 0.0f; // 近接攻撃のクールダウンタイマー
	meleeActiveDuration = 0.1f; // 近接攻撃の有効時間
	meleeActiveTimer = 0.0f; // 近接攻撃の有効タイマー
	meleeRadius = 85.0f; // 近接攻撃の半径
	meleeForwardOffset = 60.0f; // 近接攻撃の前方向オフセット
	meleeDamage = 0; // 近接攻撃のダメージ
	meleeKnockbackPower = 650.0f; // 近接攻撃のノックバック力
	meleeLaunchPower = 320.0f; // 近接攻撃の発射力
	jumpPower = 360.0f; // ジャンプ力
	prevJumpInput = false; // 前回のジャンプ入力状態

	physics.SetGravityScale(0.55f); // 重力のスケールを設定
	physics.SetRestitution(0.0f); // 反発係数を設定

	prevMeleeInput = false; // 前回の近接攻撃入力状態
	forwardDir = { 0.0f, 0.0f, 1.0f }; // 初期の前方向ベクトルを設定
}

void Player::Initialize()
{
	collider.center = { 0.0f, 20.0f, 0.0f }; // 初期位置を原点に設定
	physics.SetVelocity({ 0.0f, 0.0f, 0.0f }); // 初期速度をゼロに設定
	hp = maxHp; // 現在の体力を最大体力に設定
	isDead = false; // 死亡状態をリセット
	invincibleTimer = 0.0f; // 無敵時間のタイマーをリセット
	blinkTimer = 0; // 点滅タイマーをリセット
	level = 1; // レベルを1にリセット
	currentExp = 0; // 現在の経験値をリセット
	nextLevelExp = 30;  // 次のレベルに必要な経験値をリセット
	magnetRange = 110.0f; // プレイヤーの吸い寄せ範囲をリセット
	meleeCooldownTimer = 0.0f; // 近接攻撃のクールダウンタイマーをリセット
	meleeActiveTimer = 0.0f; // 近接攻撃の有効タイマーをリセット
	prevJumpInput = false; // 前回のジャンプ入力状態をリセット
	prevMeleeInput = false; // 前回の近接攻撃入力状態をリセット
	meleeHitEnemies.clear(); // 近接攻撃でヒットした敵のリストをクリア
}

void Player::Update(const Vector3& camForward, const Vector3& camRight)
{
	
	UpdateInvincible(DELTA_TIME); // 無敵時間の更新（1フレーム分）
	camDir = camForward; // カメラの方向を更新

	// 無敵状態の点滅処理
	if(IsInvincible())
	{
		blinkTimer++;
	}
	else
	{
		blinkTimer = 0;
	}

	Move(camForward, camRight); // プレイヤーの移動処理

	//UpdateFire(camDir); // 弾丸の発射状態を更新
	UpdateMelee();

	//UpdateBullets(); // 弾丸の更新

	physics.Update(collider.center, collider.radius); // 物理演算の更新
	
}

void Player::Draw()
{
	if (isDead) return;

	if (IsInvincible())
	{
		if ((blinkTimer / 4) % 2 != 0)
		{
			return; // 無敵状態で点滅中は描画しない
		}
	}

	VECTOR drawPos = VGet(collider.center.x, collider.center.y, collider.center.z);

	DrawSphere3D(drawPos, radius, 16, color, GetColor(255, 255, 255), TRUE); // プレイヤーを球体で描画

	for(Bullet* bullet : bullets)
	{
		bullet->Draw(); // 弾丸を描画
	}

	DrawMeleeEffect(); // 近接攻撃のエフェクトを描画
	DrawGroundShadow(collider.center, radius); // プレイヤーの影を描画
}

void Player::Move(const Vector3& camForward, const Vector3& camRight)
{
	Vector3 moveDir = { 0.0f, 0.0f, 0.0f }; // 移動方向の初期化

	if (CheckHitKey(KEY_INPUT_UP) || CheckHitKey(KEY_INPUT_W)) moveDir = moveDir + camForward; // 上キーで前進
	if (CheckHitKey(KEY_INPUT_DOWN) || CheckHitKey(KEY_INPUT_S)) moveDir = moveDir - camForward; // 下キーで後退
	if (CheckHitKey(KEY_INPUT_RIGHT) || CheckHitKey(KEY_INPUT_D)) moveDir = moveDir + camRight; // 右キーで右移動
	if (CheckHitKey(KEY_INPUT_LEFT) || CheckHitKey(KEY_INPUT_A)) moveDir = moveDir - camRight; // 左キーで左移動
	moveDir.y = 0.0f; // Y軸方向の移動を無効化

	bool jumpInput = CheckHitKey(KEY_INPUT_SPACE) != 0; // ジャンプ入力の判定
	if (jumpInput && !prevJumpInput && physics.IsGrounded())
	{
		physics.AddImpulse(Vector3{ 0.0f, jumpPower, 0.0f }); // ジャンプ力を加える
	}
	prevJumpInput = jumpInput; // 前回のジャンプ入力状態を更新

	if (moveDir.Length() > 0.0f)
	{
		forwardDir = moveDir.Normalize(); // 移動方向に向く
		collider.center = collider.center + forwardDir * speed * DELTA_TIME; // 位置を更新
	}
}

void Player::Shoot(const Vector3& camForward)
{
	Vector3 spawnPos = collider.center + camForward * (radius + 10.f);
	spawnPos.y = 20.0f; // 弾丸のY座標を固定
	bullets.push_back(new Bullet(spawnPos, camForward, 5.f)); // 弾丸を生成してリストに追加
}

void Player::CleanupBullets()
{
	bullets.erase(
		remove_if(bullets.begin(), bullets.end(),
			[](Bullet* bullet)
			{
				if (bullet->IsDead())
				{
					delete bullet;
					return true;
				}
				return false;
			}),
		bullets.end()
	);
}

bool Player::AddExp(int amount)
{
	currentExp += amount; // 経験値を加算

	// レベルアップ判定
	if (currentExp >= nextLevelExp)
	{
		currentExp -= nextLevelExp;
		level++; // レベルを上げる

		nextLevelExp = static_cast<int>(nextLevelExp * 1.5f); // 次のレベルに必要な経験値を増加
		return true;	
	}
	return false;
}

void Player::ApplySkill(const SkillData& skill)
{
	switch (skill.type)
	{
	case SkillType::FireRateUp:
		shootCooldown *= skill.value; // 攻撃速度アップ
		if (shootCooldown < 0.05f) shootCooldown = 0.05f; // 最小値を設定
		break;
		
	case SkillType::DamageUp:
		bulletDamage += static_cast<int>(skill.value); // ダメージアップ
		break;

	case SkillType::MoveSpeedUp:
		speed += skill.value; // 移動速度アップ
		break;

	case SkillType::MagnetRangeUp:
		magnetRange += skill.value; // 磁力範囲アップ
		break;

	case SkillType::HealHp:
		hp += static_cast<int>(skill.value); // 体力回復
		if (hp > maxHp) hp = maxHp; // 最大体力を超えないようにする
		break;
	case SkillType::MeleeRadiusUp:
		meleeRadius += skill.value; // 近接攻撃範囲アップ
		break;
	case SkillType::MeleeKnockbackUp:
		meleeKnockbackPower += skill.value; // 近接攻撃ノックバックアップ
		break;
	}
}

void Player::UpdateBullets()
{
	for (Bullet* bullet : bullets)
	{
		bullet->Update(DELTA_TIME); // 弾丸の更新
	}
	bullets.erase(
		remove_if(bullets.begin(), bullets.end(),
			[](Bullet* bullet)
			{
				if (bullet->IsDead())
				{
					delete bullet;
					return true;
				}
				return false;
			}),
		bullets.end()
	);
}

Vector3 Player::GetMeleeCenter() const
{
	return collider.center + (camDir * meleeForwardOffset); // 近接攻撃の中心位置を計算して返す
}

bool Player::HasHitEnemyInCurrentSwing(const Enemy* enemy) const
{
	return find(meleeHitEnemies.begin(), meleeHitEnemies.end(), enemy) != meleeHitEnemies.end(); // 近接攻撃でヒット済みかを判定
}

void Player::RegisterHitEnemy(const Enemy* enemy)
{
	meleeHitEnemies.push_back(enemy);
}

void Player::UpdateFire(const Vector3& camForward)
{
	if (shootCooldown > 0.0f)
	{
		shootCooldown -= DELTA_TIME; // クールダウンタイマーを減少
	}

	if ((GetMouseInput() & MOUSE_INPUT_LEFT) && shootCooldown <= 0.0f)
	{
		Shoot(camForward);
		shootCooldown = 1.0f; // 弾丸の発射間隔を設定
	}
}

void Player::UpdateMelee()
{
	// 近接攻撃のクールダウンタイマーを更新
	if (meleeCooldownTimer > 0.0f)
	{
		meleeCooldownTimer -= DELTA_TIME;
	}
	if(meleeActiveTimer > 0.0f)
	{
		meleeActiveTimer -=DELTA_TIME;
	}

	// 近接攻撃の入力判定
	bool meleeInput = ((GetMouseInput() & MOUSE_INPUT_RIGHT) != 0 || CheckHitKey(KEY_INPUT_LSHIFT) != 0 || CheckHitKey(KEY_INPUT_E));

	// 近接攻撃のクールダウンが終了している場合、入力があれば攻撃を開始
	if (meleeInput && !prevMeleeInput && meleeCooldownTimer <= 0.0f)
	{
		meleeActiveTimer = meleeActiveDuration; // 近接攻撃の有効時間を設定
		meleeCooldownTimer = meleeCooldown; // クールダウンタイマーをリセット
		meleeHitEnemies.clear(); // ヒット済みの敵リストをクリア
	
		SoundManager::Instance().PlaySESwing();
	}

	prevMeleeInput = meleeInput; // 前回の入力状態を更新
}

void Player::DrawMeleeEffect()
{
	if (!IsMeleeActive()) return; // 近接攻撃が有効でない場合は描画しない

	float t = 1.0f - (meleeActiveTimer / meleeActiveDuration); // 近接攻撃の進行度を計算
	if (t < 0.0f) t = 0.0f;
	if (t > 1.0f) t = 1.0f;

	//扇形のパラメータ
	const float totalAngle = 120.0f * (3.14159265f / 180.0f); // 120度をラジアンに変換
	const float currentAngle = totalAngle * (0.25f + 0.75f * t); // 進行度に応じて角度を変化させる
	const float innerRadius = radius + 5.0f; // 内側の半径
	const float outerRadius = meleeForwardOffset + meleeRadius; // 外側の半径
	const float slashHeight = collider.center.y; // 扇形の高さ（Y座標）

	float baseYaw = atan2f(camDir.x, camDir.z); // プレイヤーの前方向の角度を計算

	float startYaw = baseYaw - (totalAngle * 0.5f); // 扇形の開始角度
	float endYaw = startYaw + currentAngle; // 扇形の終了角度

	const int segments = 16; // 扇形の分割数
	vector<VERTEX3D> vertices; // 頂点リスト
	vertices.reserve(segments * 6); // 頂点数を予約

	//減衰フェード
	int alpha = static_cast<int>(200 * (1.0f - t * 0.6f)); // 進行度に応じてアルファ値を変化させる
	COLOR_U8 tipColor = GetColorU8(255, 240, 120, alpha); // 扇形の先端の色
	COLOR_U8 rootColor = GetColorU8(255, 80, 30, alpha / 3); // 扇形の根元の色
	VECTOR normal = VGet(0.0f, 1.0f, 0.0f); // 法線ベクトル

	auto makeVertex = [&](float yaw, float radius, const COLOR_U8 col) -> VERTEX3D {
		VERTEX3D v{};
		v.pos = VGet(
			collider.center.x + sin(yaw) * radius,
			slashHeight,
			collider.center.z + cos(yaw) * radius
		);
		v.norm = normal;
		v.dif = col;
		v.spc = GetColorU8(0, 0, 0, 0);
		return v;
	};

	for (int i = 0; i < segments; i++)
	{
		float r0 = static_cast<float>(i) / segments;
		float r1 = static_cast<float>(i + 1) / segments;

		float yaw0 = startYaw + (endYaw - startYaw) * r0;
		float yaw1 = startYaw + (endYaw - startYaw) * r1;

		//扇の１セグメントの頂点
		VERTEX3D in0 = makeVertex(yaw0, innerRadius, rootColor);
		VERTEX3D out0 = makeVertex(yaw0, outerRadius, tipColor);
		VERTEX3D in1 = makeVertex(yaw1, innerRadius, rootColor);
		VERTEX3D out1 = makeVertex(yaw1, outerRadius, tipColor);

		//三角形１
		vertices.push_back(in0);
		vertices.push_back(out0);
		vertices.push_back(in1);

		//三角形２
		vertices.push_back(out0);
		vertices.push_back(out1);
		vertices.push_back(in1);

	}

	SetUseLighting(FALSE);
	SetUseBackCulling(FALSE);
	SetDrawBlendMode(DX_BLENDMODE_ADD, alpha);

	DrawPolygon3D(vertices.data(), segments * 2, DX_NONE_GRAPH, TRUE);

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	SetUseBackCulling(TRUE);
	SetUseLighting(TRUE);
}