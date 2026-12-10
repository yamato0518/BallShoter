#include "PhysicsBody.h"

void PhysicsBody::AddImpulse(const Vector3& impulse)
{
	velocity = velocity + impulse / mass;
	if (velocity.y > 0.0f)
	{
		isGrounded = false;
	}
}

void PhysicsBody::Update(Vector3& position, float groundY)
{
	if (!isGrounded) //重力の適用
	{
		velocity.y = velocity.y - abs(gravity) * gravityScale * DELTA_TIME;
	}

	//摩擦計算
	float currentDrag = isGrounded ? drag : airDrag;
	velocity.x *= currentDrag;
	velocity.z *= currentDrag;

	//小さい速度は０にする
	if (abs(velocity.x) < 1.0f) velocity.x = 0.0f;
	if (abs(velocity.z) < 1.0f) velocity.z = 0.0f;

	//位置の更新
	position = position + velocity * DELTA_TIME;

	if (position.y <= groundY)
	{
		isGrounded = true;
		position.y = groundY;

		if (velocity.y < -canReboundVelocityThreshold)
		{
			velocity.y = -velocity.y * restitution;
			isGrounded = false;
		}
		else
		{
			velocity.y = 0.0f;
			isGrounded = true;
		}
	}
	else isGrounded = false;
}

bool PhysicsBody::IsKnockbackState(float threshold) const
{
	float horizSpeedSq = velocity.x * velocity.x + velocity.z * velocity.z;
	return horizSpeedSq >= threshold * threshold;
}

void PhysicsBody::SetMass(float m)
{
	mass = (m > 0.01f) ? m : 0.01f;
	invMass = 1.0f / mass;
}

void PhysicsBody::SetRestitution(float r)
{
	if (r >= 0.0f && r <= 1.0f)
	{
		restitution = r;
	}
}

void PhysicsBody::SetDrag(float d)
{
	if (d >= 0.0f && d <= 1.0f)
	{
		drag = d;
	}
}

void PhysicsBody::SetGravity(float g)
{
	gravity = g;
}

void PhysicsBody::SetVelocity(const Vector3& v)
{
	velocity = v;
	if (velocity.y > 0.0f)
	{
		isGrounded = false;
	}
}

void PhysicsBody::SetGravityScale(float scale)
{
	gravityScale = scale;
}