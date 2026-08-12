#include "HostState.h"
#include "Pictures.h"
#include "Fonts.h"
#include "CareerMenu.h"
#include <iostream>

//========================== Constructor =========================
HostState::HostState(MarioKart::GameDataRef & data): m_data( data ),
                                                     m_background(Pictures::instance().getTexture(Pictures::menuBackground)),
                                                     m_title(Fonts::instance().getFont()),
                                                     m_createGame(Fonts::instance().getFont()),
                                                     m_selected(false),
                                                     m_maps(),
                                                     m_nextState(false),
                                                     m_effectTime(0.0f),
                                                     m_pressEnter(false),
                                                     m_type_info(),
                                                     m_options_offline()
{
    initOptionsOffline();
}

//========================== Constructor =========================
HostState::HostState(MarioKart::GameDataRef & data, const std::string& state): m_data( data ),
                                                                               m_background(Pictures::instance().getTexture(Pictures::menuBackground)),
                                                                               m_title(Fonts::instance().getFont()),
                                                                               m_createGame(Fonts::instance().getFont()),
                                                                               m_selected(false),
                                                                               m_maps(),
                                                                               m_nextState(false),
                                                                               m_effectTime(0.0f),
                                                                               m_pressEnter(false),
                                                                               m_type_info(state),
                                                                               m_options_offline()
{
    initOptionsOffline();
}

//========================= Init section ======================================
void HostState::Init()
{
    sf::Vector2u textureSize;
    m_windowSize = m_data->window->getSize();
    textureSize = Pictures::instance().getTexture(Pictures::menuBackground).getSize();

    m_background.setScale({(float)m_windowSize.x / textureSize.x,
                          (float)m_windowSize.y / textureSize.y});

    m_back = std::make_shared<Button>(Pictures::MenuButtons1);
    m_back->setTextureInRect(PositionButtons::back);
    m_back->setCallback([this](){
        m_data->stateStack.RemoveState();
    });

    initTitlesTexts();
    createMaps();
}

//============================== Handle Event ==================================
void HostState::HandleEvent(const sf::Event & event)
{
    if(event.is<sf::Event::MouseButtonPressed>())
    {
        auto location = m_data->window->mapPixelToCoords(
                event.getIf<sf::Event::MouseButtonPressed>()->position);

        if (m_back->validGlobalBound(location))
            m_back->initCallback();
        else
        {
            for( auto & map : m_maps )
            {
                if(map.second->m_rect.getGlobalBounds().contains(location))
                {
                    m_data->user.setMapGame(map.second->map_name);
                    map.second->m_rect.setOutlineColor(sf::Color::Blue);
                    map.second->selected = !map.second->selected;
                    resetOutLineColor(map.first);
                    break;
                }
            }
        }
    }

    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter) && m_selected)
        m_pressEnter = true;
}

//================================= Update =====================================
void HostState::Update(const float dt)
{
    for( auto & map : m_maps )
    {
        if(map.second->selected)
            m_selected = true;
    }
    if(m_selected)
    {
        m_effectTime += (float)dt;
        if(m_effectTime >= 0.5f)
        {
            m_selected = !m_selected;
            m_effectTime = 0.0f;
        }
    }
    if(m_pressEnter)
    {
        m_options_offline[m_type_info]();
    }
}

//================================= Draw =====================================
void HostState::Draw()
{
    sf::RenderWindow& window = *m_data->window;

    window.draw(m_background);
    window.draw(*m_back.get());
    window.draw(m_title);

    for(auto map : m_maps)
    {
        window.draw(map.second->m_rect);
        window.draw(map.second->map_name_tex);
    }

    if(m_selected)
        window.draw(m_createGame);
}

//================================= Resume =====================================
void HostState::Resume()
{
    m_validConnection = false;
    m_selected = false;
    m_nextState = false;
    m_pressEnter = false;
    for(auto& map : m_maps)
        map.second->selected = false;
}

