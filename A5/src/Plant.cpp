#include "Plant.hpp"
#include <iostream>

Plant::Plant(int gridX, int gridY) {
    gridX_ = gridX;
    gridY_ = gridY;
    
    currentStage_ = 0;
    growthStages_ = 4;
    stageTime_ = 5.0f;
    dryoutTime_ = 10.0f;
    profit_ = 0;
    persistent_ = 0;
    price_ = 0;
    timer_ = 0.0f;
    state_ = GROWING;
    isWatered_ = false;
}

void Plant::Water() {
    if (state_ == NEEDS_WATER) {
        isWatered_ = true;
        sprite_.setColor(sf::Color(180, 180, 255));
    }
}

void Plant::Update(float deltaTime) {
    if (state_ == WITHERED || state_ == RIPE) return;

    if (state_ == GROWING) {
        timer_ += deltaTime;
        
        if (timer_ >= stageTime_) {
            timer_ = 0.0f;
            state_ = NEEDS_WATER;
            sprite_.setColor(sf::Color(255, 255, 255)); 
        }
    }

    else if (state_ == NEEDS_WATER) {
        timer_ += deltaTime;

        if (isWatered_) {
            currentStage_++;
            isWatered_ = false;
            
            if (currentStage_ >= maxStages_) {
                state_ = RIPE;
                sprite_.setColor(sf::Color::White);
            } else {
                state_ = GROWING;
                timer_ = 0.0f;
                sprite_.setColor(sf::Color::White);
            }
            UpdateSprite();
            return;
        }

        if (timer_ >= dryoutTime_) {
            state_ = WITHERED;
            sprite_.setTexture(witheredTexture_);
            sprite_.setColor(sf::Color::White);

            UpdateSprite();
        }
    }
}

bool Plant::Harvest() {
    if (state_ == WITHERED) return true;
    
    if (state_ != RIPE) return false; 

    if (persistent_ == 1) {
        currentStage_ = 0; 
        state_ = GROWING;
        timer_ = 0.0f;
        isWatered_ = false;

        sprite_.setTexture(texture_);
        sprite_.setColor(sf::Color::White);

        UpdateSprite();
        return false;
    }
    return true;
}

void Plant::UpdateSprite() {
    const sf::Texture* currentTex = sprite_.getTexture(); 
    
    int totalFrames = growthStages_ + 1; 
    
    int frameW = currentTex->getSize().x / totalFrames;
    int frameH = currentTex->getSize().y;

    int spriteIndex = currentStage_;
    if (spriteIndex >= totalFrames) spriteIndex = totalFrames - 1;

    sprite_.setTextureRect(sf::IntRect(spriteIndex * frameW, 0, frameW, frameH));
    
    float targetSize = 48.0f;
    float scaleX = 1.0f;
    float scaleY = 1.0f;

    if (frameW > targetSize || frameH > targetSize) {
        float factorW = targetSize / (float)frameW;
        float factorH = targetSize / (float)frameH;
        float finalScale = (factorW < factorH) ? factorW : factorH;
        scaleX = finalScale;
        scaleY = finalScale;
    }
    sprite_.setScale(scaleX, scaleY);

    float scaledHeight = frameH * scaleY;
    float scaledWidth  = frameW * scaleX;
    float offsetX = (48.0f - scaledWidth) / 2.0f;
    float offsetY = 48.0f - scaledHeight;

    sprite_.setPosition(gridX_ * 48.0f + offsetX, gridY_ * 48.0f + offsetY);
}

void Plant::Draw(sf::RenderWindow& window) {
    window.draw(sprite_);

    if (state_ == NEEDS_WATER) {
        float timeLeft = dryoutTime_ - timer_;
        float percentage = timeLeft / dryoutTime_;
        if (percentage < 0) percentage = 0;

        sf::RectangleShape bg(sf::Vector2f(40.0f, 4.0f));
        bg.setPosition(gridX_ * 48.0f + 4, gridY_ * 48.0f + 2);
        bg.setFillColor(sf::Color(0, 0, 0, 150));

        sf::RectangleShape bar(sf::Vector2f(40.0f * percentage, 4.0f));
        bar.setPosition(gridX_ * 48.0f + 4, gridY_ * 48.0f + 2);

        if (percentage > 0.5f) bar.setFillColor(sf::Color::Green);
        else if (percentage > 0.25f) bar.setFillColor(sf::Color::Yellow);
        else bar.setFillColor(sf::Color::Red);

        window.draw(bg);
        window.draw(bar);
    }
}
bool Plant::IsFullyGrown() const {
    return state_ == RIPE;
}
