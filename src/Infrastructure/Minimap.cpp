#include "Minimap.h"
#include "MacrosGameObj.h"

namespace {
	// World/board units -> map image pixel units. Matches Camera::InitCamera's
	// own SCREEN_TO_2D scale, since the marker must land in the same pixel
	// space as the map image this class draws.
	const float SCREEN_TO_2D = 8.f;
	// DRIVER_RECT (33x33) read at native size would be nearly invisible once
	// the whole 1024x1024 map is shrunk into a small minimap box - scale it
	// up in world-space so it still reads as an icon.
	const float MARKER_SCALE = 2.f;
}

Minimap::Minimap(const sf::Image& mapImage, const sf::Texture& driverTexture) :
	m_mapTexture(mapImage),
	m_mapSprite(m_mapTexture),
	m_markerSprite(driverTexture)
{
	m_markerSprite.setTextureRect(DRIVER_RECT);
	m_markerSprite.setOrigin({DRIVER_RECT.size.x / 2.f, DRIVER_RECT.size.y / 2.f});
	m_markerSprite.setScale({MARKER_SCALE, MARKER_SCALE});
}

void Minimap::draw(sf::RenderTarget& target, const Vec2& playerWorldPos) const
{
	target.draw(m_mapSprite);

	sf::Sprite marker = m_markerSprite;
	marker.setPosition({playerWorldPos.x * SCREEN_TO_2D, playerWorldPos.y * SCREEN_TO_2D});
	target.draw(marker);
}
