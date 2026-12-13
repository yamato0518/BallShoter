#pragma once
#include "SkillData.h"

class Player; 

class LevelUpUI
{
public:
	LevelUpUI();
	~LevelUpUI();

	//初期化
	bool Initialize();

	bool LoadSkills(const string& filename); //スキルデータをファイルから読み込む関数

	//レベルアップ時に呼び出し、3択を抽選
	void Open();

	//選択入力の更新
	bool Update(SkillData& selectedSkill);

	void Draw() const;

private:
	void LoadUIImages(); //UI画像の読み込み
	void ReleseUIImages(); //UI画像の解放
	void GetCardRect(int index, int& outX, int& outY, int& outW, int& outH) const; //カードの矩形座標を取得する関数
	static void DrawWrappedString(int x, int y, int maxWidth, int lineHeight, unsigned int color, const string& text);

	SkillType ParseSkillType(const string& typeStr) const; //文字列からSkillTypeを取得する関数
	string Trim(const string& str) const; //文字列の前後の空白を削除する関数

private:
	vector<SkillData> allSkills; //全スキルデータの参照リスト
	vector<SkillData> currentChoices; //現在の3択スキルデータ

	int selectedIndex = 0; //現在選択中のスキルインデックス
	bool prevLeftKey = false;
	bool prevRightKey = false;
	bool prevDecideKey = false;
	bool prevLeftClick = false;
	int prevMouseX = 0;
	int prevMouseY = 0;

	//UI画像ハンドル
	int cardBgHandle = -1; //カード背景
	int cardFrameSelectedHandle = -1; //カード選択枠
	int headerBannerHandle = -1; //ヘッダーバナー

	mt19937 rng; //乱数生成器
};