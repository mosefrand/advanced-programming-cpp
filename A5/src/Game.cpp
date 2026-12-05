#include "Game.hpp"
#include <iostream>

using namespace sf;

Game::Game() : 
    window(VideoMode(1080, 720), "Stardew Valley Clone"),
    currentCoins(Setting::INITIAL_COINS),
    maxWater(Setting::WATERING_CAN_CAPACITY),
    currentWater(Setting::WATERING_CAN_CAPACITY)
{
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(true);

    float mapW = Setting::MAP_COLS * 48.0f;
    float mapH = Setting::MAP_ROWS * 48.0f;
    camera.reset(FloatRect(0, 0, mapW, mapH));
    window.setView(camera);

    std::cout << "GAME START! Money: " << currentCoins << "\n";
}

void Game::Run() {
    while (window.isOpen()) {
        ProcessEvents();
        Update();
        Render();
    }
}

void Game::ProcessEvents() {
    Event event;
    while (window.pollEvent(event)) {
        if (event.type == Event::Closed) window.close();
        if (event.type == Event::KeyPressed) HandleInput(event.key.code);
    }
}

void Game::HandleInput(Keyboard::Key key) {
    player.HandleInput(key, map);
    toolbar.HandleInput(key);

    if (key == Keyboard::Num0) AttemptHarvest();
    else if (key == Keyboard::Num1) AttemptWatering();
    else if (key >= Keyboard::Num2 && key <= Keyboard::Num5) AttemptPlanting(key);
}

void Game::AttemptHarvest() {
    int x = player.GetGridX();
    int y = player.GetGridY();
    Plant* p = map.GetPlant(x, y);
    
    if (p && (p->IsFullyGrown() || p->IsWithered())) {
        int profit = p->IsWithered() ? 0 : p->GetProfit();
        bool remove = p->Harvest();
        
        currentCoins += profit;
        std::cout << "Harvested! + " << profit << "\n";
        
        if (remove) map.RemovePlant(x, y);
    }
}

void Game::AttemptWatering() {
    int x = player.GetGridX();
    int y = player.GetGridY();

    bool nearPond = false;
    if (map.GetTile(y + 1, x) && map.GetTile(y + 1, x)->IsFillable()) nearPond = true;
    if (map.GetTile(y - 1, x) && map.GetTile(y - 1, x)->IsFillable()) nearPond = true;
    if (map.GetTile(y, x + 1) && map.GetTile(y, x + 1)->IsFillable()) nearPond = true;
    if (map.GetTile(y, x - 1) && map.GetTile(y, x - 1)->IsFillable()) nearPond = true;

    if (nearPond) {
        currentWater = maxWater;
        std::cout << "Watering Can Refilled!\n";
    } else if (currentWater > 0) {
        Plant* p = map.GetPlant(x, y);
        if (p) {
            p->Water();
            currentWater--;
            std::cout << "Plant Watered. Water left: " << currentWater << "\n";
        }
    } else {
        std::cout << "Watering Can Empty!\n";
    }
}

void Game::AttemptPlanting(Keyboard::Key key) {
    ToolType tool = toolbar.GetSelectedTool();
    int cost = 0;
    
    if (tool == TOOL_SEEDS_PUMPKIN) cost = Setting::PLANT_TYPES.at(Setting::PLANT_PUMPKIN).price;
    else if (tool == TOOL_SEEDS_MELON) cost = Setting::PLANT_TYPES.at(Setting::PLANT_BLUE_MELON).price;
    else if (tool == TOOL_SEEDS_PINEAPPLE) cost = Setting::PLANT_TYPES.at(Setting::PLANT_PINEAPPLE).price;
    else if (tool == TOOL_SEEDS_WHEAT) cost = Setting::PLANT_TYPES.at(Setting::PLANT_WHEAT).price;

    if (currentCoins >= cost) {
        if (map.AddPlant(player.GetGridX(), player.GetGridY(), tool)) {
            currentCoins -= cost;
            std::cout << "Planted! Coins left: " << currentCoins << "\n";
        }
    } else {
        std::cout << "Not enough money!\n";
    }
}

void Game::Update() {
    float dt = deltaClock.restart().asSeconds();
    
    if (gameTimer.getElapsedTime().asSeconds() > Setting::TOTAL_TIME) {
        std::cout << "--- TIME IS UP ---\n";
        window.close();
    }

    player.Update(dt);
    map.Update(dt);
    toolbar.UpdateWaterIcon(currentWater > 0);
}

void Game::Render() {
    window.clear();
    
    window.setView(camera);
    map.Draw(window);
    player.Draw(window);
    
    toolbar.Draw(window);
    
    window.display();
}
