#include "Application.h"

bool Application::Initialize()
{
	SetLightDirection(VGet(0.4f, -0.8f, 0.5f));

	SetLightDifColor(GetColorF(1.0f, 1.0f, 1.0f, 1.0f));

	SetLightAmbColor(GetColorF(0.45f, 0.45f, 0.5f, 1.0f));

	SetBackgroundColor(32, 42, 55);

	//初期化処理
	const BoxCollider& bounds = background.GetStageBounds();

	collisionManager.RegisterPlayer(&player);
	collisionManager.SetStageBounds(bounds);

	if(!enemyManager.Initialize(&collisionManager, bounds)) return false;

	levelUpUI.Initialize();
	SoundManager::Instance().Initialize();

	Character::SetDamagePopupManager(&damagePopupManager);

	camera.Update(player.GetCollider().center);
	gameState = GameState::Title;

	return true;
}


void Application::Loop()
{
	const LONGLONG frameTime = 1000000 / 60;
	LONGLONG nextTime = GetNowHiPerformanceCount();

	while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
	{
		nextTime += frameTime;
		LONGLONG now = GetNowHiPerformanceCount();

		if (now < nextTime)
		{
			while (GetNowHiPerformanceCount() < nextTime) {}
		}
		else
		{
			nextTime = now; 
		}

		bool ret = gameLoop();
		if(ret == false)
		{
			break;
		}

	}
}

bool Application::gameLoop()
{
	ClearDrawScreen();

	switch (gameState)
	{
	case GameState::Title:
		UpdateTitle();
		break;
	case GameState::Playing:
		UpdatePlaying();
		break;
	case GameState::LevelUp:
		UpdateLevelUp();
		break;
	case GameState::Result:
		UpdateResult();
		break;
	}

	//3D空間の共通描画
	background.Draw();
	player.Draw();
	enemyManager.Draw();
	damagePopupManager.Draw();

	//状態ごとの描画
	switch (gameState)
	{
	case GameState::Title:
		DrawTitle();
		break;
	case GameState::Playing:
		DrawHUD();
		break;
	case GameState::LevelUp:
		DrawHUD();
		levelUpUI.Draw();
		break;
	case GameState::Result:
		DrawResult();
		break;
	}
	
	ScreenFlip();

	return true;
}

void Application::ResetGame()
{
	killCount = 0;
	isGameClear = false;

	damagePopupManager.Clear(); //ダメージポップアップのクリア
	collisionManager.ClearEnemies(); //衝突判定の敵リストをクリア
	
	//敵のクリア
	enemyManager.ClearAll();
	enemyManager.Initialize(&collisionManager, background.GetStageBounds());

	player.Initialize(); //プレイヤーの初期化

}

void Application::UpdateTitle()
{
	SetMouseDispFlag(TRUE);

	bool input = (CheckHitKey(KEY_INPUT_RETURN) != 0) || ((GetMouseInput() & MOUSE_INPUT_LEFT) != 0);
	if (input && !prevActionInput)
	{
		ResetGame();
		SetMousePoint(WINDOW_W / 2, WINDOW_H / 2);
		gameState = GameState::Playing;
	}
	prevActionInput = input;
}

void Application::UpdatePlaying()
{
	SetMouseDispFlag(FALSE);

	//更新処理
	player.Update(camera.GetForward(), camera.GetRight());
	enemyManager.Update(player.GetCollider().center);
	damagePopupManager.Update();

	DrawFormatString(1000, 10, GetColor(255, 255, 255), "FPS: %.1f", GetFPS());

	//経験値アイテムの更新
	if (enemyManager.UpdateExpGems(player))
	{
		levelUpUI.Open();
		gameState = GameState::LevelUp;
	}

	//衝突判定の更新
	collisionManager.Update();

	//片づけ処理
	collisionManager.RemoveDeadEnemies();
	killCount += enemyManager.CleanupDeadEnemies();
	enemyManager.CleanupCollectedExpGems();
	player.CleanupBullets();

	camera.Update(player.GetCollider().center);

	//終了判定
	if (player.IsDead())
	{
		isGameClear = false;
		prevActionInput = true;
		SetMousePoint(WINDOW_W / 2, WINDOW_H / 2);
		gameState = GameState::Result;
	}
	/*else if (enemyManager.GetElapsedTime() >= clearTime)
	{
		isGameClear = true;
		prevActionInput = true;
		gameState = GameState::Result;
	}*/
}

void Application::UpdateLevelUp()
{
	SetMouseDispFlag(TRUE);

	SkillData selectedSkill;
	if (levelUpUI.Update(selectedSkill))
	{
		player.ApplySkill(selectedSkill);
		SetMousePoint(WINDOW_W / 2, WINDOW_H / 2);
		gameState = GameState::Playing;
	}
}

void Application::UpdateResult()
{
	SetMouseDispFlag(TRUE);

	bool input = (CheckHitKey(KEY_INPUT_RETURN) != 0) || ((GetMouseInput() & MOUSE_INPUT_LEFT) != 0);
	if (input && !prevActionInput)
	{
		ResetGame();
		camera.Update(player.GetCollider().center);
		SetMousePoint(WINDOW_W / 2, WINDOW_H / 2);
		gameState = GameState::Title;
	}
	prevActionInput = input;
}

void Application::DrawHUD()
{
	//仮レベルゲージ
	int lv = player.GetLevel();
	int currentExp = player.GetCurrentExp();
	int maxExp = player.GetNextLevelExp();
	float expRatio = static_cast<float>(currentExp) / maxExp;

	DrawBox(20, 20, 420, 40, GetColor(50, 50, 50), TRUE);
	DrawBox(20, 20, 20 + static_cast<int>(400 * expRatio), 40, GetColor(0, 220, 255), TRUE);
	DrawBox(20, 20, 420, 40, GetColor(255, 255, 255), FALSE);
	DrawFormatString(20, 45, GetColor(255, 255, 255), "Level: %d  Exp: %d / %d", lv, currentExp, maxExp);
}

void Application::DrawTitle()
{
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 140);
	DrawBox(0, 0, 1280, 720, GetColor(10, 15, 25), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	DrawFormatString(480, 240, GetColor(255, 255, 255), "TITLE");
	DrawFormatString(460, 380, GetColor(100, 230, 255), "PRESS ENTER OR CLICK TO START");
}

void Application::DrawResult()
{
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 170);
	DrawBox(0, 0, 1280, 720, GetColor(10, 15, 25), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	if (isGameClear)
	{
		DrawFormatString(520, 220, GetColor(255, 220, 50), "STAGE CLEAR");
	}
	else
	{
		DrawFormatString(520, 200, GetColor(255, 80, 80), "GAME OVER...");
	}

	DrawFormatString(480, 280, GetColor(255, 255, 255), "Survival Time : %.1f sec", enemyManager.GetElapsedTime());
	DrawFormatString(480, 320, GetColor(255, 255, 255), "Total Kills   : %d", killCount);
	DrawFormatString(480, 360, GetColor(255, 255, 255), "Final Level   : %d", player.GetLevel());

	DrawFormatString(440, 460, GetColor(100, 230, 255), "PRESS ENTER OR CLICK TO TITLE");
}