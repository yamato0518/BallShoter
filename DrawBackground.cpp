#include "DrawBackground.h"

DrawBackground::DrawBackground()
{
	gridSize = 50.0f; // グリッドのサイズを設定
	numLines = 10; // グリッドの線の数を設定
	wallHeight = 50.0f; // 壁の高さを設定
	gridColor = GetColor(100, 100, 100); // グリッドの色を設定
	wallColor = GetColor(150, 150, 150); // 壁の色を設定
}

void DrawBackground::Draw()
{
	DrawGrid(gridSize, numLines, gridColor);
	DrawWallGrid(gridSize, numLines, wallHeight, wallColor);
}

void DrawBackground::DrawGrid(float size, int numLines, unsigned int color)
{
	float halfSize = size * numLines / 2.0f;

	for (int i = 0; i <= numLines; i++)
	{
		float pos = -halfSize + i * size;

		//x方向の平行線
		VECTOR startX = VGet(-halfSize, 0.0f, pos);
		VECTOR endX = VGet(halfSize, 0.0f, pos);
		DrawLine3D(startX, endX, color);

		//z方向の平行線
		VECTOR StarZ = VGet(pos, 0.0f, -halfSize);
		VECTOR endZ = VGet(pos, 0.0f, halfSize);
		DrawLine3D(StarZ, endZ, color);

	}
}

void DrawBackground::DrawWallGrid(float size, int numLines, float height, unsigned int color)
{
	float halfSize = size * numLines / 2.0f;

	//外周の各頂点から上に伸びるY方向の線
	for (int i = 0; i <= numLines; i++)
	{
		float pos = -halfSize + i * size;

		//Z=halfSizeに沿った柱
		DrawLine3D(VGet(pos, 0.0f, halfSize), VGet(pos, height, halfSize), color);

		//Z = -halfSizeに沿った柱
		DrawLine3D(VGet(pos, 0.0f, -halfSize), VGet(pos, height, -halfSize), color);

		//X=halfSizeに沿った柱
		DrawLine3D(VGet(halfSize, 0.0f, pos), VGet(halfSize, height, pos), color);

		//X=-halfSizeに沿った柱
		DrawLine3D(VGet(-halfSize, 0.0f, pos), VGet(-halfSize, height, pos), color);
	}

	//上面のグリッド
	VECTOR topLeft = VGet(-halfSize, height, -halfSize);
	VECTOR topRight = VGet(halfSize, height, -halfSize);
	VECTOR bottomLeft = VGet(halfSize, height, halfSize);
	VECTOR bottomRight = VGet(-halfSize, height, halfSize);

	DrawLine3D(topLeft, topRight, color);
	DrawLine3D(topRight, bottomLeft, color);
	DrawLine3D(bottomLeft, bottomRight, color);
	DrawLine3D(bottomRight, topLeft, color);
}

BoxCollider DrawBackground::GetStageBounds() const
{
	float halfSize = gridSize * numLines / 2.0f;
	BoxCollider box;
	box.minPos = Vector3{ -halfSize, 0.0f, -halfSize };
	box.maxPos = Vector3{ halfSize, wallHeight, halfSize };
	return box;
}