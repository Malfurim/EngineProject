#pragma once

// --- FORWARD DECLARATIONS ---
namespace DirectX
{
	struct XMFLOAT2;
	struct XMFLOAT3;
	struct XMFLOAT4;
	struct XMFLOAT3X3;
	struct XMFLOAT3X4;
	struct XMFLOAT4X3;
	struct XMFLOAT4X4;
	struct XMMATRIX;
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	Vec2													//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //

struct Vec2
{
	union
	{
		struct { float x, y; };
		struct { float width, height; };
	};

	Vec2() : x(0.0f), y(0.0f) {}
	explicit Vec2(float scalar) : x(scalar), y(scalar) {}
	Vec2(float x, float y) : x(x), y(y) {}
	float Length();
	void Normalize();
	static float Dot(const Vec2& v1, const Vec2& v2);

	Vec2 operator+(const Vec2& right) const
	{
		return Vec2{ x + right.x, y + right.y };
	}

	Vec2 operator+(float right) const
	{
		return Vec2{ x + right, y + right };
	}

	Vec2& operator+=(const Vec2& right)
	{
		x += right.x;
		y += right.y;
		return *this;
	}

	Vec2& operator+=(const float& right)
	{
		x += right;
		y += right;
		return *this;
	}

	Vec2 operator-(const Vec2& right) const
	{
		return Vec2{ x - right.x, y - right.y };
	}

	Vec2 operator-(float right) const
	{
		return Vec2{ x - right, y - right };
	}

	Vec2& operator-=(const Vec2& right)
	{
		x -= right.x;
		y -= right.y;
		return *this;
	}

	Vec2& operator-=(const float& right)
	{
		x -= right;
		y -= right;
		return *this;
	}

	Vec2 operator*(float scalar) const
	{
		return Vec2{ x * scalar, y * scalar };
	}

	Vec2 operator/(float scalar) const
	{
		return Vec2{ x / scalar, y / scalar };
	}

	bool operator==(const Vec2& right) const
	{
		return (x == right.x && y == right.y);
	}

	bool operator!=(const Vec2& right) const
	{
		return (x != right.x || y != right.y);
	}

	operator DirectX::XMFLOAT2() const;
};

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	Vec3													//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //

struct Vec3
{
	float x;
	float y;
	float z;

	Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
	explicit Vec3(float scalar) : x(scalar), y(scalar), z(scalar) {}
	Vec3(float x, float y, float z) : x(x), y(y), z(z) {}
	Vec3(const Vec2& vec) : x(vec.x), y(vec.y), z(0.0f) {}
	Vec3(const Vec2& vec, float z) : x(vec.x), y(vec.y), z(z) {}
	float Length();
	void Normalize();
	static float Dot(const Vec3& v1, const Vec3& v2);
	static Vec3 Cross(const Vec3& v1, const Vec3& v2);

	Vec3 operator+(const Vec3& right) const
	{
		return Vec3{ x + right.x, y + right.y, z + right.z };
	}

	Vec3 operator+(float right) const
	{
		return Vec3{ x + right, y + right, z + right };
	}

	Vec3& operator+=(const Vec3& right)
	{
		x += right.x;
		y += right.y;
		z += right.z;
		return *this;
	}

	Vec3& operator+=(const float& right)
	{
		x += right;
		y += right;
		z += right;
		return *this;
	}

	Vec3 operator-(const Vec3& right) const
	{
		return Vec3{ x - right.x, y - right.y, z - right.z };
	}

	Vec3 operator-(float right) const
	{
		return Vec3{ x - right, y - right, z - right };
	}

	Vec3& operator-=(const Vec3& right)
	{
		x -= right.x;
		y -= right.y;
		z -= right.z;
		return *this;
	}

	Vec3& operator-=(const float& right)
	{
		x -= right;
		y -= right;
		z -= right;
		return *this;
	}

	Vec3 operator*(float scalar) const
	{
		return Vec3{ x * scalar, y * scalar, z * scalar };
	}

	Vec3 operator/(float scalar) const
	{
		return Vec3{ x / scalar, y / scalar, z / scalar };
	}

	bool operator==(const Vec3& right) const
	{
		return (x == right.x && y == right.y && z == right.z);
	}

	bool operator!=(const Vec3& right) const
	{
		return (x != right.x || y != right.y || z != right.z);
	}

	operator DirectX::XMFLOAT3() const;
};

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	Vec4													//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //

struct Vec4
{
	union
	{
		struct { float x, y, z, w; };
		struct { float r, g, b, a; };
	};

	Vec4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
	explicit Vec4(float scalar): x(scalar), y(scalar), z(scalar), w(scalar) {}
	Vec4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
	Vec4(const Vec2& vec) : x(vec.x), y(vec.y), z(0.0f), w(0.0f) {}
	Vec4(const Vec2& vec, float z) : x(vec.x), y(vec.y), z(z), w(0.0f) {}
	Vec4(const Vec2& vec, float z, float w) : x(vec.x), y(vec.y), z(z), w(w) {}
	Vec4(const Vec3& vec) : x(vec.x), y(vec.y), z(vec.z), w(0.0f) {}
	Vec4(const Vec3& vec, float w) : x(vec.x), y(vec.y), z(vec.z), w(w) {}
	float Length();
	void Normalize();
	static float Dot(const Vec4& v1, const Vec4& v2);

