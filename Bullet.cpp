#include "Bullet.h"

Bullet::Bullet(const Vector3& startPosition, const Vector3& direction, float speed)
	: collider{startPosition, 6.0f},
	radius(5.0f),
	lifeTimer(3.0f),
	isDead(false)
{
	Vector3 dir = direction.Normalize();
	velocity = dir * speed;
}

void Bullet::Update(float deltaTime)
{
	if (isDead) return;

	collider.center = collider.center + velocity;

	lifeTimer -= deltaTime;
	if(lifeTimer <= 0.0f)
	{
		isDead = true;
	}
}

void Bullet::Draw() const
{
	if (isDead) return;

	VECTOR drawPos = VGet(collider.center.x, collider.center.y, collider.center.z);
	DrawSphere3D(drawPos, radius, 16, GetColor(255, 220, 0), GetColor(255, 255, 255), TRUE);
}



void Bullet::Kill()
{
	isDead = true;
}