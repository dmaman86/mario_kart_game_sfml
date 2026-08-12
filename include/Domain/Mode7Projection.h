#pragma once
#include "Vec2.h"
#include "Camera.h"

/*
	Mode7Projection : the SNES-style Mode7 perspective math (rotation + 1/distance
	divide). Pure domain code - no SFML, no image/pixel access. The renderer
	adapter (Infrastructure/Mode7Renderer) drives this per-pixel for the
	background and per-object for placement.
*/
class Mode7Projection {

public:
	void configureScreen(unsigned int width, unsigned int height);
	void configureFOV(float angle);
	void setTheta(float theta);

	// screen -> world, for the background (one call per pixel).
	// Returns true when the projected point falls outside the source image
	// (matches the original calcInAngle contract: true = out of bounds/black).
	bool project(Vec2& worldOut, unsigned int screenX, unsigned int screenY,
		const Camera& camera, unsigned int imageWidth, unsigned int imageHeight) const;

	struct ObjectPlacement {
		Vec2 screenPos;
		float scale = 0.f;
		float opacity = 1.f; // 0 = just entering range (faded out), 1 = fully opaque
		bool visible = false;
	};

	// world -> screen, for placing game objects. O(1): the algebraic inverse
	// of project(), so it replaces the old per-pixel proximity scan.
	ObjectPlacement projectObject(const Vec2& worldPos, const Camera& camera) const;

	unsigned int getHalfHeight() const { return m_H_half; }
	unsigned int getScreenHeight() const { return m_screenHeight; }
	unsigned int getScreenWidth() const { return m_screenWidth; }

private:
	unsigned int m_screenWidth = 0, m_screenHeight = 0, m_H_half = 0, m_W_half = 0;
	float m_FOV = 0.f, m_D = 0.f, m_cosinus = 0.f, m_sinus = 0.f;

}; // end Mode7Projection
