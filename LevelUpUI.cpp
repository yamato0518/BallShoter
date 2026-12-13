#include "LevelUpUI.h"

LevelUpUI::LevelUpUI()
{
	random_device rd;
	rng.seed(rd());
}

LevelUpUI::~LevelUpUI()
{
	ReleseUIImages();
}

bool LevelUpUI::Initialize()
{
	allSkills.clear();

	// スキルデータの読み込み
	if(!LoadSkills("Data/Skills.csv"))
	{
		// スキルデータの読み込みに失敗した場合の処理
		MessageBox(nullptr, "スキルデータの読み込みに失敗しました。", "エラー", MB_OK | MB_ICONERROR);
		return false;
	}
	return true;
}

bool LevelUpUI::LoadSkills(const string& filename)
{
	ifstream file(filename);
	if (!file.is_open())
	{
		return false;
	}

	string line;
	bool isHeader = true;

	while (getline(file, line))
	{
		if (isHeader)
		{
			isHeader = false;
			continue; // ヘッダー行をスキップ
		}

		if (Trim(line).empty()) continue; // 空行をスキップ

		stringstream ss(line);
		string typeStr, nameStr, descStr, valStr;

		if(getline(ss, typeStr, ',') &&
		   getline(ss, nameStr, ',') &&
		   getline(ss, descStr, ',') &&
		   getline(ss, valStr))
		{
			SkillData data{};
			data.type = ParseSkillType(Trim(typeStr));
			data.title = Trim(nameStr);
			data.description = Trim(descStr);
			data.value = stof(Trim(valStr));
			allSkills.push_back(data);
		}
	}
	return !allSkills.empty();
}

void LevelUpUI::LoadUIImages()
{
	cardBgHandle = LoadGraph("Data/UI/card_bg.png");
	cardFrameSelectedHandle = LoadGraph("Data/UI/card_frame_selected.png");
	headerBannerHandle = LoadGraph("Data/UI/header_banner.png");

	for (auto& skill : allSkills)
	{
		skill.iconHandle = LoadGraph(skill.iconPath.c_str());
	}
}

void LevelUpUI::GetCardRect(int index, int& outX, int& outY, int& outW, int& outH) const
{
	int screenWidth = WINDOW_W;
	int screenHeight = WINDOW_H;
	GetDrawScreenSize(&screenWidth, &screenHeight);

	outW = 280;
	outH = 360;
	const int gap = 50;
	const int toralWidth = outW * 3 + gap * 2;
	const int startX = (screenWidth - toralWidth) / 2;

	outX = startX + index * (outW + gap);
	outY = 180;
}

void LevelUpUI::ReleseUIImages()
{
	if (cardBgHandle != -1) { DeleteGraph(cardBgHandle); cardBgHandle = -1; }
	if (cardFrameSelectedHandle != -1) { DeleteGraph(cardFrameSelectedHandle); cardFrameSelectedHandle = -1; }
	if (headerBannerHandle != -1) { DeleteGraph(headerBannerHandle); headerBannerHandle = -1; }

	for(auto& skill : allSkills)
	{
		if (skill.iconHandle != -1)
		{
			DeleteGraph(skill.iconHandle);
			skill.iconHandle = -1;
		}
	}
}

SkillType LevelUpUI::ParseSkillType(const string& typeStr) const
{
	
	if (typeStr == "MoveSpeedUp") return SkillType::MoveSpeedUp;
	if (typeStr == "MagnetRangeUp") return SkillType::MagnetRangeUp;
	if (typeStr == "HealHp") return SkillType::HealHp;
	if (typeStr == "MeleeRadiusUp") return SkillType::MeleeRadiusUp;
	if (typeStr == "MeleeKnockbackUp") return SkillType::MeleeKnockbackUp;
	if (typeStr == "MeleeCooldownDown") return SkillType::MeleeCooldownDown;
	if (typeStr == "MeleeDamageUp") return SkillType::MeleeDamageUp;

	return SkillType::None; // デフォルト値
}

string LevelUpUI::Trim(const string& str) const
{
	const char* whitespace = " \t\n\r\f\v";
	size_t start = str.find_first_not_of(whitespace);
	if (start == string::npos) return ""; // すべて空白の場合
	size_t end = str.find_last_not_of(whitespace);
	return str.substr(start, end - start + 1);
}

void LevelUpUI::Open()
{
	currentChoices.clear();
	selectedIndex = 0;

	prevLeftKey = true;
	prevRightKey = true;
	prevDecideKey = true;
	prevLeftClick = true;
	GetMousePoint(&prevMouseX, &prevMouseY);

	vector<SkillData> shuffled = allSkills;
	shuffle(shuffled.begin(), shuffled.end(), rng);

	int count = (min)(3, static_cast<int>(shuffled.size()));
	for (int i = 0; i < count; i++)
	{
		currentChoices.push_back(shuffled[i]);
	}
}

