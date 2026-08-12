#include "Banana.h"
#include "Pictures.h"
#include "Sounds.h"

//================================ Constructor ================================
Banana::Banana() : 
	StaticObject(Pictures::instance().getTexture(Pictures::misc))
{
	sprite().setTextureRect(BANANA_RECT);
	sprite().setOrigin({float(sprite().getTextureRect().size.x / 2),
					   float(sprite().getTextureRect().size.y / 2)});

	setSound(Sounds::instance().getSoundBuffer(Sounds::banana));
}

