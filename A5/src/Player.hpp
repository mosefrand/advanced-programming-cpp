#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <SFML/Graphics.hpp>
#include "Map.hpp"
#include "settings.hpp"

class Player {
public:
    Player();

    void HandleInput(sf::Keyboard::Key key, const Map& map);
    void Update(float deltaTime);
    void Draw(sf::RenderWindow& window);

    int GetGridX() const { return gridX_; }
    int GetGridY() const { return gridY_; }

    sf::Vector2f GetPosition() const { return sprite_.getPosition(); }
private:
    sf::Texture texture_;
    sf::Sprite sprite_;

    int gridX_, gridY_;

    void UpdateAnimation(int row);

    sf::Vector2i frameSize_;
    int currentFrame_;
    int currentRow_;
    float animationTimer_;

    float moveCooldown_;
};

#endif
