#include "Character.h"

DamagePopupManager* Character::s_pPopupManager = nullptr;

Character::Character()
	: collider{ {0.0f, 0.0f, 0.0f}, 20.0f },
	  velocity{ 0.0f, 0.0f, 0.0f },
	  maxHp(1),
	  hp(1),
	  invincibleTimer(0.0f),
	  isDead(false),
	  radius(1.0f),
	  speed(1.0f)
{
}

Character::~Character()
{
}
void Character::SetPosition(const Vector3& newPos)
{
	collider.center = newPos;
}

void Character::SetDamagePopupManager(DamagePopupManager* manager)
{
	s_pPopupManager = manager;
}

void Character::TakeDamage(int damage, bool isPlayer, DamageType type)
{
	if (isDead || invincibleTimer > 0.0f) return;

	hp -= damage;
	if (hp <= 0)
	{
		hp = 0;
		isDead = true;
	}
	else if(isPlayer)
	{
		invincibleTimer = 1.0f;
	}
	
	if (!isPlayer && s_pPopupManager)
	{
		Vector3 headPos = collider.center + Vector3{ 0.0f, collider.radius + 10.0f,0.0f };
		s_pPopupManager->Spawn(headPos, damage, type);
	}
}

void Character::UpdateInvincible(float deltaTime)
{
	if (invincibleTimer > 0.0f)
	{
		invincibleTimer -= deltaTime;
		if(invincibleTimer < 0.0f)
		{
			invincibleTimer = 0.0f;
		}
	}
}

void Character::DrawGroundShadow(const Vector3& position, float radius) const
{
	const float shadowY = 0.2f;
	float height = position.y - radius;
	if (height < 0.0f) height = 0.0f;

	float scale = 1.0f / (1.0f + height * 0.005f);
	float shadowRadius = radius * scale;
	int alpha = static_cast<int>(120 * scale);

	const int segments = 16;
	VECTOR center = VGet(position.x, shadowY, position.z);

	SetUseLighting(FALSE);
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);

	for (int i = 0; i < segments; i++)
	{
		float a0 = (2.0f * 3.14159265f * i) / segments;
		float a1 = (2.0f * 3.14159265f * (i + 1)) / segments;

		VECTOR p0 = VGet(center.x + shadowRadius * cos(a0), shadowY, center.z + shadowRadius * sin(a0));
		VECTOR p1 = VGet(center.x + shadowRadius * cos(a1), shadowY, center.z + shadowRadius * sin(a1));
	
		DrawTriangle3D(center, p0, p1, GetColor(10, 15, 20), TRUE);
	}

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	SetUseLighting(TRUE);
}
