#include "ExpGem.h"

ExpGem::ExpGem(const Vector3& spawnPosition, int expAmount)
	: position(spawnPosition)
	, expAmount(expAmount)
{
	position.y = 10.0f; //地面から少し浮かせる
}

void ExpGem::Update(const Vector3& playerPosition, float magnetRange, float pickupRange)
{
	if (isCollected) return;

	Vector3 toPlayer = playerPosition - position;
	toPlayer.y = 0.0f; // y軸方向の距離は無視
	float dist = toPlayer.Length();

	//回収判定
	if (dist <= pickupRange)
	{
		isCollected = true;
		return;
	}

	//吸い寄せ範囲に入ったか判定
	if (!isMagnetized && dist <= magnetRange)
	{
		isMagnetized = true;
		currentSpeed = initialSpeed; //初速
	}

	//吸い寄せ中の処理
	if (isMagnetized)
	{
		currentSpeed += acceleration * DELTA_TIME; //徐々に加速
		float step = min(currentSpeed * DELTA_TIME, dist);
		Vector3 dir = toPlayer.Normalize();
		position = position + dir * step; //フレーム時間を考慮
	}
}

void ExpGem::Draw() const
{
	if (isCollected) return;
	
	//経験値量によって色を変える
	unsigned int color = (expAmount >= 50) ? GetColor(50, 255, 100) : GetColor(0, 200, 255);
	float radius = (expAmount >= 50) ? 10.0f : 6.0f;
	
	VECTOR drawPos = VGet(position.x, position.y, position.z);
	DrawSphere3D(drawPos, radius, 16, color, GetColor(0, 0, 0), TRUE);
}