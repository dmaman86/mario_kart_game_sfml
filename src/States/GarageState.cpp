#include "GarageState.h"
#include "Pictures.h"
#include "Fonts.h"
#include "Macros.h"

GarageState::GarageState(MarioKart::GameDataRef& data): m_data(data),
                                                        StateOfMenu(data),
                                                        m_numberCoins(Fonts::instance().getFontMario()),
                                                        m_title(Fonts::instance().getFontMario()),
                                                        m_selectCar()
{
    m_soundOn = m_data->user.getIfSound();
}
//init the state 
//=============================================================
void GarageState::Init()
{
    sf::Vector2u windowSize;
    windowSize = m_data->window->getSize();
    initVectorSprites();

    createText(windowSize);

    m_back->setCallback([this](){
        m_data->stateStack.RemoveState();
    });
    m_buttons[Options::Back] = m_back;

    blockingMyPlayers();
}

//=============================================================
void GarageState::HandleEvent(const sf::Event& event)
{
    if (event.is<sf::Event::MouseButtonPressed>())
    {
        if(m_soundOn)
        m_click.play();
        auto location = m_data->window->mapPixelToCoords(
            event.getIf<sf::Event::MouseButtonPressed>()->position);

        for(auto it = m_buttons.begin(); it != m_buttons.end(); it++)
        {
            if( auto res = it->second->validGlobalBound(location); res)
            {
                it->second->updateIfSelected(res);
                resetButtons(it->first);
                break;
            }
        }

        updateColors(location);
    }
    if (event.is<sf::Event::TextEntered>())
    {
        // if press on drivers
        if (m_msg[0].second)
        {
            buyingTest(m_selectCar);
        }
    }
 
}

//update the state 
//update my coins and the driver if I'm buy
//=============================================================
void GarageState::Update(const float )
{

    setVolume(m_data->user.getIfSound());
    for( auto it = m_buttons.begin(); it != m_buttons.end(); it++)
    {
        switch (it->first)
        {
            case Options::Back:
                if(it->second->getIfSelected())
                    it->second->initCallback();
                break;
            default:
                break;
        }
    }

    m_numberCoins.setString("my coins:" + std::to_string(m_data->user.getCoins()));

    blockingMyPlayers();
}

//draw thw object
//=============================================================
void GarageState::Draw()
{
    m_data->window->draw(m_background);
    m_data->window->draw(m_logo);
    for (auto it : m_buttons)
        m_data->window->draw(*it.second.get());

    for (auto &driver : m_drivers)
    {
        m_data->window->draw(driver.second.sprite);
        m_data->window->draw(driver.second.price);
    }

    for (auto msg : m_msg)
    {
        if(msg.second)
            m_data->window->draw(msg.first);
    }
    m_data->window->draw(m_numberCoins);
    m_data->window->draw(m_title);
}

//reset the buttons
//=============================================================
void GarageState::resetButtons(Options option)
{
    for(auto it = m_buttons.begin(); it != m_buttons.end(); it++)
    {
        if(it->first != option)
            it->second->resetIfSelected();
    }
}

//create object in map of price , sprite and bool if i buy the drivers
//=============================================================
void GarageState::initVectorSprites()
{

    int i = -5;
    m_drivers.emplace(std::make_pair(Pictures::BowserDriver, driver(true, (Pictures::drivers), sf::Text(Fonts::instance().Fonts::getFontMario(), "1000"))));
    m_drivers.at(Pictures::BowserDriver).sprite.setTextureInRect(PositionDrivers::bowser);
    initDriver(m_drivers.at(Pictures::BowserDriver), i+=5);

    m_drivers.emplace(std::make_pair(Pictures::DKDriver, driver(true, (Pictures::drivers), sf::Text(Fonts::instance().Fonts::getFontMario(), "1200"))));
    m_drivers.at(Pictures::DKDriver).sprite.setTextureInRect(PositionDrivers::dk);
    initDriver(m_drivers.at(Pictures::DKDriver), i += 5);

    m_drivers.emplace(std::make_pair(Pictures::MarioDriver,  driver(true, (Pictures::drivers), sf::Text(Fonts::instance().Fonts::getFontMario(), "1300"))));
    m_drivers.at(Pictures::MarioDriver).sprite.setTextureInRect(PositionDrivers::mario);
    initDriver(m_drivers.at(Pictures::MarioDriver), i += 5);

    m_drivers.emplace(std::make_pair(Pictures::KoopaDriver,  driver(true, (Pictures::drivers), sf::Text(Fonts::instance().Fonts::getFontMario(), "1400"))));
    m_drivers.at(Pictures::KoopaDriver).sprite.setTextureInRect(PositionDrivers::koopa);
    initDriver(m_drivers.at(Pictures::KoopaDriver), i += 5);

    m_drivers.emplace(std::make_pair(Pictures::LuigiDriver,  driver(true, (Pictures::drivers), sf::Text(Fonts::instance().Fonts::getFontMario(), "1500"))));
    m_drivers.at(Pictures::LuigiDriver).sprite.setTextureInRect(PositionDrivers::luigi);
    initDriver(m_drivers.at(Pictures::LuigiDriver), i += 5);

    m_drivers.emplace(std::make_pair(Pictures::PeachDriver,  driver(true, (Pictures::drivers), sf::Text(Fonts::instance().Fonts::getFontMario(), "1600"))));
    m_drivers.at(Pictures::PeachDriver).sprite.setTextureInRect(PositionDrivers::peach);
    initDriver(m_drivers.at(Pictures::PeachDriver), i += 5);

    m_drivers.emplace(std::make_pair(Pictures::ToadDriver,   driver(true, (Pictures::drivers), sf::Text(Fonts::instance().Fonts::getFontMario(), "1700"))));
    m_drivers.at(Pictures::ToadDriver).sprite.setTextureInRect(PositionDrivers::toad);
    initDriver(m_drivers.at(Pictures::ToadDriver), i += 5);

    m_drivers.emplace(std::make_pair(Pictures::YoshiDriver,  driver(true, (Pictures::drivers), sf::Text(Fonts::instance().Fonts::getFontMario(), "1800"))));
    m_drivers.at(Pictures::YoshiDriver).sprite.setTextureInRect(PositionDrivers::yoshi);
    initDriver(m_drivers.at(Pictures::YoshiDriver), i += 5);

}

