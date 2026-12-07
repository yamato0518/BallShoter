#pragma once
#include "Collider.h"


namespace Collision
{
	struct Contact
	{
		Vector3 normal; //衝突の向きの長さ１のベクトル
		float depth; //めり込んだ量
	};
	
	

	//点をボックス内にクランプ
	Vector3 ClampPointToBox(const Vector3& point, const BoxCollider& box);

	//周りの壁に球が触れているか
	bool CheckSphereInsideBox(const SphereCollider& sphere, const BoxCollider& box);

	//球を押し戻す
	int SphereInsideBox(const SphereCollider& sphere, const BoxCollider& box, Contact out[2]);

	//球と球の判定、当たっていればtrueを返しcontactに結果を入れる
	bool SphereVsSphere(const SphereCollider& a, const SphereCollider& b, Contact& contact);
	//球とボックスの判定、当たっていればtrueを返しcontactに結果を入れる
	bool SphereVsBox(const SphereCollider& sphere, const BoxCollider& box, Contact& contact);
}