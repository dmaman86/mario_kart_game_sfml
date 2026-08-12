#include "Mode7Renderer.h"
#include "Pictures.h"
#include "MacrosGameTools.h"

//============================ Constructors ===================================
Mode7Renderer::Mode7Renderer(std::string const& file,
	unsigned int width, unsigned int height, float theta, float FOV)
	: m_sprite(m_texture)
{
	setScreen(width, height);
	loadImage(file);
	m_projection.configureFOV(FOV);
	m_projection.setTheta(theta);
}

//========================== Public functions =================================
void Mode7Renderer::setTheta(const float theta)
{
	m_projection.setTheta(theta);
}

//=============================================================================
void Mode7Renderer::UpdateImg
(std::map<std::pair<float, float>, std::shared_ptr<GameObj>>& vec
	, const Camera& camera)
{
	sf::Vector2u screen_c;
	Vec2 world_c;
	const unsigned int H_half = m_projection.getHalfHeight();
	const unsigned int screenHeight = m_projection.getScreenHeight();
	const unsigned int screenWidth = m_projection.getScreenWidth();

	for (screen_c.y = H_half + 1; screen_c.y < screenHeight; screen_c.y++)
		for (screen_c.x = 0; screen_c.x < screenWidth; screen_c.x++)
		{
			if (m_projection.project(world_c, screen_c.x, screen_c.y, camera, m_imageWidth, m_imageHeight))
			{
				m_imageTransformed.setPixel(screen_c, sf::Color::Black);
			}
			else
			{
				m_imageTransformed.setPixel(screen_c,
					m_image.getPixel({ (unsigned int)world_c.x, (unsigned int)world_c.y }));
			}
		}

	for (auto& d : vec)
	{
		auto placement = m_projection.projectObject(Vec2{ d.first.first, d.first.second }, camera);
		d.second->setInAngle(placement.visible);
		if (placement.visible)
		{
			d.second->setPosition({ placement.screenPos.x * MODE7_SCALE.x,
				placement.screenPos.y * MODE7_SCALE.y });
			d.second->setScale({ placement.scale, placement.scale });
			d.second->setOpacity(placement.opacity);
		}
	}
}

//=============================================================================
const sf::Sprite& Mode7Renderer::getSprite()
{
	m_texture.update(m_imageTransformed);
	m_texture.setSmooth(true);
	m_sprite.setTexture(m_texture, true);
	m_sprite.setScale(MODE7_SCALE);
	return m_sprite;
}

//========================== Private functions =================================
void Mode7Renderer::setScreen(const unsigned int width, const unsigned int height)
{
	m_projection.configureScreen(width, height);
	m_imageTransformed.resize({ width, height }, sf::Color::Black);
	(void)m_texture.resize({ width, height });
}

//=============================================================================
void Mode7Renderer::loadImage(const std::string& file)
{
	m_image = Pictures::instance().getMapTex(file);
	auto size = m_image.getSize();
	m_imageWidth = size.x;
	m_imageHeight = size.y;
}
