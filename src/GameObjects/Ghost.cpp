#include "Ghost.h"
#include "Pictures.h"
#include "Sounds.h"

//================================ Constructor ================================
Ghost::Ghost() : 
	StaticObject(Pictures::instance().getTexture(Pictures::misc)) 
{
	sprite().setTextureRect(sf::IntRect({182, 70}, {20, 15}));
	sprite().setOrigin({float(sprite().getTextureRect().size.x / 2),
					   float(sprite().getTextureRect().size.y / 2)});

	setSound(Sounds::instance().getSoundBuffer(Sounds::ghost));
}

