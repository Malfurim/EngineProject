#pragma once

// --- INCLUDES ---
#include "IControllable.h"
#include "EngineMath.h"

// --- CONSTANTS ---


// --- MACROS & DEFINES ---


// --- ENUMS & STRUCTS ---


// --- FORWARD DECLARATIONS ---

class Camera : public IControllable
{
private:
	enum UpdateFlag : unsigned int
	{
		UPDATE_NONE = 0,
		UPDATE_VECTORS = 1 << 0,
		UPDATE_RIGHT = 1 << 1,

		UPDATE_ALL = UPDATE_VECTORS | UPDATE_RIGHT
	};

// - INTERFACE -
public:
	// --- CONSTRUCTORS & DESTRUCTOR ---
	Camera();
	Camera(const Vec3& position, const Vec3& rotation);
	Camera(const Vec3& position, const Vec3& rotation, float moveSpeed, float rotationSpeed);
	~Camera();
	
	// --- CORE FUNCTIONS ---
	// bool Initialize();
	void Update();
	//void Render();

	// --- VIRTUAL FUNCTIONS ---
	void MoveForward(double deltaTime, float scale) override;
	void MoveRight(double deltaTime, float scale) override;
	void MoveUp(double deltaTime, float scale) override;
	void Rotate(double deltaTime, const Vec3& rotation) override;

	// --- CLASS API ---
	void EnableRoll() { if (m_allowRoll) return; m_allowRoll = true; Invalidate(UpdateFlag::UPDATE_RIGHT); }
	void DisableRoll() { if (!m_allowRoll) return; m_allowRoll = false; Invalidate(UpdateFlag::UPDATE_RIGHT); }

	// --- GETTERS & SETTERS ---
	Vec3 GetPosition() const { return m_position; }
	void SetPosition(float x, float y, float z) { m_position = { x, y, z }; Invalidate(UpdateFlag::UPDATE_VECTORS); }
	void SetPosition(Vec3 position) { m_position = position; Invalidate(UpdateFlag::UPDATE_VECTORS); }
	
	Vec3 GetRotation() const { return m_rotation; }
	void SetRotation(float x, float y, float z) { m_rotation = { x, y, z }; Invalidate(UpdateFlag::UPDATE_VECTORS); }
	void SetRotation(Vec3 rotation) { m_rotation = rotation; Invalidate(UpdateFlag::UPDATE_VECTORS); }

	Vec3 GetForward() const { return m_forward; }
	Vec3 GetRight() const { return m_right; }
	Vec3 GetUp() const { return m_up; }

	Mat4x4 GetViewMatrix() const { return m_viewMatrix; }

	float GetMoveSpeed() const { return m_moveSpeed; }
	void SetMoveSpeed(float speed) { m_moveSpeed = speed; }

	float GetRotationSpeed() const { return m_rotationSpeed; }
	void SetRotationSpeed(float speed) { m_rotationSpeed = speed; }

	// --- STATIC CLASS API ---


protected:
	// --- CONSTRUCTORS ---


	// --- VIRTUAL FUNCTIONS ---


	// --- PROTECTED FUNCTIONS ---


private:
	// --- CONSTRUCTORS ---


	// --- PRIVATE FUNCTIONS ---
	void Invalidate() { m_updateFlags = UpdateFlag::UPDATE_ALL; }
	void Invalidate(UpdateFlag flag) { m_updateFlags |= flag; }
	bool IsInvalidated() const { return m_updateFlags != UPDATE_NONE; }
	bool IsInvalidated(UpdateFlag flag) const { return (m_updateFlags & flag) != 0; }
	void Validate(UpdateFlag flag) { m_updateFlags &= ~flag; }

// - PROPERTIES -
public:
	// --- PUBLIC COMPONENT STATES ---


	// --- PUBLIC COMPONENT DATA ---


protected:
	// --- INTERNAL CONSTANTS ---


	// --- INTERNAL STRUCTS & ENUMS ---


	// --- INTERNAL COMPONENT STATES ---


	// --- INTERNAL COMPONENT DATA ---


private:
	// --- PRIVATE CONSTANTS ---


	// --- PRIVATE STRUCTS & ENUMS ---


	// --- PRIVATE COMPONENT STATES ---
	unsigned int m_updateFlags{ UpdateFlag::UPDATE_VECTORS };
	bool m_allowRoll{ false };

	// --- PRIVATE COMPONENT DATA ---
	Vec3 m_position{};
	Vec3 m_rotation{};

	Vec3 m_forward{};
	Vec3 m_right{};
	Vec3 m_up{};

	Mat4x4 m_viewMatrix{};

	float m_moveSpeed{ 0.0f };
	float m_rotationSpeed{ 0.0f };

	// --- STATIC GLOBAL STATES ---

};

