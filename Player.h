#pragma once
#include "Character.h"
#include "Camera.h"
#include "Bullet.h"
#include "SkillData.h"
#include "Enemy.h"

class Player : public Character
{
public:
	Player();
 	virtual ~Player()  = default;

	void Initialize(); // プレイヤーの初期化	
	void Update(const Vector3& camForward, const Vector3& camRight); // プレイヤーの状態を更新
	void Update() override {}; // 純粋仮想関数のオーバーライド
	void Draw() override; // プレイヤーを描画する関数
	void Move(const Vector3& camForward, const Vector3& camRight); // プレイヤーの移動を処理する関数
	void Shoot(const Vector3& camForward); // 弾丸を発射する関数
	void CleanupBullets(); // 弾丸のリストを整理する関数
	bool AddExp(int amount); // 経験値を追加する関数
	void ApplySkill(const SkillData& skill); // スキルの効果を適用する関数

	// ゲッター関数
	float GetRaius() const { return radius; } // プレイヤーの半径を取得する関数
	vector<Bullet*>& GetBullets() { return bullets; } // プレイヤーの弾丸リストを取得する関数
	int GetLevel() const { return level; }; // プレイヤーのレベルを取得する関数
	int GetCurrentExp() const { return currentExp; }; // プレイヤーの現在の経験値を取得する関数
	int GetNextLevelExp() const { return nextLevelExp; }; // 次のレベルに必要な経験値を取得する関数
	float GetMagnetRange() const { return magnetRange; }; // プレイヤーの吸い寄せ範囲を取得する関数
	int GetBulletDamage() const { return bulletDamage; }; // プレイヤーの弾丸の攻撃力を取得する関数
	bool IsMeleeActive() const { return meleeActiveTimer > 0.0f; }; // 近接攻撃が有効かどうかを取得する関数
	Vector3 GetMeleeCenter() const; // 近接攻撃の中心位置を取得する関数
	float GetMeleeRadius() const { return meleeRadius; }; // 近接攻撃の半径を取得する関数
	int GetMeleeDamage() const { return meleeDamage; }; // 近接攻撃のダメージを取得する関数
	float GetMeleeKnockbackPower() const { return meleeKnockbackPower; }; // 近接攻撃のノックバック力を取得する関数
	float GetMeleeLaunchPower() const { return meleeLaunchPower; }; // 近接攻撃の発射力を取得する関数
	float GetMeleeOuterRadius() const { return meleeForwardOffset + meleeRadius; }; // 近接攻撃の外側半径を取得する関数
	float GetMeleeHalfAngleRad() const { return 60.0f * (3.14159265f / 180.0f); }; // 近接攻撃の半角をラジアンで取得する関数
	const Vector3& GetForwardDir() const { return forwardDir; }; // プレイヤーの前方向ベクトルを取得する関数
	const Vector3& GetCamDir() const { return camDir; }; // カメラの方向ベクトルを取得する関数

	//近接攻撃でヒット済みの敵を記録
	bool HasHitEnemyInCurrentSwing(const Enemy* enemy) const;
	void RegisterHitEnemy(const Enemy* enemy);

private:
	void UpdateFire(const Vector3& camForward); // 弾丸の発射状態を更新する関数
	void UpdateBullets(); // 弾丸の状態を更新する関数
	void UpdateMelee(); // 近接攻撃の状態を更新する関数
	void DrawMeleeEffect(); // 近接攻撃のエフェクトを描画する関数

private:
	unsigned int color; // プレイヤーの色
	int blinkTimer; // 点滅タイマー

	// プレイヤーステータス
	int level; // プレイヤーのレベル
	int currentExp; // 現在の経験値
	int nextLevelExp; // 次のレベルに必要な経験値
	float magnetRange; // プレイヤーの吸い寄せ範囲

	//　プレイヤーの弾丸パラメータ
	Vector3 forwardDir; // 前方向ベクトル
	Vector3 camDir; // カメラの方向ベクトル
	vector<Bullet*> bullets; // プレイヤーの弾丸リスト
	float shootCooldown; // 弾丸の発射間隔
	int bulletDamage; // 弾丸の攻撃力
	
	// 近接攻撃パラメータ
	float meleeCooldown; // 近接攻撃のクールダウン時間
	float meleeCooldownTimer; // 近接攻撃のクールダウンタイマー
	float meleeActiveDuration; // 近接攻撃の有効時間
	float meleeActiveTimer; // 近接攻撃の有効タイマー
	float meleeRadius; // 近接攻撃の半径
	float meleeForwardOffset; // 近接攻撃の前方向オフセット
	int meleeDamage; // 近接攻撃のダメージ
	float meleeKnockbackPower; // 近接攻撃のノックバック力
	float meleeLaunchPower; // 近接攻撃の発射力

	//ジャンプパラメータ
	float jumpPower; // ジャンプ力
	bool prevJumpInput; // 前回のジャンプ入力状態
	
	bool prevMeleeInput; // 前回の近接攻撃入力状態
	vector<const Enemy*> meleeHitEnemies; // 近接攻撃でヒットした敵のリスト
};