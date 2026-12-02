#pragma once
#include "Collider.h"

namespace Collision
{
	//球と球の衝突判定
	bool CheckSphereToSphere(const SphereCollider& a, const SphereCollider& b);

	//点をボックス内にクランプ
	Vector3 ClampPointToBox(const Vector3& point, const BoxCollider& box);

	//周りの壁に球が触れているか
	bool CheckSphereInsideBox(const SphereCollider& sphere, const BoxCollider& box);
	bool CheckSphereObstacleBox(const SphereCollider& sphere, const BoxCollider& box);

	//球を押し戻す
	bool ResolveSphereBox( SphereCollider& sphere, const BoxCollider& box);
	bool ResolveSphereObstacleBox(SphereCollider& sphere, const BoxCollider& box);
}