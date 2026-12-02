#include "PhysicsBody.h"

void PhysicsBody::AddImpulse(const Vector3& impulse)
{
	velocity = velocity + (impulse / mass);
	if (velocity.y > 0.0f)
	{
		isGrounded = false;
	}
}

void PhysicsBody::Update(Vector3& position, float groundY)
{
	//重力の適用
	if (position.y > groundY || velocity.y > 0.0f)
	{
		isGrounded = false;

		float apexMultiplier = (abs(velocity.y) < 80.0f) ? 0.5f : 1.0f; //頂点付近では重力を弱める
		velocity.y -= abs(gravity) * gravityScale * apexMultiplier * FRAME_RATE;
	}

	//水平方向の減衰
	float currentDrag = isGrounded ? drag : 0.98f; //空中では減衰を弱める
	velocity.x *= currentDrag;
	velocity.z *= currentDrag;

	//微小な速度を0にする
	if (abs(velocity.x) < 1.0f) velocity.x = 0.0f;
	if (abs(velocity.z) < 1.0f) velocity.z = 0.0f;

	//位置の更新
	position = position + (velocity * FRAME_RATE);

	//地面との衝突判定
	if (position.y <= groundY)
	{
		position.y = groundY;

		//一定以上の速度で落下していた場合、反発係数を考慮して跳ね返る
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
	else
	{
		isGrounded = false;	
	}
}

bool PhysicsBody::IsKnockbackState(float threshold) const
{
	float horizSpeedSq = velocity.x * velocity.x + velocity.z * velocity.z;
	return horizSpeedSq >= threshold * threshold;
}

void PhysicsBody::SetMass(float m)
{
	if (m > 0.0f)
	{
		mass = m;
	}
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