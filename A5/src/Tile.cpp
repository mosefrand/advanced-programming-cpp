#include "Tile.hpp"

Tile::Tile(float x, float y, float size, char type, const sf::Texture& texture)
    : type_(type)
{
    sprite_.setTexture(texture);

    float scaleX = size / sprite_.getLocalBounds().width;
    float scaleY = size / sprite_.getLocalBounds().height;
    sprite_.setScale(scaleX, scaleY);

    sprite_.setPosition(x, y);

    const auto& config = Setting::TILE_TYPES.at(type_);
    walkable_ = config.walkable;
    plantable_ = config.plantable;
    fillable_ = config.fillable;
}

void Tile::Draw(sf::RenderWindow& window) {
    window.draw(sprite_);
}
