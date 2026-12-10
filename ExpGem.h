#pragma once

class ExpGem
{
public:
	ExpGem(const Vector3& spawnPosition, int expAmount);

	//プレイヤーの位置、回収範囲を受け取って更新
	void Update(const Vector3& playerPosition, float magnetRange, float pickupRange);
	void Draw() const;

	bool IsCollected() const { return isCollected; }
	int GetExpAmount() const { return expAmount; }

private:
	Vector3 position{}; // 現在の位置
	int expAmount = 0; // 経験値の量
	bool isCollected = false; // 回収されたかどうか

	//吸い寄せ演出用変数
	bool isMagnetized = false; // プレイヤーに吸い寄せられているか
	float currentSpeed = 0.0f; // 現在の移動速度（徐々に加速）
	float initialSpeed = 10.0f; // 初速
	float acceleration = 2.0f; //加速度
};