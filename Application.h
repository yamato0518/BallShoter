#pragma once
#include "DrawBackground.h"
#include "Character.h"
#include "Player.h"
#include "Camera.h"
#include "CollisionManager.h"
#include "EnemyManager.h"
#include "LevelUpUI.h"
#include "DamagePopupManager.h"


enum class GameState
{
	Title, // タイトル画面
	Playing, // ゲームプレイ中
	LevelUp, // レベルアップ中
	Result, // リザルト画面
};

class Application
{
public:
	void Initialize();
	void Loop();
	
private:
	bool gameLoop();
	void ResetGame();

	void UpdateTitle();
	void UpdatePlaying();
	void UpdateLevelUp();
	void UpdateResult();

	void DrawHUD();
	void DrawTitle();
	void DrawResult();

private:
	GameState gameState = GameState::Title; // ゲームの状態を管理する変数
	LevelUpUI levelUpUI;


	DrawBackground background;
	Player player;
	Camera camera;
	CollisionManager collisionManager;
	EnemyManager enemyManager;
	DamagePopupManager damagePopupManager;

	bool isGameClear = false;	
	int killCount = 0; // プレイヤーが倒した敵の数
	const float clearTime = 90.0f; // ゲームクリアまでの時間（秒）
	bool prevActionInput = false; // 前フレームのアクション入力状態を保持する変数
};