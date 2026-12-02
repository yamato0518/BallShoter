#pragma once

class Bullet
{
public:
	Bullet(const Vector3& startPosition, const Vector3& direction, float speed );
	~Bullet() = default;

	void Update(float deltaTime);
	void Draw() const;

	const SphereCollider& GetCollider() const { return collider; }

	const Vector3& GetPosition() const { return collider.center ;}
	float GetRadius() const { return collider.radius; }
	bool IsDead() const { return isDead; }
	void Kill();

private:
	SphereCollider collider;
	Vector3 position;
	Vector3 velocity;
	float radius;
	float lifeTimer;
	bool isDead;
};