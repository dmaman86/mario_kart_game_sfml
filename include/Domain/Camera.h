#pragma once
#include "Vec2.h"

/*
	Camera : represents the camera located just behind the player.
	Pure domain math - no SFML, no rendering.
*/
class Camera {

public:
	Camera() = default;

	void InitCamera(const Vec2& pos);
	void setCamera(const Vec2& pos, float angle, float y);

	float getX() const { return m_cameraX; }
	float getZ() const { return m_cameraZ; }
	float getY() const { return m_cameraY; }

private:
	float m_cameraX = 0.f, m_cameraY = 0.f, m_cameraZ = 0.f;

}; // end Camera
