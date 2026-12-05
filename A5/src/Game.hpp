#pragma once
#include <SFML/Graphics.hpp>
#include "Map.hpp"
#include "Player.hpp"
#include "Toolbar.hpp"
#include "settings.hpp"

class Game {
public:
    Game();
    void Run();

private:
    void ProcessEvents();
    void Update();
    void Render();
    
    void HandleInput(sf::Keyboard::Key key);
    void AttemptHarvest();
    void AttemptWatering();
    void AttemptPlanting(sf::Keyboard::Key key);

    sf::RenderWindow window;
    sf::View camera;
    
    Map map;
    Player player;
    Toolbar toolbar;

    sf::Clock deltaClock; 
    sf::Clock gameTimer;

    int currentCoins;
    
    const float maxWater; 
    float currentWater;
};
