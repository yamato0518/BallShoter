#include "Collision.h"


namespace Collision
{
	struct Face
	{
		float dist; //中心から面までの距離
		Vector3 pushDir; //その面から外へ押し出す向き
	};

	Vector3 ClampPointToBox(const Vector3& point, const BoxCollider& box)
	{
		Vector3 clampedPoint;
		clampedPoint.x = clamp(point.x, box.minPos.x, box.maxPos.x);
		clampedPoint.y = clamp(point.y, box.minPos.y, box.maxPos.y);
		clampedPoint.z = clamp(point.z, box.minPos.z, box.maxPos.z);
		return clampedPoint;
	}

	bool CheckSphereInsideBox(const SphereCollider& sphere, const BoxCollider& box)
	{
		if (sphere.center.x - sphere.radius < box.minPos.x) return true;
		if (sphere.center.x + sphere.radius > box.maxPos.x) return true;
		if (sphere.center.z - sphere.radius < box.minPos.z) return true;
		if (sphere.center.z + sphere.radius > box.maxPos.z) return true;
		return false;
	}

	

	int SphereInsideBox(const SphereCollider& sphere, const BoxCollider& box, Contact out[2])
	{
		int count = 0;
		
		//X軸
		if (sphere.center.x - sphere.radius < box.minPos.x)
		{
			out[count].normal = { 1, 0, 0 };
			out[count].depth = box.minPos.x - (sphere.center.x - sphere.radius);
			count++;
		}
		else if (sphere.center.x + sphere.radius > box.maxPos.x)
		{
			out[count].normal = { -1,0,0 };
			out[count].depth = (sphere.center.x + sphere.radius) - box.maxPos.x;
			count++;
		}

		//Z軸
		if (sphere.center.z - sphere.radius < box.minPos.z)
		{
			out[count].normal = { 0,0,1 };
			out[count].depth = box.minPos.z - (sphere.center.z - sphere.radius);
			count++;
		}
		else if (sphere.center.z + sphere.radius > box.maxPos.z)
		{
			out[count].normal = { 0,0,-1 };
			out[count].depth = (sphere.center.z + sphere.radius) - box.maxPos.z;
			count++;
		}
		return count;
	}

	bool SphereVsSphere(const SphereCollider& a, const SphereCollider& b, Contact& contact)
	{
		Vector3 diff = b.center - a.center; //ABベクトル
		float radiusSum = a.radius + b.radius; //半径の和
		if (diff.LengthSq() >= radiusSum * radiusSum)
		{
			return false;
		} 
		
		//当たっているとき
		float dist = diff.Length();
		contact.depth = radiusSum - dist;
		if (dist > 0.0001f)
		{
			contact.normal = diff / dist;
		}
		else
		{
			contact.normal = { 1,0,0 };
		}
		return true;

	}

	bool SphereVsBox(const SphereCollider& sphere, const BoxCollider& box, Contact& contact)
	{
		Vector3 closestPoint = ClampPointToBox(sphere.center, box);
		Vector3 diff = closestPoint - sphere.center;
		if (diff.LengthSq() >= sphere.radius * sphere.radius)
		{
			return false;
		}


		float dist = diff.Length();
		if (dist > 0.0001f)
		{
			contact.depth = sphere.radius - dist;
			contact.normal = diff / dist;
		}
		else
		{
			const Face faces[6] =
			{
				{sphere.center.x - box.minPos.x, {-1, 0, 0}},
				{box.maxPos.x - sphere.center.x, { 1, 0, 0}},
				{sphere.center.y - box.minPos.y, { 0, -1, 0}},
				{box.maxPos.y - sphere.center.y, { 0,  1, 0}},
				{sphere.center.z - box.minPos.z, { 0, 0, -1}},
				{box.maxPos.z - sphere.center.z, { 0, 0, 1}},
			};

			const Face* best = &faces[0];
			for (const Face& f : faces)
			{
				if (f.dist < best->dist) best = &f;
			}

			contact.normal = best->pushDir * -1.0f;
			contact.depth = sphere.radius + best->dist;
		}

		return true;
	}
}