	Vec4 operator+(const Vec4& right) const
	{
		return Vec4{ x + right.x, y + right.y, z + right.z, w + right.w };
	}

	Vec4 operator+(float right) const
	{
		return Vec4{ x + right, y + right, z + right, w + right };
	}

	Vec4& operator+=(const Vec4& right)
	{
		x += right.x;
		y += right.y;
		z += right.z;
		w += right.w;
		return *this;
	}

	Vec4& operator+=(const float& right)
	{
		x += right;
		y += right;
		z += right;
		w += right;
		return *this;
	}

	Vec4 operator-(const Vec4& right) const
	{
		return Vec4{ x - right.x, y - right.y, z - right.z, w - right.w };
	}

	Vec4 operator-(float right) const
	{
		return Vec4{ x - right, y - right, z - right, w - right };
	}

	Vec4& operator-=(const Vec4& right)
	{
		x -= right.x;
		y -= right.y;
		z -= right.z;
		w -= right.w;
		return *this;
	}

	Vec4& operator-=(const float& right)
	{
		x -= right;
		y -= right;
		z -= right;
		w -= right;
		return *this;
	}

	Vec4 operator*(float scalar) const
	{
		return Vec4{ x * scalar, y * scalar, z * scalar, w * scalar };
	}

	Vec4 operator/(float scalar) const
	{
		return Vec4{ x / scalar, y / scalar, z / scalar, w / scalar };
	}

	bool operator==(const Vec4& right) const
	{
		return (x == right.x && y == right.y && z == right.z && w == right.w);
	}

	bool operator!=(const Vec4& right) const
	{
		return (x != right.x || y != right.y || z != right.z || w != right.w);
	}

	operator DirectX::XMFLOAT4() const;
};

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	Mat3x3													//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //

struct Mat3x3
{
	float m[3][3];

	Mat3x3() { SetIdentity(); }

	void SetIdentity()
	{
		m[0][0] = 1; m[0][1] = 0; m[0][2] = 0;
		m[1][0] = 0; m[1][1] = 1; m[1][2] = 0;
		m[2][0] = 0; m[2][1] = 0; m[2][2] = 1;
	}

	operator DirectX::XMFLOAT3X3() const;
	operator DirectX::XMMATRIX() const;
};

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	Mat3x4													//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //

struct Mat3x4
{
	float m[3][4];

	Mat3x4() { SetIdentity(); }

	void SetIdentity()
	{
		m[0][0] = 1; m[0][1] = 0; m[0][2] = 0; m[0][3] = 0;
		m[1][0] = 0; m[1][1] = 1; m[1][2] = 0; m[1][3] = 0;
		m[2][0] = 0; m[2][1] = 0; m[2][2] = 1; m[2][3] = 0;
	}

	operator DirectX::XMFLOAT3X4() const;
	operator DirectX::XMMATRIX() const;
};

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	Mat4x3													//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //

struct Mat4x3
{
	float m[4][3];

	Mat4x3() { SetIdentity(); }

	void SetIdentity()
	{
		m[0][0] = 1; m[0][1] = 0; m[0][2] = 0;
		m[1][0] = 0; m[1][1] = 1; m[1][2] = 0;
		m[2][0] = 0; m[2][1] = 0; m[2][2] = 1;
		m[3][0] = 0; m[3][1] = 0; m[3][2] = 0;
	}

	operator DirectX::XMFLOAT4X3() const;
	operator DirectX::XMMATRIX() const;
};

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	Mat4x4													//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //

struct Mat4x4
{
	float m[4][4];

	Mat4x4() { SetIdentity(); }
	Mat4x4(const DirectX::XMMATRIX& dxMatrix);
	static Mat4x4 CreateTranslation(const Vec3& position);
	static Mat4x4 CreateScale(const Vec3& scale);
	static Mat4x4 CreateRotation(const Vec3& rotationDegrees);

	void SetIdentity()
	{
		m[0][0] = 1; m[0][1] = 0; m[0][2] = 0; m[0][3] = 0;
		m[1][0] = 0; m[1][1] = 1; m[1][2] = 0; m[1][3] = 0;
		m[2][0] = 0; m[2][1] = 0; m[2][2] = 1; m[2][3] = 0;
		m[3][0] = 0; m[3][1] = 0; m[3][2] = 0; m[3][3] = 1;
	}

	operator DirectX::XMFLOAT4X4() const;
	operator DirectX::XMMATRIX() const;
	Mat4x4 operator*(const Mat4x4& right) const;
};

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	Inlines													//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //

inline Vec3 operator*(const Vec3& v, const Mat4x4& m)
{
	return Vec3{
		v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + m.m[3][0],
		v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + m.m[3][1],
		v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + m.m[3][2]
	};
}