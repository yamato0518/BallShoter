#pragma once

//強化スキルの種類
enum class SkillType
{
	MoveSpeedUp, // 移動速度アップ
	MagnetRangeUp, // 磁力範囲アップ
	HealHp, // 体力回復
	MeleeRadiusUp, // 近接攻撃範囲アップ
	MeleeKnockbackUp, // 近接攻撃ノックバックアップ
	MeleeCooldownDown, //近接攻撃クールタイムダウン
	MeleeDamageUp, //攻撃力アップ
	None,
};

struct SkillData
{
	SkillType type; // スキルの種類
	string title; //カード見出し
	string description; //カード説明文
	float value = 0.0f; // スキルの効果値

	//UI画像拡張用
	string iconPath = ""; // アイコン画像のパス
	int iconHandle = -1; // アイコン画像のハンドル
};