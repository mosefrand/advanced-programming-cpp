#ifndef MAP_HPP
#define MAP_HPP 

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <map>
#include <memory>
#include "Tile.hpp"
#include "Plant.hpp"
#include "Toolbar.hpp"

using namespace std;

class Map {
public:
    Map();

    float getTileSize() const { return tileSize_; }
    void Update(float deltaTime);
    void Draw(sf::RenderWindow& window);
    const Tile* GetTile(int r, int c) const;

    bool AddPlant(int gridX, int gridY, ToolType seedType);
    void RemovePlant(int gridX, int gridY);

    Plant* GetPlant(int gridX, int gridY);
private:
    void LoadTextures();
    void GenerateMap();

    float tileSize_;

    map<string, sf::Texture> textureMap_;
    vector<vector<Tile>> tiles_;

    std::vector<std::shared_ptr<Plant>> plants_;
};

#endif
