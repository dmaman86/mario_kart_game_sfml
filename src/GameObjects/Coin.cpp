#include "Coin.h"
#include "Pictures.h"
#include "Sounds.h"

// static definition
int Coin::m_num_coins = 0;
int Coin::m_num_collected = 0;
// const animation
const auto ANIMATION_TIME = 0.2f;

//========================== Constructor / Destructor =========================
Coin::Coin() :
	StaticObject(Pictures::instance().getTexture(Pictures::misc))
	,m_animation(Pictures::instance().getCoinAnim(),
                 sprite(),
                 ANIMATION_TIME,
                 true,
                 (unsigned int)(Pictures::instance().getCoinAnim().size()))
{
	sprite().setTextureRect(COIN_RECT);
	sprite().setOrigin({float(sprite().getTextureRect().size.x / 2),
		float(sprite().getTextureRect().size.y / 2)});

	setSound(Sounds::instance().getSoundBuffer(Sounds::coin));

	++m_num_coins;
}
//=============================================================================
Coin::~Coin()
{
	--m_num_coins;
	m_num_collected = 0;
}