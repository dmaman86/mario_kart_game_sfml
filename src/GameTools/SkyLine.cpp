#include "SkyLine.h"
#include "Pictures.h"
#include "Macros.h"
#include "MacrosGameTools.h"

//================== Conctructor =======================
SkyLine::SkyLine(const std::string& str) :
	m_back(Pictures::instance().getTexture(str.substr(0, str.find('.')) + SKY_B_PNG)),
	m_front(Pictures::instance().getTexture(str.substr(0, str.find('.')) + SKY_F_PNG))
{
	 m_back.setTextureRect(SKY_LINE_RECT);
	 m_back.setScale(SKY_LINE_SCALE);
	 m_back.setPosition({0.f, float(DimensionWindow::HEIGHT / TEN)});

	 m_front.setTextureRect(SKY_LINE_RECT);
	 m_front.setScale(SKY_LINE_SCALE);
	 m_front.setPosition({0.f, float(DimensionWindow::HEIGHT / TEN)});
}

//=============================================================================
 void SkyLine::Update(const bool lock,const float force)
 {
	 if (!lock && force) {

		 auto s_f = m_front.getTextureRect();
		 auto s_b = m_back.getTextureRect();

		 if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
		 {
			 s_f.position.x += TWO;
			 s_b.position.x += ONE;
		 }
		 else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
			 if (s_f.position.x <= TEN)
			 {
				 s_f.position.x = MIDDLE_SKY_FRONT;
				 s_b.position.x = MIDDLE_SKY_BACK;
			 }
			 s_f.position.x -= TWO;
			 s_b.position.x -= ONE;
		 }
		 s_f.position.x %= SIZE_SKY_FRONT;
		 s_b.position.x %= SIZE_SKY_BACK;

		 m_front.setTextureRect(s_f);
		 m_back.setTextureRect(s_b);
	 }
 }
//=============================================================================
