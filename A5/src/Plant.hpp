#ifndef PLANT_HPP
#define PLANT_HPP

#include <SFML/Graphics.hpp>

class Plant {
public:
    Plant(int gridX, int gridY);

    virtual void Water();
    virtual void Update(float deltaTime);
    virtual void Draw(sf::RenderWindow& window);

    int GetGridX() const { return gridX_; }
    int GetGridY() const { return gridY_; }

    bool IsFullyGrown() const;
    bool IsWithered() const { return state_ == WITHERED; }

    int GetPrice() const { return price_; }
    int GetProfit() const { return profit_; }
    bool IsPersistent() const { return persistent_ == 1; }
    
    bool Harvest();

protected:
    enum State {
        GROWING,
        NEEDS_WATER,
        WITHERED,
        RIPE
    };

    int gridX_, gridY_;

    int price_;         
    int growthStages_;
    int stageTime_;     
    int dryoutTime_;    
    int profit_;        
    int persistent_;

    int currentStage_; 
    int maxStages_;

    float timer_;

    State state_;
    bool isWatered_;
    
    sf::Texture texture_;
    sf::Sprite sprite_;
    sf::Texture witheredTexture_;

    void UpdateSprite();
};

#endif
