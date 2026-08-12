#pragma once
#include <SFML/Graphics.hpp>
#include "Vec2.h"

/*
	Minimap : draws the flat, undistorted map image (the same source image
	Mode7Renderer samples from) plus the driver's own sprite as a marker at
	the player's world position. Pure presentation - no domain math beyond
	the world->image-pixel scale that Camera already uses.
*/
class Minimap
{

public:
	Minimap(const sf::Image& mapImage, const sf::Texture& driverTexture);

	void draw(sf::RenderTarget& target, const Vec2& playerWorldPos) const;

private:
	sf::Texture m_mapTexture;
	sf::Sprite m_mapSprite;
	sf::Sprite m_markerSprite;

}; // end Minimap
