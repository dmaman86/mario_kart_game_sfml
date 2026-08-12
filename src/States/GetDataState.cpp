#include "GetDataState.h"
#include "Pictures.h"
#include "Fonts.h"
#include "Sounds.h"
#include <thread>
#include <chrono>
#include "RaceStatesBase.h"
#include "CareerMenu.h"

GetDataState::GetDataState(MarioKart::GameDataRef& data): m_data( data ),
                                                         m_background(Pictures::instance().getTexture(Pictures::menuBackground)),
                                                         m_drivers(),
                                                         m_back(Pictures::MenuButtons1),
                                                         m_playerText(Fonts::instance().getFont()),
                                                         m_title_get_name(Fonts::instance().getFont()),
                                                         m_choose_drive(Fonts::instance().getFont()),
                                                         m_save_data(false),
                                                         m_send_data(false),
                                                         m_effectTime(0.0f),
                                                         m_save(Pictures::MenuButtons1),
                                                         m_click(Sounds::instance().getSoundBuffer(Sounds::click))
{

}

void GetDataState::Init()
{
    sf::Vector2u textureSize, windowSize;
    windowSize = m_data->window->getSize();
    textureSize = Pictures::instance().getTexture(Pictures::menuBackground).getSize();

    m_background.setScale({(float)windowSize.x / textureSize.x,
                          (float)windowSize.y / textureSize.y});

    initTexts(windowSize);

    m_save.setTextureInRect(PositionButtons::save);
    m_save.setInOrigin();
    m_save.setInPosition(sf::Vector2f(float(windowSize.x) * 0.5f,
                                      (float(windowSize.y / 2.f)) + windowSize.y * 240.f / DimensionWindow::HEIGHT));

    m_playerText.setFont(Fonts::instance().getFont());
    m_playerText.setCharacterSize(50);
    m_playerText.setFillColor(sf::Color::Red);
    centerOrigin(m_playerText);
    m_playerText.setPosition(sf::Vector2f(float(windowSize.x) / 2.5f, (float(windowSize.y / 2.f)) + windowSize.y * 80.f / DimensionWindow::HEIGHT));

    m_back.setCallback([this](){
        m_data->stateStack.RemoveState();
    });
    initVectorSpritesOffline(windowSize);

    m_playerText.setString("_");

    m_click.setBuffer(Sounds::instance().getSoundBuffer(Sounds::click));
    setVolume();
    m_back.setTextureInRect(PositionButtons::back);
}

void GetDataState::initVectorSpritesOffline(const sf::Vector2u & windowSize)
{
    size_t j = 0;
    for(size_t i{0}; i < m_data->user.getMaxDrivers(); i++, j += 5)
    {
        auto button = std::make_shared<Button>(m_data->user.getDrive(i));
        button->setTextureInRect(PositionDrive::start);
        button->setIntoScale(5, 5);
        button->setInPosition(sf::Vector2f(windowSize.x * float(96 + ( j * 24 )) / DimensionWindow::WIDTH,
            float(windowSize.y / 2) - windowSize.y * 160.f / DimensionWindow::HEIGHT));
        m_drivers.emplace_back(button);
    }
}

void GetDataState::HandleEvent(const sf::Event & event)
{
    if (event.is<sf::Event::TextEntered>())
    {
        // if get text from keyboard
        if (auto unicode = event.getIf<sf::Event::TextEntered>()->unicode; unicode < SpecialKeyboard::MAX)
        {
            inputLogic(int(unicode));
        }
    }

    if(event.is<sf::Event::MouseButtonPressed>())
    {
        m_click.play();
        auto location = m_data->window->mapPixelToCoords(
                event.getIf<sf::Event::MouseButtonPressed>()->position);

        if (auto res = m_back.validGlobalBound(location); res)
            m_back.updateIfSelected(res);
        else
        {
            for(size_t i{0}; i < m_drivers.size(); i++)
            {
                auto& driver = m_drivers[i];
                if(auto resDriv = driver->validGlobalBound(location); resDriv)
                {
                    driver->updateIfSelected(resDriv);
                    m_user_sprite = driver->getName();
                    driver->setTextureInRect(PositionDrive::select);
                    resetOtherDrivers(i);
                }
            }
        }
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter))
    {
        m_click.play();
        if(m_save_data)
        {
            std::string name = std::string(m_playerInput.toAnsiString());
            name.erase(std::remove(name.begin(), name.end(), '\n'), name.end());
            std::string sprite = m_user_sprite;
            sprite.erase(std::remove(sprite.begin(), sprite.end(), '\n'), sprite.end());
            m_data->user.setName(name );
            m_data->user.setSprite(sprite);
            m_send_data = true;
        }
    }
}

