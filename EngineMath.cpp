#include "EngineMath.h"
#include <DirectXMath.h>
#include <cmath>


float Vec2::Length()
{
	return std::sqrt(x * x + y * y);
}

void Vec2::Normalize()
{
	float l = Length();
	if (l > 0.0f)
	{
		x /= l;
		y /= l;
	}
}

float Vec2::Dot(const Vec2& v1, const Vec2& v2)
{
	return (v1.x * v2.x + v1.y * v2.y);
}

Vec2::operator DirectX::XMFLOAT2() const
{
	return DirectX::XMFLOAT2(x, y);
}



float Vec3::Length()
{
	return std::sqrt(x * x + y * y + z * z);
}

void Vec3::Normalize()
{
	float l = Length();
	if (l > 0.0f)
	{
		x /= l;
		y /= l;
		z /= l;
	}
}

float Vec3::Dot(const Vec3& v1, const Vec3& v2)
{
	return (v1.x * v2.x + v1.y * v2.y + v1.z * v2.z);
}

Vec3 Vec3::Cross(const Vec3& v1, const Vec3& v2)
{
	return Vec3(
		v1.y * v2.z - v1.z * v2.y,
		v1.z * v2.x - v1.x * v2.z,
		v1.x * v2.y - v1.y * v2.x
	);
}

Vec3::operator DirectX::XMFLOAT3() const
{
	return DirectX::XMFLOAT3(x, y, z);
}



float Vec4::Length()
{
	return std::sqrt(x * x + y * y + z * z + w * w);
}

void Vec4::Normalize()
{
	float l = Length();
	if (l > 0.0f)
	{
		x /= l;
		y /= l;
		z /= l;
		w /= l;
	}
}

float Vec4::Dot(const Vec4& v1, const Vec4& v2)
{
	return (v1.x * v2.x + v1.y * v2.y + v1.z * v2.z + v1.w * v2.w);
}

Vec4::operator DirectX::XMFLOAT4() const
{
	return DirectX::XMFLOAT4(x, y, z, w);
}



Mat3x3::operator DirectX::XMFLOAT3X3() const
{
	return *reinterpret_cast<const DirectX::XMFLOAT3X3*>(m);
}

Mat3x3::operator DirectX::XMMATRIX() const
{
	return DirectX::XMLoadFloat3x3(reinterpret_cast<const DirectX::XMFLOAT3X3*>(m));
}



Mat3x4::operator DirectX::XMFLOAT3X4() const
{
	return *reinterpret_cast<const DirectX::XMFLOAT3X4*>(m);
}

Mat3x4::operator DirectX::XMMATRIX() const
{
	return DirectX::XMLoadFloat3x4(reinterpret_cast<const DirectX::XMFLOAT3X4*>(m));
}



Mat4x3::operator DirectX::XMFLOAT4X3() const
{
	return *reinterpret_cast<const DirectX::XMFLOAT4X3*>(m);
}

Mat4x3::operator DirectX::XMMATRIX() const
{
	return DirectX::XMLoadFloat4x3(reinterpret_cast<const DirectX::XMFLOAT4X3*>(m));
}



Mat4x4::Mat4x4(const DirectX::XMMATRIX& dxMatrix)
{
	DirectX::XMStoreFloat4x4(reinterpret_cast<DirectX::XMFLOAT4X4*>(m), dxMatrix);
}

Mat4x4 Mat4x4::CreateTranslation(const Vec3& position)
{
	return DirectX::XMMatrixTranslation(position.x, position.y, position.z);
}

Mat4x4 Mat4x4::CreateScale(const Vec3& scale)
{
	return DirectX::XMMatrixScaling(scale.x, scale.y, scale.z);
}

Mat4x4 Mat4x4::CreateRotation(const Vec3& rotationDegrees)
{
	float oneDegree = 0.0174532925f;
	return DirectX::XMMatrixRotationRollPitchYaw(rotationDegrees.x * oneDegree, rotationDegrees.y * oneDegree, rotationDegrees.z * oneDegree);
}

Mat4x4::operator DirectX::XMFLOAT4X4() const
{
	return *reinterpret_cast<const DirectX::XMFLOAT4X4*>(m);
}

Mat4x4::operator DirectX::XMMATRIX() const
{
	return DirectX::XMLoadFloat4x4(reinterpret_cast<const DirectX::XMFLOAT4X4*>(m));
}

Mat4x4 Mat4x4::operator*(const Mat4x4& right) const
{
	DirectX::XMMATRIX m1 = *this;
	DirectX::XMMATRIX m2 = right;
	DirectX::XMMATRIX result = DirectX::XMMatrixMultiply(m1, m2);
	return Mat4x4(result);
}

