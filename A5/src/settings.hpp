#ifndef CONFIG_HPP_INCLUDED
#define CONFIG_HPP_INCLUDED

#include <string>
#include <map>
#include <vector>

namespace Setting
{

    const int TARGET_COINS = 500;  // Win condition
    const int INITIAL_COINS = 100; // Starting money
    const int TOTAL_TIME = 120;    // Total time in seconds
    const int WATERING_CAN_CAPACITY = 5;
    
    // Standard Tiles
    const std::string KEY_GRASS = "grass";
    const std::string KEY_ROAD  = "road";
    const std::string KEY_POND  = "pond";

    // Wall Variants
    const std::string KEY_WALL_COMBINED = "wall_combined";
    const std::string KEY_WALL_MIDDLE   = "wall_middle";
    const std::string KEY_WALL_LEFT     = "wall_left";
    const std::string KEY_WALL_RIGHT    = "wall_right";
    const std::string KEY_WALL_UP       = "wall_up";
    const std::string KEY_WALL_CORNER   = "wall_corner";

    //
    // ============================
    //  Map & Tile Configuration
    // ============================
    //

    // Tile Character Codes (Used in the map grid)
    const char TILE_GRASS = 'G';
    const char TILE_WALL  = 'W';
    const char TILE_POND  = 'P';
    const char TILE_ROAD  = 'R';

    struct TileConfig
    {
        bool walkable;  // 1 = player can walk
        bool plantable; // 1 = player can plant
        bool fillable;  // 1 = can fill watering can
    };

    const std::map<char, TileConfig> TILE_TYPES = {
        {TILE_GRASS, {1, 1, 0}},
        {TILE_WALL,  {0, 0, 0}},
        {TILE_POND,  {0, 0, 1}},
        {TILE_ROAD,  {1, 0, 0}}
    };

    // Map Dimensions
    const int MAP_ROWS = 18;
    const int MAP_COLS = 32;

    const int PLAYER_START_X = 5;
    const int PLAYER_START_Y = 5;

    // Default Map Layout
    const std::vector<std::string> DEFAULT_MAP = {
        "WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW",
        "WGGGWPPPPPRRRRRRRRRRRRRRRRGGGGGW",
        "WGGGWPPPPPRRRRRRRRRRRRRRRRGGGGGW",
        "WGGGWRRRRRRRRRRRRRRRRRRRRRRRRGGW",
        "WGGGGRRRRRRRRRRRRRRRRRRRRRRRRGGW",
        "WGGGGRRRRRWWWWWWRRRRWWWWWWRRRGGW",
        "WGGGGRRRRRPPPPPPRRRRPPPPPPRRRGGW",
        "WWWWWRRRRRPPPPPPRRRRPPPPPPRRRGGW",
        "WPPPRRRRRRPPPPPPRRRRPPPPPPRRRGGW",
        "WPPPRRRRRRPPPPPPRRRRPPPPPPRRRGGW",
        "WWWWWRRRRRWWWWWWRRRRWWWWWWRRRGGW",
        "WGGGGRRRRRRRRRRRRRRRRRRRRRRRRGGW",
        "WGGGGRRRRRRRRRRRRRRRRRRRRRRRRGGW",
        "WGGGGWWWWWWRRRWWWWWWRRRWRRRWWWWW",
        "WGGGGGGGGGWRRRWGGGGGGGGWRRRGGGGW",
        "WGGGGGGGGGWRRRWGGGGGGGGWRRRGGGGW",
        "WGGGGGGGGGWRRRWGGGGGGGGWRRRGGGGW",
        "WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW"
    };

    //
    // ============================
    //  Plant Configuration
    // ============================
    //

    const std::string PLANT_PUMPKIN    = "pumpkin";
    const std::string PLANT_BLUE_MELON = "blue_melon";
    const std::string PLANT_PINEAPPLE  = "pineapple";
    const std::string PLANT_WHEAT      = "wheat";

    struct PlantConfig
    {
        int price;
        int growthStages; 
        int stageTime;    
        int dryoutTime;   
        int profit;
        int persistent; 
    };

    const std::map<std::string, PlantConfig> PLANT_TYPES = {
        {PLANT_PUMPKIN,    {30, 4, 7, 15, 25, 0}},
        {PLANT_BLUE_MELON, {25, 3, 6, 12, 22, 0}},
        {PLANT_PINEAPPLE,  {50, 5, 7, 20, 35, 1}},
        {PLANT_WHEAT,      {0, 2, 3, 7, 13, 0}}
    };

    //
    // ============================
    //  File Paths
    // ============================
    //
    const std::string FONT_PATH  = "../assets/fonts/pixel.ttf";
    const std::string MUSIC_PATH = "../assets/audio/background.ogg";

    // Standard Tile Textures
    const std::map<char, std::string> TILE_TEXTURE_PATHS = {
        {TILE_GRASS, "../assets/textures/grass.png"},
        {TILE_WALL,  "../assets/textures/wall.png"},
        {TILE_POND,  "../assets/textures/pond.png"},
        {TILE_ROAD,  "../assets/textures/road.png"}
    };

    // Specific Wall Variant Textures
    const std::map<std::string, std::string> WALL_TEXTURES = {
        {KEY_WALL_COMBINED, "../assets/textures/wall_combined.png"},
        {KEY_WALL_MIDDLE,   "../assets/textures/wall_middle.png"},
        {KEY_WALL_LEFT,     "../assets/textures/wall_left.png"},
        {KEY_WALL_RIGHT,    "../assets/textures/wall_right.png"},
        {KEY_WALL_UP,       "../assets/textures/wall_up.png"},
        {KEY_WALL_CORNER,   "../assets/textures/wall_corner.png"}
    };
}

#endif // CONFIG_HPP_INCLUDED