bool LevelUpUI::Update(SkillData& selectedSkill)
{
	if (currentChoices.empty()) return false;

	int count = static_cast<int>(currentChoices.size());

	bool leftNow = (CheckHitKey(KEY_INPUT_LEFT) != 0 || CheckHitKey(KEY_INPUT_A) != 0);
	bool rightNow = (CheckHitKey(KEY_INPUT_RIGHT) != 0 || CheckHitKey(KEY_INPUT_D) != 0);
	bool decideNow = (CheckHitKey(KEY_INPUT_SPACE) != 0 || CheckHitKey(KEY_INPUT_RETURN) != 0);

	if (leftNow && !prevLeftKey)
	{
		selectedIndex = (selectedIndex + static_cast<int>(currentChoices.size()) - 1) % static_cast<int>(currentChoices.size());
	}

	if(rightNow && !prevRightKey)
	{
		selectedIndex = (selectedIndex + 1) % static_cast<int>(currentChoices.size());
	}

	prevLeftKey = leftNow;
	prevRightKey = rightNow;

	int mouseX = 0, mouseY = 0;
	GetMousePoint(&mouseX, &mouseY);
	bool leftClicNow = ((GetMouseInput() & MOUSE_INPUT_LEFT) != 0);
	bool isMouseMoved = (mouseX != prevMouseX || mouseY != prevMouseY);

	for (int i = 0; i < count; i++)
	{
		int x, y, w, h;
		GetCardRect(i, x, y, w, h);
		bool isInside = (mouseX >= x && mouseX <= x + w && mouseY >= y && mouseY <= y + h);

		if (isInside)
		{
			if (isMouseMoved)
			{
				selectedIndex = i;
			}

			if (leftClicNow && !prevLeftClick)
			{
				selectedIndex = i;
				selectedSkill = currentChoices[selectedIndex];
				prevLeftClick = leftClicNow;
				return true;
			}
		}

	}

	prevMouseX = mouseX;
	prevMouseY = mouseY;
	prevLeftClick = leftClicNow;

	if(decideNow && !prevDecideKey)
	{
		selectedSkill = currentChoices[selectedIndex];
		return true;
	}
	prevDecideKey = decideNow;
	return false;
}

void LevelUpUI::Draw() const
{
	int screenWidth = WINDOW_W;
	int screenHeight = WINDOW_H;
	GetDrawScreenSize(&screenWidth, &screenHeight);

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 160);
	DrawBox(0, 0, screenWidth, screenHeight, GetColor(0, 0, 0), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	if (headerBannerHandle != -1)
	{
		DrawGraph(screenWidth / 2 - 200, 50, headerBannerHandle, TRUE);
	}
	else
	{
		SetFontSize(36);
		DrawString(screenWidth / 2 - 100, 60, "LEVEL UP!", GetColor(255, 255, 50));
		SetFontSize(16);
		DrawString(screenWidth / 2 - 100, 100, "強化するスキルを選んでください", GetColor(255, 255, 255));
	}

	const int cardWidth = 200;
	const int cardHeight = 300;
	const int gap = 50;
	const int totalWidth = cardWidth * 3 + gap * 2;
	const int startX = (screenWidth - totalWidth) / 2;
	const int startY = 180;

	for (size_t i = 0; i < currentChoices.size(); i++)
	{
		const SkillData& skill = currentChoices[i];
		int x, y, w, h;
		GetCardRect(static_cast<int>(i), x, y, w, h);
		bool isSelected = (static_cast<int>(i) == selectedIndex);

		// カード背景の描画
		if(cardBgHandle != -1)
		{
			DrawExtendGraph(x, y, x + w, y + h, cardBgHandle, TRUE);
		}
		else
		{
			DrawBox(x, y, x + w, y + h, GetColor(50, 50, 50), TRUE);
		}

		// 選択中ハイライト枠
		if (isSelected && cardFrameSelectedHandle != -1)
		{
			DrawExtendGraph(x - 6, y - 6, x +w, y + h + 6, cardFrameSelectedHandle, TRUE);
		}
		else
		{
			unsigned int borderColor = isSelected ? GetColor(255, 220, 50) : GetColor(120, 130, 150);
			DrawBox(x, y, x + w, y + h, borderColor, FALSE);
			if (isSelected)
			{
				DrawBox(x - 1, y - 1, x + w + 1, y + h + 1, borderColor, FALSE);

			}
		}

		// アイコンの描画
		/*int iconSize = 96;
		int iconX = x + (cardWidth - iconSize) / 2;
		int iconY = y + 20;

		if (skill.iconHandle != -1)
		{
			DrawExtendGraph(iconX, iconY, iconX + iconSize, iconY + iconSize, skill.iconHandle, TRUE);
		}
		else
		{
			DrawBox(iconX, iconY, iconX + iconSize, iconY + iconSize, GetColor(70, 85, 110), TRUE);
			DrawBox(iconX, iconY, iconX + iconSize, iconY + iconSize, GetColor(180, 200, 220), FALSE);
			SetFontSize(14);
			DrawString(iconX + 22, iconY + 40, "NO IMG", GetColor(180, 200, 220));
		}*/

		//テキスト情報
		SetFontSize(20);
		DrawWrappedString(x + 20, y + 10, w - 40, 22, GetColor(255, 255, 255), skill.title.c_str());

		SetFontSize(15);
		DrawWrappedString(x + 20, y + 100, w-40, 22, GetColor(200, 200, 200), skill.description);
	
		
	}

	SetFontSize(16);
}

void LevelUpUI::DrawWrappedString(int x, int y, int maxWidth, int lineHeight, unsigned int color, const string& text)
{
	string line;
	int curY = y;
	size_t i = 0;

	while (i < text.size())
	{
		int bytes = GetCharBytes(DX_CHARCODEFORMAT_SHIFTJIS, text.c_str() + i);
		string ch = text.substr(i, bytes);
		string test = line + ch;

		if (!line.empty() && GetDrawStringWidth(test.c_str(), static_cast<int>(test.size())) > maxWidth)
		{
			DrawString(x, curY, line.c_str(), color);
			curY += lineHeight;
			line = ch;
		}
		else
		{
			line = test;
		}
		i += bytes;
	}

	if (!line.empty())
	{
		DrawString(x, curY, line.c_str(), color);
	}
}