//========================= Private Functions ================================
void HostState::initTitlesTexts()
{
    m_title.setString("Select Map");
    m_title.setFillColor(sf::Color(76, 0, 153));
    m_title.setCharacterSize(70);
    m_title.setPosition({float(m_windowSize.x / 2) - m_windowSize.x * 240.f / DimensionWindow::WIDTH,
        float(m_windowSize.y / 2) - m_windowSize.y * 240.f / DimensionWindow::HEIGHT});

    m_createGame.setString("Press Enter to continue");
    m_createGame.setFillColor(sf::Color(76, 0, 153));
    m_createGame.setCharacterSize(50);
    m_createGame.setOrigin({m_createGame.getLocalBounds().size.x / 2,
                           m_createGame.getLocalBounds().size.y / 2});
    m_createGame.setPosition(sf::Vector2f(float(m_windowSize.x * 0.5f),
                                          float(m_windowSize.y / 2) + m_windowSize.y * 240.f / DimensionWindow::HEIGHT));
    m_createGame.setOutlineColor(sf::Color::White);
    m_createGame.setOutlineThickness(5.f);
}

//=============================================================================
void HostState::createMaps()
{
    auto rainbow = std::make_shared<Map>();
    rainbow->map_name = Pictures::rainbow_road;
    rainbow->map_name_tex.setString(rainbow->map_name.substr(0,
                                               rainbow->map_name.find('.')));

    auto donut = std::make_shared<Map>();
    donut->map_name = Pictures::donut_plains_1;
    donut->map_name_tex.setString(donut->map_name.substr(0,
                                               donut->map_name.find('.')));

    auto ghost = std::make_shared<Map>();
    ghost->map_name = Pictures::ghost_valley;
    ghost->map_name_tex.setString(ghost->map_name.substr(0,
                                               ghost->map_name.find('.')));

    m_maps[MapNames::RainBow] = rainbow;
    m_maps[MapNames::Donut] = donut;
    m_maps[MapNames::Ghost] = ghost;

    const float uiScale = float(m_windowSize.x) / DimensionWindow::WIDTH;
    const float boxSize = 150.f * uiScale;
    const float gap = 120.f * uiScale;
    const float totalWidth = m_maps.size() * boxSize + (m_maps.size() - 1) * gap;
    const float startX = (float(m_windowSize.x) - totalWidth) / 2.f;

    size_t index = 0;
    for(auto it = m_maps.begin(); it != m_maps.end(); it++, index++)
    {
        float x = startX + float(index) * (boxSize + gap);
        initTexture(it->second->tex, it->second->map_name);
        initRectangleShape(it->second->m_rect, it->second->tex, x);
        initText(it->second->map_name_tex, x + boxSize / 2.f, it->second->m_rect);
        it->second->selected = false;
    }
}

//=============================================================================
void HostState::initTexture(sf::Texture& tex, const std::string& map_name)
{
    tex = sf::Texture();
    (void)tex.loadFromImage(Pictures::instance().getMapTex(map_name));
}

//=============================================================================
void HostState::initRectangleShape(sf::RectangleShape& rect, sf::Texture& tex, float x)
{
    const float uiScale = float(m_windowSize.x) / DimensionWindow::WIDTH;
    rect = sf::RectangleShape();
    rect.setSize(sf::Vector2f(150.f * uiScale, 150.f * uiScale));
    rect.setTexture(&tex);
    rect.setPosition({x, float(m_windowSize.y) * 0.28f});
    rect.setOutlineThickness(5.f);
}

//=============================================================================
void HostState::initText(sf::Text& text, float boxCenterX, const sf::RectangleShape& rect)
{
    text.setCharacterSize(unsigned(24.f * (float(m_windowSize.x) / DimensionWindow::WIDTH)));
    text.setFillColor(sf::Color::Red);
    text.setOutlineThickness(5.f);
    text.setOrigin({text.getLocalBounds().size.x / 2.f, 0.f});
    text.setPosition({boxCenterX, rect.getPosition().y + rect.getGlobalBounds().size.y + m_windowSize.y * 20.f / DimensionWindow::HEIGHT});
}

//=============================================================================
void HostState::resetOutLineColor(MapNames index)
{
    for(auto it = m_maps.begin(); it != m_maps.end(); it++)
    {
        if(it->first != index)
            it->second->m_rect.setOutlineColor(sf::Color::White);
    }
}

//=============================================================================
void HostState::initOptionsOffline()
{
    m_options_offline["CoinRace"] = [this](){
        m_data->stateStack.AddState(StateStack::StateRef( new CoinRace(m_data)),
                                    false);
    };
    m_options_offline["DriftKingRace"] = [this](){
        m_data->stateStack.AddState(StateStack::StateRef( new DriftKingRace(m_data)),
                                    false);
    };
    m_options_offline["TimeRace"] = [this](){
        m_data->stateStack.AddState(StateStack::StateRef( new TimeRace(m_data)),
                                    false);
    };
}