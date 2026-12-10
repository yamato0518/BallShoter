#include "Enemy.h"

Enemy::Enemy(const EnemyData& data, float hpMultiplier, float speedMultiplier)
	: Character()
	, enemyId(data.id)
	, attackDamage(data.attackDamage)
	, expValue(data.expValue)
{
	collider.radius = data.radius;

	maxHp = static_cast<int>(round(data.baseHp * hpMultiplier));
	if (maxHp < 1) maxHp = 1; //最低HPは1
	hp = maxHp;

	speed = data.baseSpeed * speedMultiplier;
    physics.SetMass(data.mass);

	bodyColor = GetColor(data.colorR, data.colorG, data.colorB);

	velocity = { 0.0f, 0.0f, 0.0f };
	chainCount = 0;
}


void Enemy::Update(const Vector3& targetPosition)
{
	if (isDead) return;

	if (!physics.IsKnockbackState())
	{ 
		//ターゲットへの方向を計算
		Vector3 toTarget = targetPosition - collider.center;
		toTarget.y = 0.0f; //y軸方向の移動は無視

		float distance = toTarget.Length();

		if (distance > 0.005f)
		{
			//正規化して速度を計算
			Vector3 direction = toTarget.Normalize();
			velocity = direction * speed;
			collider.center = collider.center + velocity * DELTA_TIME;

		}
		else
		{
			velocity = { 0.0f, 0.0f, 0.0f };
		}
	}
	else
	{
		velocity = { 0.0f, 0.0f, 0.0f }; //吹き飛ばされている間は自動追尾しない
	}

	physics.Update(collider.center, collider.radius); 
	UpdateTrail();
}

void Enemy::Draw()
{
	
	if (isDead) return;
	VECTOR drawPos = VGet(collider.center.x, collider.center.y, collider.center.z);
	DrawSphere3D(drawPos, collider.radius, 16, bodyColor, GetColor(255, 255, 255), TRUE);
	DrawGroundShadow(collider.center, collider.radius);
	DrawTrail();
}

void Enemy::SetChainCount(int count)
{
	chainCount = count;
}

void Enemy::ResetChainCount()
{
	chainCount = 0;
}

void Enemy::UpdateTrail()
{
	if (physics.IsKnockbackState(150.0f))
	{
		trailPositions.push_front(collider.center);
		if (trailPositions.size() > 100)
		{
			trailPositions.pop_back();
		}
	}
	else if(!trailPositions.empty())
	{
		trailPositions.pop_back();
	}
}

void Enemy::DrawTrail() const
{
    if (trailPositions.size() < 2) return;

    // 現在のカメラ位置を取得して視線方向を計算する
    VECTOR camPosDx = GetCameraPosition();
    Vector3 camPos = { camPosDx.x, camPosDx.y, camPosDx.z };

    const int baseR = (chainCount >= 2) ? 255 : 100;
    const int baseG = (chainCount >= 2) ? 160 : 220;
    const int baseB = (chainCount >= 2) ? 30 : 255;

    std::vector<VERTEX3D> vertices;
    vertices.reserve((trailPositions.size() - 1) * 6);

    std::vector<VECTOR> leftPoints;
    std::vector<VECTOR> rightPoints;
    std::vector<COLOR_U8> colors;

    for (size_t i = 0; i < trailPositions.size(); i++)
    {
        float ratio = 1.0f - (static_cast<float>(i) / trailPositions.size());

        // 進行方向ベクトル
        Vector3 dir;
        if (i == 0)
        {
            dir = trailPositions[0] - trailPositions[1];
        }
        else
        {
            dir = trailPositions[i - 1] - trailPositions[i];
        }

        Vector3 toCam = camPos - trailPositions[i];
        Vector3 side = {
            dir.y * toCam.z - dir.z * toCam.y,
            dir.z * toCam.x - dir.x * toCam.z,
            dir.x * toCam.y - dir.y * toCam.x
        };

        if (side.Length() > 0.001f)
        {
            side = side.Normalize();
        }
        else
        {
            side = { 1.0f, 0.0f, 0.0f };
        }

        float halfWidth = (radius * 1.0f) * ratio;

        Vector3 leftPos = trailPositions[i] - side * halfWidth;
        Vector3 rightPos = trailPositions[i] + side * halfWidth;

        leftPoints.push_back(VGet(leftPos.x, leftPos.y, leftPos.z));
        rightPoints.push_back(VGet(rightPos.x, rightPos.y, rightPos.z));

        int alpha = static_cast<int>(230 * ratio);
        colors.push_back(GetColorU8(baseR, baseG, baseB, alpha));
    }

    const VECTOR normal = VGet(0.0f, 1.0f, 0.0f);

    for (size_t i = 0; i < trailPositions.size() - 1; i++)
    {
        VERTEX3D v0{ leftPoints[i],      normal, colors[i],     GetColorU8(0, 0, 0, 0), 0.0f, 0.0f, 0.0f, 0.0f };
        VERTEX3D v1{ rightPoints[i],     normal, colors[i],     GetColorU8(0, 0, 0, 0), 0.0f, 0.0f, 0.0f, 0.0f };
        VERTEX3D v2{ leftPoints[i + 1],  normal, colors[i + 1], GetColorU8(0, 0, 0, 0), 0.0f, 0.0f, 0.0f, 0.0f };
        VERTEX3D v3{ rightPoints[i + 1], normal, colors[i + 1], GetColorU8(0, 0, 0, 0), 0.0f, 0.0f, 0.0f, 0.0f };

        vertices.push_back(v0);
        vertices.push_back(v1);
        vertices.push_back(v2);

        vertices.push_back(v1);
        vertices.push_back(v3);
        vertices.push_back(v2);
    }

    DxLib::SetUseLighting(FALSE);
    DxLib::SetUseBackCulling(FALSE);
    DxLib::SetDrawBlendMode(DX_BLENDMODE_ADD, 255);

    DxLib::DrawPolygon3D(vertices.data(), static_cast<int>(vertices.size() / 3), DX_NONE_GRAPH, TRUE);

    DxLib::SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    DxLib::SetUseBackCulling(TRUE);
    DxLib::SetUseLighting(TRUE);
}