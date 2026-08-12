#include "MenuState.h"
#include "Pictures.h"
#include "helpState.h"
#include "SettingsState.h"
#include "CareerState.h"
#include <iostream>
#include "Macros.h"


const sf::Vector2f SIZELOGO(360, 200);

// Fractions of the DimensionWindow::WIDTH/HEIGHT design resolution, scaled to
// the actual window size at Init() time - adapts if the window is resized.
static sf::Vector2f relPos(const sf::Vector2u& windowSize, float designX, float designY)
{
	return { windowSize.x * designX / DimensionWindow::WIDTH,
		windowSize.y * designY / DimensionWindow::HEIGHT };
}



MenuState::MenuState(MarioKart::GameDataRef& data) :m_data(data),
                                                    m_buttons(),
                                                    m_background(Pictures::instance().getTexture(Pictures::menuBackground)),
                                                    m_click(Sounds::instance().getSoundBuffer(Sounds::click)),
                                                    m_showExtra(false),
                                                    m_rect_logo()
{
    setVolume();
}

void MenuState::Init()
{
    sf::Vector2u textureSize, windowSize;
    windowSize = m_data->window->getSize();
    textureSize = Pictures::instance().getTexture(Pictures::menuBackground).getSize();

    m_background.setTexture(Pictures::instance().getTexture(Pictures::menuBackground));
    m_background.setScale({(float)windowSize.x / textureSize.x,
                          (float)windowSize.y / textureSize.y});

    m_rect_logo.setTexture(&Pictures::instance().getTexture(Pictures::marioLogo));
    m_rect_logo.setSize(SIZELOGO);
    m_rect_logo.setOrigin({m_rect_logo.getGlobalBounds().size.x / 2,
                          m_rect_logo.getGlobalBounds().size.y / 2});
    m_rect_logo.setPosition(relPos(windowSize, 576, 124));


    auto buttonLetPlay = std::make_shared<Button>(Pictures::MenuButtons1);
    buttonLetPlay->setTextureInRect(PositionButtons::letPlay);
    buttonLetPlay->setInPosition(relPos(windowSize, 80, 280));

    auto buttonSettings = std::make_shared<Button>(Pictures::MenuButtons1);
    buttonSettings->setTextureInRect(PositionButtons::settings);
    buttonSettings->setInPosition(relPos(windowSize, 80, 360));
    buttonSettings->setCallback([this](){
        m_data->stateStack.AddState(StateStack::StateRef(new SettingsState(m_data)), false);
    });

    auto buttonHelp = std::make_shared<Button>(Pictures::MenuButtons1);
    buttonHelp->setTextureInRect(PositionButtons::help);
    buttonHelp->setInPosition(relPos(windowSize, 80, 440));
    buttonHelp->setCallback([this](){
        m_data->stateStack.AddState(StateStack::StateRef(new helpState(m_data)), false);
    });
    m_button_carer = std::make_shared<Button>(Pictures::MenuButtons1);
    m_button_carer->setTextureInRect(PositionButtons::carer);
    m_button_carer->setInPosition(relPos(windowSize, 880, 280));
    m_button_carer->setCallback([this](){
        m_data->stateStack.AddState(StateStack::StateRef(new CareerState(m_data)), false);
    });

    m_buttons[Options::Help] = buttonHelp;
    m_buttons[Options::Settings] = buttonSettings;
    m_buttons[Options::LetPlay] = buttonLetPlay;

    m_click.setBuffer(Sounds::instance().getSoundBuffer(Sounds::click));

    stopMusic();
}

void MenuState::HandleEvent(const sf::Event& event)
{
    if (event.is<sf::Event::MouseButtonPressed>())
    {
        if(m_onSound)
            m_click.play();
        auto location = m_data->window->mapPixelToCoords(
            event.getIf<sf::Event::MouseButtonPressed>()->position);

        if(m_showExtra)
        {
            if(m_button_carer->validGlobalBound(location))
                m_button_carer->initCallback();
        }

        for(auto it = m_buttons.begin(); it != m_buttons.end(); it++)
        {
            if(it->second->validGlobalBound(location))
            {
                if(it->first == Options::LetPlay)
                    m_showExtra = true;
                else
                    it->second->initCallback();
            }
        }
    }
    if (event.is<sf::Event::MouseMoved>())
    {
        auto location = m_data->window->mapPixelToCoords(
            event.getIf<sf::Event::MouseMoved>()->position);

		updateColors(location);
    }
}

void MenuState::updateColors(const sf::Vector2f& loc)
{
    for(auto it = m_buttons.begin(); it != m_buttons.end(); it++)
    {
        it->second->setFillInColor(Color::REGULARCOLOR);
        if(it->second->validGlobalBound(loc))
            it->second->setFillInColor(Color::TRANSPARENCYCOLOR);
    }

    m_button_carer->setFillInColor(Color::REGULARCOLOR);

    if(m_button_carer->validGlobalBound(loc))
    {
        m_button_carer->setFillInColor(Color::TRANSPARENCYCOLOR);
    }
}

void MenuState::Update(const float)
{
    setVolume();
}

void MenuState::Draw()
{
	m_data->window->draw(m_background);
	m_data->window->draw(m_rect_logo);

	for(auto it = m_buttons.begin(); it != m_buttons.end(); it++)
        m_data->window->draw(*it->second.get());

	if(m_showExtra)
    {
	    m_data->window->draw(*m_button_carer.get());
    }
}

void MenuState::Resume()
{
    setVolume();
    m_showExtra = false;
}

void MenuState::stopMusic()
{
    if(m_data->user.getIfMusic())
        m_data->menuMusic.play();
    else
        m_data->menuMusic.stop();
    
}

void MenuState::setVolume()
{
    m_onSound = m_data->user.getIfSound();
}
