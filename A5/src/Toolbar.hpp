#ifndef TOOLBAR_HPP
#define TOOLBAR_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "settings.hpp"

using namespace std;

enum ToolType {
    TOOL_SICKLE = 0,
    TOOL_WATERING_CAN = 1,
    TOOL_SEEDS_PUMPKIN = 2,
    TOOL_SEEDS_MELON = 3,
    TOOL_SEEDS_PINEAPPLE = 4,
    TOOL_SEEDS_WHEAT = 5,

    TOOL_NONE = -1
};

class Toolbar {
public:
    Toolbar();

    void HandleInput(sf::Keyboard::Key key);

    void Draw(sf::RenderWindow& window);

    ToolType GetSelectedTool() const;

private:
    int selectedSlot_;
    const int SLOT_COUNT = 6;
    const float SLOT_SIZE = 60.0f;
    const float PADDING = 10.0f;

    sf::Texture texSickle_;
    sf::Texture texFullCan_;
    sf::Texture texEmptyCan_;
    sf::Texture texPumpkin_;
    sf::Texture texMelon_;
    sf::Texture texPineapple_;
    sf::Texture texWheat_;

    vector<sf::Sprite> icons_;
};

#endif
