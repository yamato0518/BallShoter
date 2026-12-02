#pragma once

//球コライダー
struct SphereCollider
{
	Vector3 center; // 球の中心座標
	float radius; // 球の半径
};

//ボックスコライダー
struct BoxCollider
{
	Vector3 minPos; // ボックスの最小座標
	Vector3 maxPos; // ボックスの最大座標
};