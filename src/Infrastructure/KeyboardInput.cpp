#include "KeyboardInput.h"
#include <SFML/Window/Keyboard.hpp>

Controls pollKeyboardControls()
{
	Controls controls;
	controls.up = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up);
	controls.down = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down);
	controls.left = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
	controls.right = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);
	return controls;
}
