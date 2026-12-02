#pragma once
#include "ConstantData.h"

class DrawBackground
{
public:
	DrawBackground();


	void Draw();
	static void DrawGrid(float size, int numLines, unsigned int color);
	void DrawWallGrid(float size, int numLines, float height, unsigned int color);

	BoxCollider GetStageBounds() const;

private:
	float gridSize; // グリッドのサイズ
	int numLines; // グリッドの線の数
	float wallHeight; // 壁の高さ
	unsigned int gridColor; // グリッドの色
	unsigned int wallColor; // 壁の色

};