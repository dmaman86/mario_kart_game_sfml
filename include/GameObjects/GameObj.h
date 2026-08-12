#pragma once
#include "Object.h"
#include "GameObjEntity.h"
#include "RenderComponent.h"
#include "MacrosGameObj.h"

/*
	GameObj : The basis of all objects in the game. Combines the pure
	GameObjEntity (Domain: location, active/in-angle flags) with a
	RenderComponent (Infrastructure: sprite, sound) - the SFML-aware part
	lives only here and in RenderComponent, never in GameObjEntity.
*/
class GameObj : public Object, public GameObjEntity {

public:

	//================ Constructor / Destructor ==================
	GameObj(const sf::Texture& tex, const sf::Vector2f&, const sf::Vector2f&);
	virtual ~GameObj() = default;

	//================= Public functions =========================
	const bool collisionWith(const GameObj& b)const;
	void draw(sf::RenderTarget& target) const;
	void playSound() { m_render.playSound(); }
	virtual void UpdateAnimation(const float) {};

	//================= get & set functions ======================
	void setScale(const sf::Vector2f& scale) { m_render.sprite().setScale(scale); }
	void setPosition(const sf::Vector2f& pos) { m_render.sprite().setPosition(pos); }
	void setOpacity(float alpha01) { m_render.setOpacity(alpha01); }

	using GameObjEntity::setLocation;
	void setLocation(const float x, const float y) { GameObjEntity::setLocation(Vec2{ x, y }); }

    const sf::Sprite& getSprite()const{return m_render.sprite();};

protected:

	// protected functions - direct sprite access for subclasses that need
	// to configure texture rect / origin / relative scale at construction
	sf::Sprite& sprite() { return m_render.sprite(); }
	void setSound(const sf::SoundBuffer& buf) { m_render.setSound(buf); }

	// protected members
	RenderComponent m_render;

};// end GameObj