//take the pictures of the drivers
//=============================================================
void GarageState::initDriver(driver& dr,const int i)
{
    auto windowSize = m_data->window->getSize();
    float x = windowSize.x * (96.f + (float(i) * 24.f)) / DimensionWindow::WIDTH;

    dr.sprite.setInScale(3, 4);
    dr.sprite.setInPosition(sf::Vector2f(x, (dr.sprite.getWidth() / 2.f) + windowSize.y * 120.f / DimensionWindow::HEIGHT));

    dr.price.setFillColor(sf::Color::Blue);
    dr.price.setPosition({x, (dr.sprite.getWidth() / 2.f) + windowSize.y * 240.f / DimensionWindow::HEIGHT});

}
//=============================================================

void GarageState::blockingMyPlayers()
{
    for (int i = 0; i < m_data->user.getMaxDrivers(); ++i)
    {
        m_drivers.at(m_data->user.getDrive(i)).buy = false;
        m_drivers.at(m_data->user.getDrive(i)).price.setFillColor(sf::Color::Red);
    }
}


//=============================================================
void GarageState::createText(const sf::Vector2u windowSize)
{
    m_msg.emplace_back(std::pair(sf::Text(Fonts::instance().Fonts::getFontMario(), "Press Enter if you want to buy", SIZETEXT), false));
    m_msg.back().first.setFillColor(sf::Color::Blue);
    m_msg.emplace_back(std::pair(sf::Text(Fonts::instance().Fonts::getFontMario(), "The car was successfully purchased", SIZETEXT), false));
    m_msg.back().first.setFillColor(sf::Color::Green);
    m_msg.emplace_back(std::pair(sf::Text(Fonts::instance().Fonts::getFontMario(), "you do not have enough money", SIZETEXT), false));
    m_msg.back().first.setFillColor(sf::Color::Red);
    m_msg.emplace_back(std::pair(sf::Text(Fonts::instance().Fonts::getFontMario(), "your player", SIZETEXT), false));
    m_msg.back().first.setFillColor(sf::Color::Cyan);

    for (auto& msg : m_msg)
    {
        msg.first.setOutlineThickness(5.f);
        msg.first.setOrigin({msg.first.getLocalBounds().size.x / 2,
            msg.first.getLocalBounds().size.y / 2.f});
        msg.first.setPosition({windowSize.x / 2.f, windowSize.y * 400.f / DimensionWindow::HEIGHT});

    }


    m_numberCoins = sf::Text(Fonts::instance().Fonts::getFontMario(), "my coins:" + std::to_string(m_data->user.getCoins()), SIZETEXT);
    m_numberCoins.setPosition({windowSize.x * 800.f / DimensionWindow::WIDTH, windowSize.y * 100.f / DimensionWindow::HEIGHT});
    m_numberCoins.setOutlineThickness(5.f);


    m_title = sf::Text(Fonts::instance().Fonts::getFontMario(), "Choose your player", 100);
    m_title.setPosition({windowSize.x / 2.f, float(SIZETEXT)});
    m_title.setOrigin({m_title.getLocalBounds().size.x / 2,
        m_title.getLocalBounds().size.y / 2.f});
    m_title.setOutlineThickness(5.f);
}


//update color in the dreviers if i put the mouse
//=============================================================
void GarageState::updateColors(const sf::Vector2f loc)
{
    for (auto& button : m_drivers)
    {

        button.second.sprite.setFillInColor(Color::REGULARCOLOR);

        if (button.second.sprite.validGlobalBound(loc))
        {
            button.second.sprite.setFillInColor(Color::TRANSPARENCYCOLOR);
            if (!button.second.buy)
            {
                m_data->user.setSprite(button.first);
                m_msg[0].second = false;
                m_msg[1].second = false;
                m_msg[2].second = false;
                m_msg[3].second = true;
            }
            else
            {
                m_msg[0].second = true;
                m_msg[1].second = false;
                m_msg[2].second = false;
                m_msg[3].second = false;
                m_selectCar = button.first;
            }
        }
    }
}

//check if i can buy 
//=============================================================
void GarageState::buyingTest(std::string car)
{
   std::string price =(m_drivers.at(car).price.getString());
   if (std::stoi(price) <= m_data->user.getCoins())
   {
       m_msg[1].second = true;
       m_data->user.setDrive(car);
       m_data->user.setSprite(car);
       m_data->user.setCoins(m_data->user.getCoins() - std::stoi(price));
   }
   else
   {
       m_msg[2].second = true;
   }
   m_msg[0].second = false;

}


