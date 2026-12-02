#pragma once

struct Vector3
{
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;

	//‰ÁZ‰‰Zq
	Vector3 operator+(const Vector3& other) const
	{
		return { x + other.x, y + other.y, z + other.z };
	}

	//Œ¸Z‰‰Zq
	Vector3 operator-(const Vector3& other) const
	{
		return { x - other.x, y - other.y, z - other.z };
	}

	//ƒXƒJƒ‰[”{‰‰Zq
	Vector3 operator*(float s) const
	{
		return { x * s, y * s, z * s };
	}

	//ƒXƒJƒ‰[œZ‰‰Zq
	Vector3 operator/(float s) const
	{
		if (s == 0.0f) return {0.0f, 0.0f, 0.0f}; //0œZ–h~
		return { x / s, y / s, z / s };
	}

	//“àÏ
	static float Dot(const Vector3& a, const Vector3& b)
	{
		return a.x * b.x + a.y * b.y + a.z * b.z;
	}

	//’·‚³
	float Length() const
	{
		return sqrtf(x * x + y * y + z * z);
	}

	//³‹K‰»
	Vector3 Normalize() const
	{
		float len = Length();
		if (len > 0.0001f) //0œZ–h~
		{
			return Vector3{ x / len, y / len, z / len };
		}
		return Vector3{ 0.0f, 0.0f, 0.0f };
	}
};