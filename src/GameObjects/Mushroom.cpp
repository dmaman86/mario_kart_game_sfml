#include "Mushroom.h"
#include "Pictures.h"
#include "Sounds.h"

//=========================== Constructor ===================================
Mushroom::Mushroom() 
	: StaticObject(Pictures::instance().getTexture(Pictures::misc)) 
{
	sprite().setTextureRect(MUSHROOM_RECT);
	sprite().setOrigin({float(sprite().getTextureRect().size.x / 2),
					   float(sprite().getTextureRect().size.y / 2)});

	setSound(Sounds::instance().getSoundBuffer(Sounds::boost));
}