void GetDataState::resetOtherDrivers(size_t index)
{
    for(size_t i{0}; i < m_drivers.size(); i++)
    {
        if( i != index)
            m_drivers[i]->setTextureInRect(PositionDrive::start);
    }
}

void GetDataState::Update(const float dt)
{
    if(!m_playerInput.toAnsiString().empty() && !m_user_sprite.empty())
        m_save_data = true;

    if(m_save_data)
    {
        m_effectTime += (float)dt;
        if(m_effectTime >= 0.5f)
        {
            m_save_data = !m_save_data;
            m_effectTime = 0.0f;
        }
    }
    if( m_send_data )
    {
        m_data->stateStack.AddState(StateStack::StateRef(new CareerMenu(m_data)), false);
    }
    if (m_back.getIfSelected())
    {
        m_back.initCallback();
    }
}

void GetDataState::Draw()
{
    sf::RenderWindow& window = *m_data->window;

    window.draw(m_background);
    window.draw(m_back);
    if(!m_send_data)
    {
        window.draw(m_choose_drive);
        window.draw(m_title_get_name);
        window.draw(m_playerText);

        for( auto driver : m_drivers )
            window.draw(*driver.get());

        if(m_save_data)
            window.draw(m_save);
    }
}

void GetDataState::Resume()
{
    m_send_data = false;
    m_save_data = false;
    m_save.resetIfSelected();
    m_back.resetIfSelected();
    setVolume();
}

// private functions
void GetDataState::centerOrigin(sf::Text& text)
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({std::floor(bounds.position.x + bounds.size.x / 2.f),
                   std::floor(bounds.position.y + bounds.size.y / 2.f)});
}

void GetDataState::inputLogic(int charTyped)
{
    if (charTyped != SpecialKeyboard::DELETE_KEY &&
        charTyped != SpecialKeyboard::ENTER_KEY &&
        charTyped != SpecialKeyboard::ESCAPE_KEY)
    {
        m_playerInput += static_cast<char>(charTyped);

        if (m_playerInput.getSize() < m_limit)
            m_playerText.setString(m_playerInput);
    }
    else if (charTyped == SpecialKeyboard::DELETE_KEY)
    {
        if (m_playerInput.getSize() > 0)
            deleteLastChar();
        m_playerText.setString(m_playerInput + "_");
    }
}

void GetDataState::deleteLastChar()
{
    sf::String tempString = "";

    for (int i = 0; i < m_playerInput.getSize() - 1; i++)
        tempString += m_playerInput[i];

    m_playerInput = tempString;
    m_playerText.setString(m_playerInput);

}

void GetDataState::setVolume()
{
    if (m_data->user.getIfSound())
        m_click.setVolume(100);
    else
        m_click.setVolume(0);

}

void GetDataState::initTexts(const sf::Vector2u& windowSize)
{
    initText(m_title_get_name, "Please enter your name",
             sf::Color(76, 0, 153));
    m_title_get_name.setPosition(sf::Vector2f(float(windowSize.x / (unsigned)2.5),
                                              float(windowSize.y / 2u) + windowSize.y * 16.f / DimensionWindow::HEIGHT));

    initText(m_choose_drive, "Select Drive", sf::Color(76, 0, 153));
    m_choose_drive.setPosition(sf::Vector2f(windowSize.x / 2.f,
                                            (windowSize.y / 2.f) - windowSize.y * 240.f / DimensionWindow::HEIGHT));
}

void GetDataState::initText(sf::Text & text, const std::string& name_text, const sf::Color& color)
{
    text.setString(name_text);
    text.setFillColor(color);
    text.setOutlineColor(sf::Color::White);
    text.setCharacterSize(50);
    text.setOrigin({text.getLocalBounds().size.x / 2,
                               text.getLocalBounds().size.y / 2});
}