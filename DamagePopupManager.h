#pragma once

enum class DamageType
{
	Normal, // 通常ダメージ
	Melee,  // 近接ダメージ
	Chain, // 連鎖ダメージ
	Wall, // 壁ダメージ
};

struct DamagePopup
{
	Vector3 worldPosition; // ワールド座標
	int damage; // ダメージ量
	DamageType damageType; // ダメージの種類
	float timer; // ポップアップの表示時間
	float maxDuration; // ポップアップの最大表示時間
	float floatSpeed; // ポップアップが浮かぶ速度
	float horizontalDrift; // ポップアップの水平移動量
};

class DamagePopupManager
{
public:
	DamagePopupManager();
	~DamagePopupManager();

	void Spawn(const Vector3& worldPosition, int damage, DamageType damageType = DamageType::Normal); // ダメージポップアップを生成

	void Update(); // ダメージポップアップの更新

	void Draw(); // ダメージポップアップの描画

	void Clear(); // ダメージポップアップを全て削除

private:
	vector<DamagePopup> popups;
	int fontSmall; // 小さいフォントのハンドル
	int fontLarge; // 大きいフォントのハンドル
};