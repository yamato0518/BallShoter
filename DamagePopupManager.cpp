#include "DamagePopupManager.h"

DamagePopupManager::DamagePopupManager()
{
	fontSmall = CreateFontToHandle("メイリオ", 22, 3, DX_FONTTYPE_ANTIALIASING_EDGE_4X4);
	fontLarge = CreateFontToHandle("メイリオ", 30, 4, DX_FONTTYPE_ANTIALIASING_EDGE_4X4);
}

DamagePopupManager::~DamagePopupManager()
{
	if (fontSmall != -1) DeleteFontToHandle(fontSmall);
	if (fontLarge != -1) DeleteFontToHandle(fontLarge);
}

void DamagePopupManager::Spawn(const Vector3& worldPosition, int damage, DamageType type)
{
	DamagePopup p{};
	p.worldPosition = worldPosition;
	p.damage = damage;
	p.damageType = type;
	p.maxDuration = (type == DamageType::Chain || type == DamageType::Wall) ? 0.9f : 0.7f; // 連鎖ダメージと壁ダメージは短めに表示
	p.timer = p.maxDuration;
	p.floatSpeed = 45.f;

	float randNorm = static_cast<float>(rand()) / RAND_MAX * 2.0f - 1.0f;
	p.horizontalDrift = randNorm * 25.0f;

	popups.push_back(p);

}

void DamagePopupManager::Update()
{
	for (auto& p : popups)
	{
		p.timer -= FRAME_RATE;

		float lifeRatio = (p.maxDuration > 0.0f) ? (p.timer / p.maxDuration) : 0.0f;
		p.worldPosition.y += p.floatSpeed * lifeRatio * FRAME_RATE;
		p.worldPosition.x += p.horizontalDrift * lifeRatio * FRAME_RATE;
	}

	popups.erase(
		remove_if(popups.begin(), popups.end(),
			[](const DamagePopup& p) {return p.timer <= 0.0f; }),
		popups.end()
	);
}

void DamagePopupManager::Draw()
{
	for (const auto& p : popups)
	{
		VECTOR worldPos = VGet(p.worldPosition.x, p.worldPosition.y, p.worldPosition.z);
		VECTOR screenPos = ConvWorldPosToScreenPos(worldPos);

		if (screenPos.x <= 0.0f || screenPos.z >= 1.0f) continue;

		//フェードアウト
		float lifeRatio = (p.maxDuration > 0.0f) ? (p.timer / p.maxDuration) : 0.0f;
		int alpha = 255;
		if (lifeRatio < 0.4f)
		{
			alpha = static_cast<int>(lifeRatio / 0.4f * 255);
		}

		//フォントの選択
		unsigned int textColor = GetColor(255, 255, 255);
		int useFont = fontSmall;

		switch (p.damageType)
		{
		case DamageType::Normal:
			textColor = GetColor(255, 255, 255);
			useFont = fontSmall;
			break;
		case DamageType::Melee:
			textColor = GetColor(255, 230, 80);
			useFont = fontSmall;
			break;
		case DamageType::Chain:
			textColor = GetColor(255, 100, 30);
			useFont = fontLarge;
			break;
		case DamageType::Wall:
			textColor = GetColor(80, 230, 255);
			useFont = fontLarge;
			break;
		}
		int drawX = static_cast<int>(screenPos.x);
		int drawY = static_cast<int>(screenPos.y);

		int textWidth = GetDrawFormatStringWidthToHandle(useFont, "%d", p.damage);
		drawX -= textWidth / 2;

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
		DrawFormatStringToHandle(drawX, drawY, textColor, useFont, "%d", p.damage);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}

void DamagePopupManager::Clear()
{
	popups.clear();
}