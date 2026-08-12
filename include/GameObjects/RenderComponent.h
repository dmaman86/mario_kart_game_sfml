#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <optional>
#include <cstdint>

/*
	RenderComponent : the only piece of GameObj's hierarchy that is allowed
	to know about SFML's presentation types. GameObj composes this instead
	of inheriting sf::Drawable/sf::Transformable directly.
*/
class RenderComponent : public sf::Drawable, public sf::Transformable {

public:
	explicit RenderComponent(const sf::Texture& tex) : m_sprite(tex) {}

	sf::Sprite& sprite() { return m_sprite; }
	const sf::Sprite& sprite() const { return m_sprite; }
	sf::FloatRect getGlobalBounds() const { return m_sprite.getGlobalBounds(); }

	// alpha01: 0 = fully transparent, 1 = fully opaque.
	void setOpacity(float alpha01)
	{
		auto c = m_sprite.getColor();
		c.a = static_cast<std::uint8_t>((alpha01 < 0.f ? 0.f : (alpha01 > 1.f ? 1.f : alpha01)) * 255.f);
		m_sprite.setColor(c);
	}

	void setSound(const sf::SoundBuffer& buf) { m_sound.emplace(buf); }
	void playSound() { if (m_sound) m_sound->play(); }

private:
	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	sf::Sprite m_sprite;
	std::optional<sf::Sound> m_sound;

}; // end RenderComponent
