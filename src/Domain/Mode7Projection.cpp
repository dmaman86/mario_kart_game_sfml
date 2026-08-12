#include "Mode7Projection.h"
#include "Trig.h"
#include <cmath>

namespace {
	const float PIE = 3.141592f;
	const float DEG_360 = 360.f;

	// Object-visibility distance cutoffs. MAX_OBJ_DIS raised well past the
	// original 25 so objects are visible from far away (as small, faded-in
	// specks) instead of only appearing once the player is nearly on top of
	// them; the screen-bounds check in projectObject() still naturally hides
	// anything outside the projected view.
	const float MIN_OBJ_DIS = 0.5f;
	const float MAX_OBJ_DIS = 100.f;
	const float SCREEN_TO_2D = 8.f;
	const float OBJECT_SCREEN_SCALE = 30.f;
	// Objects fade in over this outer band instead of popping in at MAX_OBJ_DIS.
	const float FADE_START_DIS = 70.f;
}

//=============================================================================
void Mode7Projection::configureScreen(unsigned int width, unsigned int height)
{
	m_screenWidth = width;
	m_screenHeight = height;
	m_H_half = height / 2u;
	m_W_half = width / 2u;
}

//=============================================================================
void Mode7Projection::configureFOV(float angle)
{
	m_FOV = angle;
	m_D = m_H_half / std::tan(m_FOV * PIE / DEG_360);
}

//=============================================================================
void Mode7Projection::setTheta(float theta)
{
	m_cosinus = domain::cosDegrees(theta);
	m_sinus = domain::sinDegrees(theta);
}

//=============================================================================
bool Mode7Projection::project(Vec2& worldOut, unsigned int screenX, unsigned int screenY,
	const Camera& camera, unsigned int imageWidth, unsigned int imageHeight) const
{
	float dis_y = (float)m_H_half - (float)screenY;
	float dis_x = (float)screenX - (float)m_W_half;
	float depth = m_D * camera.getY() / dis_y;
	float dis = camera.getY() * dis_x / dis_y;

	worldOut.x = camera.getX() - (dis * m_cosinus) - (depth * m_sinus);
	worldOut.y = camera.getZ() - (dis * m_sinus) + (depth * m_cosinus);

	return (worldOut.x < 0.f || worldOut.y < 0.f ||
		worldOut.x >= (float)imageWidth || worldOut.y >= (float)imageHeight);
}

//=============================================================================
// Algebraic inverse of project(): solves the same rotation system for
// (dis, depth) given a world point, then recovers the screen coordinate.
// The rotation matrix [[-cos,-sin],[-sin,cos]] is its own inverse (det = -1),
// verified numerically against project() via round-trip before this was wired in.
Mode7Projection::ObjectPlacement Mode7Projection::projectObject(const Vec2& worldPos, const Camera& camera) const
{
	ObjectPlacement result{};

	float dx = worldPos.x - camera.getX();
	float dy = worldPos.y - camera.getZ();

	float dis = -m_cosinus * dx - m_sinus * dy;
	float depth = -m_sinus * dx + m_cosinus * dy;

	float cameraLength = std::sqrt(dx * dx + dy * dy) / SCREEN_TO_2D;
	bool inDistanceRange = cameraLength >= MIN_OBJ_DIS && cameraLength <= MAX_OBJ_DIS;

	if (depth == 0.f || !inDistanceRange)
	{
		result.visible = false;
		return result;
	}

	float screenY = (float)m_H_half - (m_D * camera.getY() / depth);
	float screenX = (float)m_W_half + (dis * m_D / depth);

	bool inScreenBounds = screenX >= 0.f && screenX < (float)m_screenWidth &&
		screenY > (float)m_H_half && screenY < (float)m_screenHeight;

	result.screenPos = { screenX, screenY };
	result.scale = OBJECT_SCREEN_SCALE / cameraLength;
	result.visible = inScreenBounds;

	if (cameraLength > FADE_START_DIS)
	{
		float fade = 1.f - (cameraLength - FADE_START_DIS) / (MAX_OBJ_DIS - FADE_START_DIS);
		result.opacity = fade < 0.f ? 0.f : (fade > 1.f ? 1.f : fade);
	}

	return result;
}
