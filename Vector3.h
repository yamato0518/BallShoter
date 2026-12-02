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
		if (s != 0.0f)
		{
			return { x / s, y / s, z / s };
		}
		else
		{
			return { 0.0f, 0.0f, 0.0f };
		}
	}

	//“àÏ
	static float Dot(const Vector3& a, const Vector3& b)
	{
		return  a.x * b.x + a.y * b.y + a.z * b.z;
	}

	//ŠOÏ
	static Vector3 Cross(const Vector3& a, const Vector3& b)
	{
		return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z , a.x * b.y - a.y * b.x };
	}


	//’·‚³‚Ì‚Qæ
	float LengthSq() const
	{
		return { x * x + y * y + z * z };
	}

	//’·‚³
	float Length() const
	{
		return sqrt(LengthSq());
	}

	//³‹K‰»
	Vector3 Normalize() const
	{
		float len = Length();
		if (len > 0.0001f)
		{
			return { x / len, y / len, z / len };
		}
		else
		{
			return { 0.0f, 0.0f, 0.0f };
		}
	}
};