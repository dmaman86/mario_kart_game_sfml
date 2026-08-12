#include "PlayerOnline.h"
#include "Pictures.h"

//================================= Constructor ==================================
PlayerOnline::PlayerOnline(const std::string& sprite,
                           const sf::Vector2f& loc,
                           const sf::Vector2f& pos)
	: PlayerBase::PlayerBase(Pictures::instance().getTexture(sprite), loc, pos)
{
	this->sprite().setTextureRect(DRIVER_RECT);
	this->sprite().setOrigin({float(this->sprite().getTextureRect().size.x / 2),
					   float(this->sprite().getTextureRect().size.y / 2)});
	this->sprite().scale(STANDART_SCALE);
}
