#pragma once
#include "Vec2.h"

/*
	GameObjEntity : pure domain state shared by every game object - world
	location and the flags gameplay/collision logic reacts to. Zero SFML,
	zero rendering. GameObj (Infrastructure-adjacent) inherits this and adds
	the render component; GameObjEntity itself knows nothing about GameObj.
*/
class GameObjEntity {

public:
	explicit GameObjEntity(const Vec2& location) : m_location(location) {}
	virtual ~GameObjEntity() = default;

	const Vec2& getLocation() const { return m_location; }
	void setLocation(const Vec2& loc) { m_location = loc; }
	bool getIsActive() const { return m_is_active; }
	void setIsActive(bool b) { m_is_active = b; }
	bool getIsInAngle() const { return m_is_in_angle; }
	void setInAngle(bool b) { m_is_in_angle = b; }

protected:
	Vec2 m_location;
	bool m_is_active = true;
	bool m_is_in_angle = false;

}; // end GameObjEntity
