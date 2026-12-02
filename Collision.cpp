#include "Collision.h"


namespace Collision
{
	bool CheckSphereToSphere(const SphereCollider& a, const SphereCollider& b)
	{
		Vector3 diff = a.center - b.center;
		float dist = diff.Length();
		float radiusSum = a.radius + b.radius;
		return dist < radiusSum;
	}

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

	bool CheckSphereObstacleBox(const SphereCollider& sphere, const BoxCollider& box)
	{
		Vector3 closestPoint = ClampPointToBox(sphere.center, box);
		Vector3 diff = sphere.center - closestPoint;
		return diff.Length() < sphere.radius;
	}

	bool ResolveSphereBox(SphereCollider& sphere, const BoxCollider& box)
	{
		if (!CheckSphereInsideBox(sphere, box)) return false;

		//xŽ²‚Ì”»’è
		if (sphere.center.x - sphere.radius < box.minPos.x)
		{
			sphere.center.x = box.minPos.x + sphere.radius;
		}
		else if (sphere.center.x + sphere.radius > box.maxPos.x)
		{
			sphere.center.x = box.maxPos.x - sphere.radius;
		}

		//zŽ²‚Ì”»’è
		if(sphere.center.z - sphere.radius < box.minPos.z)
		{
			sphere.center.z = box.minPos.z + sphere.radius;
		}
		else if (sphere.center.z + sphere.radius > box.maxPos.z)
		{
			sphere.center.z = box.maxPos.z - sphere.radius;
		}
		return true;
	}

	bool ResolveSphereObstacleBox(SphereCollider& sphere, const BoxCollider& box)
	{
		if (!CheckSphereObstacleBox(sphere, box)) return false;

		Vector3 closestPoint = ClampPointToBox(sphere.center, box);
		Vector3 diff = sphere.center - closestPoint;
		float dist = diff.Length();
		if (dist < sphere.radius)
		{
			float penetrationDepth = sphere.radius - dist;
			Vector3 pushDir = diff.Normalize();
			sphere.center = sphere.center + pushDir * penetrationDepth;
			return true;
		}
		else
		{
			sphere.center.x  += sphere.radius; // ‹…‚ÌˆÊ’u‚ð•ÏX‚µ‚È‚¢
			return true;
		}
		return false;
	}
}