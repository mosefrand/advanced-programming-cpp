#include "Toolbar.hpp"
#include <iostream>

Toolbar::Toolbar() {
    texSickle_.loadFromFile("../assets/textures/sickle.png");
    texFullCan_.loadFromFile("../assets/textures/watering_can_full.png");
    texEmptyCan_.loadFromFile("../assets/textures/watering_can_empty.png");

    texPumpkin_.loadFromFile("../assets/textures/pumpkin.png");
    texMelon_.loadFromFile("../assets/textures/melon.png");
    texPineapple_.loadFromFile("../assets/textures/pineapple.png");
    texWheat_.loadFromFile("../assets/textures/wheat.png");

    sf::Sprite sSickle(texSickle_);
    icons_.push_back(sSickle);

    sf::Sprite sWater(texFullCan_);
    icons_.push_back(sWater);

    std::vector<sf::Texture*> seedTextures = { 
        &texPumpkin_, 
        &texMelon_, 
        &texPineapple_, 
        &texWheat_ 
    };

    for (sf::Texture* tex : seedTextures) {
        int frameW = tex->getSize().x / 6;
        int frameH = tex->getSize().y;

        sf::Sprite s(*tex);
        s.setTextureRect(sf::IntRect(0, 0, frameW, frameH));
        
        icons_.push_back(s);
    }

    for (auto& icon : icons_) {
        float targetSize = 40.0f;
        float currentSize = icon.getGlobalBounds().width; 
        
        if (currentSize > 0) {
            float scaleFactor = targetSize / currentSize;
            icon.setScale(scaleFactor, scaleFactor);
        }
    }
}

void Toolbar::HandleInput(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Num0) selectedSlot_ = 0;
    if (key == sf::Keyboard::Num1) selectedSlot_ = 1;
    if (key == sf::Keyboard::Num2) selectedSlot_ = 2;
    if (key == sf::Keyboard::Num3) selectedSlot_ = 3;
    if (key == sf::Keyboard::Num4) selectedSlot_ = 4;
    if (key == sf::Keyboard::Num5) selectedSlot_ = 5;
}

void Toolbar::UpdateWaterIcon(bool hasWater) {
    if (hasWater) {
        icons_[1].setTexture(texFullCan_);
    } else {
        icons_[1].setTexture(texEmptyCan_);
    }
}

ToolType Toolbar::GetSelectedTool() const {
    if (selectedSlot_ == 0) return TOOL_SICKLE;
    if (selectedSlot_ == 1) return TOOL_WATERING_CAN;
    if (selectedSlot_ == 2) return TOOL_SEEDS_PUMPKIN;
    if (selectedSlot_ == 3) return TOOL_SEEDS_MELON;
    if (selectedSlot_ == 4) return TOOL_SEEDS_PINEAPPLE;
    if (selectedSlot_ == 5) return TOOL_SEEDS_WHEAT;
    return TOOL_NONE;
}

void Toolbar::Draw(sf::RenderWindow& window) {
    sf::View originalView = window.getView();
    window.setView(window.getDefaultView());

    float totalWidth = (SLOT_COUNT * SLOT_SIZE) + ((SLOT_COUNT - 1) * PADDING);
    float startX = (window.getSize().x - totalWidth) / 2.0f;
    float startY = 10.0f;

    for (int i = 0; i < SLOT_COUNT; i++) {
        sf::RectangleShape slot(sf::Vector2f(SLOT_SIZE, SLOT_SIZE));
        slot.setPosition(startX + i * (SLOT_SIZE + PADDING), startY);

        if (i == selectedSlot_) {
            slot.setFillColor(sf::Color(180, 180, 180, 255));
            slot.setOutlineThickness(4);
            slot.setOutlineColor(sf::Color::Red);
        } else {
            slot.setFillColor(sf::Color(50, 50, 50, 200));
            slot.setOutlineThickness(2);
            slot.setOutlineColor(sf::Color(200, 200, 200));
        }

        window.draw(slot);

        if (i < (int)icons_.size()) {
            sf::Sprite& icon = icons_[i];
            
            float iconW = icon.getGlobalBounds().width;
            float iconH = icon.getGlobalBounds().height;
            
            float iconX = slot.getPosition().x + (SLOT_SIZE - iconW) / 2.0f;
            float iconY = slot.getPosition().y + (SLOT_SIZE - iconH) / 2.0f;
            
            icon.setPosition(iconX, iconY);
            window.draw(icon);
        }
    }    

    window.setView(originalView);
}
