#include "Camera.h"
#include "Trig.h"

namespace {
	// Duplicated from GameTools/MacrosGameTools.h on purpose: those are mixed
	// in with render/UI constants in a header that pulls in SFML transitively.
	// These three are the only ones Camera's own math actually needs.
	const float SCREEN_TO_2D = 8.f;
	const float CAMERA_HEIGHT = -17.f;
	const float DIS_TO_PLAYER = 50.f;
}

//=============================================================================
void Camera::InitCamera(const Vec2& pos)
{
	m_cameraX = pos.x * SCREEN_TO_2D;
	m_cameraY = CAMERA_HEIGHT;
	m_cameraZ = pos.y * SCREEN_TO_2D;
}

//=============================================================================
void Camera::setCamera(const Vec2& pos, float angle, float y)
{
	m_cameraX = pos.x * SCREEN_TO_2D - DIS_TO_PLAYER * domain::sinDegrees(angle);
	m_cameraZ = pos.y * SCREEN_TO_2D + DIS_TO_PLAYER * domain::cosDegrees(angle);
	m_cameraY = y;
}
