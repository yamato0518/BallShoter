#pragma once

//敵の出現パターン
enum class SpawnPattern
{
	FourSidesRandom = 0, //四方からランダムに出現
	HordeGroup = 1, //群れで出現
	BossSingle = 2 //中ボスなどの単体出現
};

//敵の出現イベントデータ
struct SpawnEventData
{
	float triggerTime = 0.0f; //イベント発生時間（秒）
	float endTime = -1.0f; //イベント終了時間（秒）
	float reperatInterval = 0.0f; //敵の出現間隔（秒）

	int enemyId = 0; //出現させる敵の種類ID
	SpawnPattern pattern = SpawnPattern::FourSidesRandom; //出現パターン
	int spawnCount = 1; //出現させる敵の数

	//CSVには書かないが、内部で使用する変数
	float internalTimer = 0.0f; //イベント内部タイマー（秒）
	bool isTriggeredOnce = false; //イベントが一度だけ発生するかどうか
};