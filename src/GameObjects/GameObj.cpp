#include <iostream>
#include "GameObj.h"
#include "Utilities.h"

//================================= Constructors ==============================
GameObj::GameObj(const sf::Texture& tex, const sf::Vector2f& loc, const sf::Vector2f& pos) :
    GameObjEntity(Vec2{ pos.x, pos.y }),
    m_render(tex)
{
	m_render.sprite().setPosition(loc);
}

//=============================================================================
const bool GameObj::collisionWith(const GameObj& obj) const
{
	return obj.m_render.getGlobalBounds().findIntersection(this->m_render.getGlobalBounds()).has_value()
		&& (calcLength( obj.m_render.sprite().getPosition(), this->m_render.sprite().getPosition())
				< COLLISION_DIS );
}

//=============================================================================
void GameObj::draw(sf::RenderTarget& target) const
{
	if (getIsActive())
		target.draw(m_render);
}
