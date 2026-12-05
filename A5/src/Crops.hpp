#ifndef CROPS_HPP
#define CROPS_HPP

#include "Plant.hpp"
#include "settings.hpp"
#include <iostream>

class Pumpkin : public Plant {
public:
    Pumpkin(int x, int y) : Plant(x, y) {
        texture_.loadFromFile("../assets/textures/pumpkin.png");
        witheredTexture_.loadFromFile("../assets/textures/pumpkin_withered.png");
        sprite_.setTexture(texture_);

        const auto& data = Setting::PLANT_TYPES.at(Setting::PLANT_PUMPKIN);
        
        price_ = data.price;
        growthStages_ = data.growthStages;
        stageTime_ = data.stageTime;
        dryoutTime_ = data.dryoutTime;
        profit_ = data.profit;
        persistent_ = data.persistent;
        
        UpdateSprite();
    }
};

class Melon : public Plant {
public:
    Melon(int x, int y) : Plant(x, y) {
        texture_.loadFromFile("../assets/textures/melon.png");
        witheredTexture_.loadFromFile("../assets/textures/melon_withered.png");
        sprite_.setTexture(texture_);

        const auto& data = Setting::PLANT_TYPES.at(Setting::PLANT_BLUE_MELON);

        price_ = data.price;
        growthStages_ = data.growthStages;
        stageTime_ = data.stageTime;
        dryoutTime_ = data.dryoutTime;
        profit_ = data.profit;
        persistent_ = data.persistent;

        UpdateSprite();
    }
};

class Pineapple : public Plant {
public:
    Pineapple(int x, int y) : Plant(x, y) {
        texture_.loadFromFile("../assets/textures/pineapple.png");
        witheredTexture_.loadFromFile("../assets/textures/pineapple_withered.png");
        sprite_.setTexture(texture_);

        const auto& data = Setting::PLANT_TYPES.at(Setting::PLANT_PINEAPPLE);

        price_ = data.price;
        growthStages_ = data.growthStages;
        stageTime_ = data.stageTime;
        dryoutTime_ = data.dryoutTime;
        profit_ = data.profit;
        persistent_ = data.persistent;

        UpdateSprite();
    }
};

class Wheat : public Plant {
public:
    Wheat(int x, int y) : Plant(x, y) {
        texture_.loadFromFile("../assets/textures/wheat.png");
        witheredTexture_.loadFromFile("../assets/textures/wheat_withered.png");
        sprite_.setTexture(texture_);

        const auto& data = Setting::PLANT_TYPES.at(Setting::PLANT_WHEAT);

        price_ = data.price;
        growthStages_ = data.growthStages;
        stageTime_ = data.stageTime;
        dryoutTime_ = data.dryoutTime;
        profit_ = data.profit;
        persistent_ = data.persistent;

        UpdateSprite();
    }
};

#endif
