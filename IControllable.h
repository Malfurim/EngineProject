#pragma once

#include "EngineMath.h"

class IControllable
{
public:
	virtual ~IControllable() = default;

	virtual void MoveForward(double deltaTime, float scale = 1.0f) = 0;
	virtual void MoveRight(double deltaTime, float scale = 1.0f) = 0;
	virtual void MoveUp(double deltaTime, float scale = 1.0f) = 0;
	virtual void Rotate(double deltaTime, const Vec3& rotation) = 0;

	void MoveBackward(double deltaTime) { MoveForward(deltaTime, -1.0f); }
	void MoveLeft(double deltaTime) { MoveRight(deltaTime, -1.0f); }
	void MoveDown(double deltaTime) { MoveUp(deltaTime, -1.0f); }
};