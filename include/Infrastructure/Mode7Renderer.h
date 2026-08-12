#pragma once
#include <SFML/Graphics.hpp>
#include <map>
#include <memory>
#include <string>
#include "Mode7Projection.h"
#include "Camera.h"
#include "GameObj.h"

/*
	Mode7Renderer : SFML-facing adapter around Mode7Projection. Owns the
	image/texture/sprite and drives per-pixel background rendering plus
	per-object placement. The only place in the Mode7 pipeline that
	touches SFML - everything else lives in Domain/Mode7Projection.
*/
class Mode7Renderer
{

public:
	//=============  Constructor  ===============
	Mode7Renderer(std::string const&, unsigned int, unsigned int, float, float);

	//===========  Public functions  ============
	void setTheta(const float theta);
	void UpdateImg(std::map<std::pair<float, float>,
		std::shared_ptr<GameObj>>&, const Camera&);
	const sf::Sprite& getSprite();
	const sf::Image& getMapImage() const { return m_image; }

private:
	//============  Private members  =============
	Mode7Projection m_projection;
	unsigned int m_imageWidth = 0, m_imageHeight = 0;
	sf::Image m_image, m_imageTransformed;
	sf::Texture m_texture;
	sf::Sprite m_sprite;

	//===========  Private functions  ============
	void setScreen(const unsigned int width, const unsigned int height);
	void loadImage(const std::string& file);

}; // end Mode7Renderer
