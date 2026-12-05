#ifndef TILE_HPP
#define TILE_HPP
#include <SFML/Graphics.hpp>
#include "settings.hpp"

class Tile {
public:
    Tile(float x, float y, float size, char type, const sf::Texture& texture);

    void Draw(sf::RenderWindow& window);

    bool IsWalkable() const { return walkable_; };
    bool IsPlantable() const { return plantable_; };
    bool IsFillable() const { return fillable_; };
    
private:
    sf::Sprite sprite_;
    char type_;

    bool walkable_;
    bool plantable_;
    bool fillable_;
};

#endif
