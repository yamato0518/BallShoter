#pragma once

class PhysicsBody
{
public:
	PhysicsBody() = default;

	void AddImpulse(const Vector3& impulse); //瞬間的な衝撃を与える

	void Update(Vector3& position, float groundY); //毎フレームの物理演算

	//セッター・ゲッター
	void SetMass(float m);
	void SetRestitution(float r);
	void SetDrag(float d);
	void SetGravity(float g);	
	void SetVelocity(const Vector3& v);
	void SetGravityScale(float scale);

	float GetMass() const { return mass; }
	float GetRestitution() const { return restitution; }
	float GetGravity() const { return gravity; }
	const Vector3& GetVelocity() const { return velocity; }	
	float GetInverseMass() const { return invMass; }

	//一定以上の速度で吹き飛んでいるか
	bool IsKnockbackState(float threshold = 150.0f) const;
	bool IsGrounded() const { return isGrounded; }

private:
	Vector3 velocity{ 0.0f, 0.0f, 0.0f }; //速度
	float mass = 1.0f; //質量
	float restitution = 0.5f; //反発係数
	float drag = 0.98f; //摩擦
	float airDrag = 0.99f; //空気抵抗
	float gravity = 980.0f; //重力加速度
	float gravityScale = 1.0f; //重力のスケール
	float canReboundVelocityThreshold = 120.0f; //跳ね返る速度の閾値
	float invMass = 0.0f;
	bool isGrounded = true; //地面に接地しているかどうか
};