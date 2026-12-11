#include "Camera.h"
#include <DirectXMath.h>

// --- ADDITIONAL INCLUDES ---


// --- MACROS & DEFINES ---


// --- FORWARD DECLARATIONS ---
using namespace DirectX;

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	STATIC GLOBAL STATES & DATA								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CONSTRUCTORS & DESTRUCTOR								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
Camera::Camera()
{
	m_position = {0.0f, 0.0f, 0.0f};
	m_rotation = {0.0f, 0.0f, 0.0f};
}

Camera::Camera(const Vec3& position, const Vec3& rotation)
	: m_position(position), m_rotation(rotation)
{
}

Camera::Camera(const Vec3& position, const Vec3& rotation, float speed, float rotationSpeed)
	: m_position(position), m_rotation(rotation), m_moveSpeed(speed), m_rotationSpeed(rotationSpeed)
{
}

Camera::~Camera()
{
}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CORE FUNCTIONS											//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //

//bool Camera::Initialize()
//{
//	return true;
//}

void Camera::Update()
{
	if (!IsInvalidated())
		return;

	if (IsInvalidated(UpdateFlag::UPDATE_VECTORS))
	{
		XMFLOAT3 up = { 0.0f, 1.0f, 0.0f };
		XMFLOAT3 position = m_position;
		XMFLOAT3 lookAt = { 0.0f, 0.0f, 1.0f };

		XMVECTOR upVector = XMLoadFloat3(&up);
		XMVECTOR positionVector = XMLoadFloat3(&position);
		XMVECTOR lookAtVector = XMLoadFloat3(&lookAt);

		// PI / 180.0f
		float oneDegree = 0.0174532925f;
		float pitch = m_rotation.x * oneDegree;
		float yaw = m_rotation.y * oneDegree;
		float roll = m_rotation.z * oneDegree;

		// Create the rotation matrix from the yaw, pitch and roll values
		Mat4x4 rotationMatrix = XMMatrixRotationRollPitchYaw(pitch, yaw, roll);

		// Transform the lookAt and up vector by the rotation matrix so the view is correctly rotated at the origin
		lookAtVector = XMVector3TransformCoord(lookAtVector, rotationMatrix);
		upVector = XMVector3TransformCoord(upVector, rotationMatrix);

		// Save forward and up vectors in local variables
		XMStoreFloat3(&lookAt, lookAtVector);
		XMStoreFloat3(&up, upVector);
		m_forward = { lookAt.x, lookAt.y, lookAt.z };
		m_up = { up.x, up.y, up.z };
		
		// Translate the rotated camera position to the location of the viewer
		lookAtVector = XMVectorAdd(positionVector, lookAtVector);

		// Finally create the view matrix from the three updated vectors
		m_viewMatrix = XMMatrixLookAtLH(positionVector, lookAtVector, upVector);

		Validate(UpdateFlag::UPDATE_VECTORS);
		Invalidate(UpdateFlag::UPDATE_RIGHT);
	}

	if (IsInvalidated(UpdateFlag::UPDATE_RIGHT))
	{
		// Calculate right vector and save in local variable
		Vec3 upForRight = { 0.0f, 1.0f, 0.0f };
		if (m_allowRoll)
			upForRight = m_up;

		m_right = Vec3::Cross(upForRight, m_forward);
		m_right.Normalize();

		Validate(UpdateFlag::UPDATE_RIGHT);
	}
}

//void Camera::Render()
//{
//}

// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PUBLIC VIRTUAL FUNCTIONS								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
void Camera::MoveForward(double deltaTime, float scale)
{
	m_position += m_forward * (m_moveSpeed * scale * deltaTime);
	Invalidate(UpdateFlag::UPDATE_VECTORS);
}

void Camera::MoveRight(double deltaTime, float scale)
{
	m_position += m_right * (m_moveSpeed * scale * deltaTime);
	Invalidate(UpdateFlag::UPDATE_VECTORS);
}

void Camera::MoveUp(double deltaTime, float scale)
{
	m_position += m_up * (m_moveSpeed * scale * deltaTime);
	Invalidate(UpdateFlag::UPDATE_VECTORS);
}

void Camera::Rotate(double deltaTime, const Vec3& rotation)
{
	m_rotation += (rotation * deltaTime * m_rotationSpeed);
	if		(m_rotation.x > 89.0f)		m_rotation.x = 89.0f;
	else if (m_rotation.x < -89.0f)		m_rotation.x = -89.0f;
	if		(m_rotation.y < -360.0f)	m_rotation.y += 360.0f;
	else if (m_rotation.y > 360.0f)		m_rotation.y -= 360.0f;
	Invalidate(UpdateFlag::UPDATE_VECTORS);
}


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	CLASS API												//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	GETTERS & SETTERS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	STATIC CLASS API										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PROTECTED VIRTUAL FUNCTIONS								//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PROTECTED FUNCTIONS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //


// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //
//	PRIVATE FUNCTIONS										//
// ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** ** //

