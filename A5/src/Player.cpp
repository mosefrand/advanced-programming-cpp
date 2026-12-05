#include "Player.hpp"
#include <iostream>
#include <cmath>

Player::Player() {
    texture_.loadFromFile("../assets/textures/main_character.png");
    sprite_.setTexture(texture_);

    frameSize_.x = texture_.getSize().x / 4;
    frameSize_.y = texture_.getSize().y / 4;

    sprite_.setTextureRect(sf::IntRect(0, 0, frameSize_.x, frameSize_.y));

    float scale = 40.0f / frameSize_.x;
    sprite_.setScale(scale, scale);

    float spriteHeight = frameSize_.y * scale; 
    float heightOffset = spriteHeight - 48.0f;

    gridX_ = Setting::PLAYER_START_X;
    gridY_ = Setting::PLAYER_START_Y;

    float xOffset = (48.0f - (frameSize_.x * scale)) / 2.0f;

    sprite_.setPosition(
            gridX_ * 48.0f + xOffset,
            gridY_ * 48.0f - heightOffset
        );
    currentFrame_ = 0;
    animationTimer_ = 0.0f;
    currentRow_ = 0;
    moveCooldown_ = 0.0f;
}

void Player::HandleInput(sf::Keyboard::Key key, const Map& map) {
    if (moveCooldown_ > 0) return;

    int dx = 0;
    int dy = 0;

    if (key == sf::Keyboard::W) {
        dy = -1;
        currentRow_ = 2;
    }
    else if (key == sf::Keyboard::S) {
        dy = 1;
        currentRow_ = 0;
    }
    else if (key == sf::Keyboard::A) {
        dx = -1;
        currentRow_ = 3;
    }
    else if (key == sf::Keyboard::D) {
        dx = 1;
        currentRow_ = 1;
    }

    if (dx != 0 || dy != 0) {
        int nextX = gridX_ + dx;
        int nextY = gridY_ + dy;

        const Tile* targetTile = map.GetTile(nextY, nextX);

        if (targetTile->IsWalkable()) {
            gridX_ = nextX;
            gridY_ = nextY;

            float spriteHeight = frameSize_.y * sprite_.getScale().y;
            float heightOffset = spriteHeight - 48.0f;
            float xOffset = (48.0f - (frameSize_.x * sprite_.getScale().x)) / 2.0f;

            sprite_.setPosition(
                gridX_ * 48.0f + xOffset,
                gridY_ * 48.0f - heightOffset
            );

            currentFrame_ = (currentFrame_ + 1) % 4;
            UpdateAnimation(currentRow_);

            moveCooldown_ = 0.15f;
        } else {
            UpdateAnimation(currentRow_);
            moveCooldown_ = 0.15;
        }
    }
}

void Player::Update(float deltaTime) {
    if (moveCooldown_ > 0)
        moveCooldown_ -= deltaTime;
}

void Player::UpdateAnimation(int row) {
    int left = currentFrame_ * frameSize_.x;
    int top = row * frameSize_.y;
    sprite_.setTextureRect(sf::IntRect(left, top, frameSize_.x, frameSize_.y));
}

void Player::Draw(sf::RenderWindow& window) {
    window.draw(sprite_);
}
