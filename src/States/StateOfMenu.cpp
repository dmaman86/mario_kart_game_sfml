#include "StateOfMenu.h"
#include "Pictures.h"
#include "Sounds.h"
#include "Macros.h"

StateOfMenu::StateOfMenu(MarioKart::GameDataRef data) :
    m_background(Pictures::instance().getTexture(Pictures::menuBackground)),
    m_logo(Pictures::instance().getTexture(Pictures::MenuButtons1)),
    m_click(Sounds::instance().getSoundBuffer(Sounds::click))
{
    InitOfMenu(data);
}

void StateOfMenu::InitOfMenu(MarioKart::GameDataRef data)
{
    sf::Vector2u textureSize;
    m_windowSize = data->window->getSize();
    //background
    textureSize = Pictures::instance().getTexture(Pictures::menuBackground).getSize();
    m_background.setScale({(float)m_windowSize.x / textureSize.x,
        (float)m_windowSize.y / textureSize.y});

    m_back = std::make_shared<Button>(Pictures::MenuButtons1);
    m_back->setTextureInRect(PositionButtons::back);

    //sound
    m_logo.setTextureRect(sf::IntRect({0, 410}, {250, 63}));
    m_logo.setOrigin({m_logo.getGlobalBounds().size.x / 2.f, m_logo.getGlobalBounds().size.y /2.f });
    m_logo.setPosition({float(m_windowSize.x / 2), float(m_windowSize.y / 2) + m_windowSize.y * 296.f / DimensionWindow::HEIGHT});
}

void StateOfMenu::setVolume(bool sound)
{
    m_soundOn = sound;
}
