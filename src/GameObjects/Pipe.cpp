#include "Pictures.h"
#include "Pipe.h"

//================================ Constructor ================================
Pipe::Pipe(): 
	StaticObject(Pictures::instance().getTexture(Pictures::misc)){

	sprite().setTextureRect(PIPE_RECT);
    sprite().setOrigin({float(sprite().getTextureRect().size.x/2),
					   float(sprite().getTextureRect().size.y/2)});
}
