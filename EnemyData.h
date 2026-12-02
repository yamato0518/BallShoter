#pragma once

//敵の種類ごとの基本ステータスを定義
struct EnemyData
{
	int id = 0; //敵の種類ID
	string name = "Normal"; //敵の名前

	int baseHp = 1; //基本HP
	float baseSpeed = 1.0f; //基本移動速度
	float radius = 20.0f; //当たり判定の半径
	int attackDamage = 1; //攻撃力
	int expValue = 10; //倒したときの経験値
	int mass = 1; //質量

	//見た目
	int colorR = 255; //赤成分
	int colorG = 0; //緑成分
	int colorB = 0; //青成分
};