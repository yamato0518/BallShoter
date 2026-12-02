#pragma once
#include "Character.h"
#include "EnemyData.h"

class Enemy : public Character
{
public:
	Enemy(const EnemyData& data, float hpMultiplier = 1.0f, float speedMultiplier = 1.0f);
	virtual ~Enemy() = default;

	void Update(const Vector3& targetPosition);

	virtual void Update() override {};
	virtual void Draw() override;

	void SetChainCount(int count); 
	void ResetChainCount();

	int GetEnemyId() const { return enemyId; } //“G‚Ìí—ŞID‚ğæ“¾
	int GetAttackDamage() const { return attackDamage; } //“G‚ÌUŒ‚—Í‚ğæ“¾
	int GetExpValue() const { return expValue; } //“|‚µ‚½‚Æ‚«‚ÌŒoŒ±’l‚ğæ“¾ 
	int GetChainCount() const { return chainCount; }

private:
	void UpdateTrail(); //“G‚Ì‹OÕ‚ğXV
	void DrawTrail() const; //“G‚Ì‹OÕ‚ğ•`‰æ

private:
	int enemyId; //“G‚Ìí—ŞID
	int attackDamage; //“G‚ÌUŒ‚—Í
	int expValue; //“|‚µ‚½‚Æ‚«‚ÌŒoŒ±’l
	int chainCount; //Œ»İ‚Ì˜A½”
	unsigned int bodyColor; //“G‚ÌŒ©‚½–Ú‚ÌF

	deque<Vector3> trailPositions; //“G‚Ì‹OÕ‚ÌˆÊ’u‚ğ•Û‘¶‚·‚éƒfƒbƒN
};