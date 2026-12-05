#include "Map.hpp"
#include "Crops.hpp"
#include "settings.hpp"
#include <iostream>

Map::Map() {
    tileSize_ = 48.0f;
    LoadTextures();
    GenerateMap();
}

void Map::LoadTextures() {
    sf::Texture texture;

    for (auto const& [charKey, path] : Setting::TILE_TEXTURE_PATHS) {
        if (charKey == Setting::TILE_WALL)
            continue;
        texture.loadFromFile(path);
        if (charKey == Setting::TILE_GRASS)
            textureMap_[Setting::KEY_GRASS] = texture;

        else if (charKey == Setting::TILE_ROAD)
            textureMap_[Setting::KEY_ROAD] = texture;

        else if (charKey == Setting::TILE_POND)
            textureMap_[Setting::KEY_POND] = texture;
        
    }

    for (auto const& [key, path] : Setting::WALL_TEXTURES) {
        texture.loadFromFile(path);
        textureMap_[key] = texture;
    }
}

void Map::GenerateMap() {
    tiles_.resize(Setting::MAP_ROWS);

    for (int r = 0; r < Setting::MAP_ROWS; r++) {
        for (int c = 0; c < Setting::MAP_COLS; c++) {

            char type = Setting::DEFAULT_MAP[r][c];

            float x = c * tileSize_;
            float y = r * tileSize_;

            string texKey;

            if (type == Setting::TILE_GRASS) {
                texKey = Setting::KEY_GRASS;
            }
            else if (type == Setting::TILE_ROAD) {
                texKey = Setting::KEY_ROAD;
            }
            else if (type == Setting::TILE_POND) {
                texKey = Setting::KEY_POND;
            }
            else if (type == Setting::TILE_WALL) {
                bool up = (r > 0 && Setting::DEFAULT_MAP[r - 1][c] == Setting::TILE_WALL);
                bool down = (r < Setting::MAP_ROWS - 1 && Setting::DEFAULT_MAP[r + 1][c] == Setting::TILE_WALL);
                bool left = (c > 0 && Setting::DEFAULT_MAP[r][c - 1] == Setting::TILE_WALL);
                bool right = (c < Setting::MAP_COLS - 1 && Setting::DEFAULT_MAP[r][c + 1] == Setting::TILE_WALL);

                if ((up || down) && (left || right)) {
                    texKey = Setting::KEY_WALL_CORNER;
                    if(up)
                        texKey = Setting::KEY_WALL_UP;
                }
                else if (left || right) {
                    if (left && right) texKey = Setting::KEY_WALL_COMBINED;
                    else if (right)    texKey = Setting::KEY_WALL_LEFT;
                    else               texKey = Setting::KEY_WALL_RIGHT;
                }
                else if (up || down) {
                    if (up && down) texKey = Setting::KEY_WALL_UP;
                    else if (down)  texKey = Setting::KEY_WALL_UP;
                    else            texKey = Setting::KEY_WALL_CORNER;
                }
                else {
                    texKey = Setting::KEY_WALL_CORNER;
                }
            }

            tiles_[r].push_back(Tile(x, y, tileSize_, type, textureMap_[texKey]));
        }
    }
}

void Map::Draw(sf::RenderWindow& window) {
    for (auto& row : tiles_) {
        for (auto& tile : row) {
            tile.Draw(window);
        }
    }

    for (auto& p : plants_) {
        p->Draw(window);
    }
}

const Tile* Map::GetTile(int r, int c) const {
    if (r >= 0 && r < Setting::MAP_ROWS && c >= 0 && c < Setting::MAP_COLS) {
        return &tiles_[r][c];
    }

    return nullptr;
}

void Map::Update(float deltaTime) {
    for (auto& p : plants_) {
        p->Update(deltaTime);
    }
}

Plant* Map::GetPlant(int gridX, int gridY) {
    for (auto& p : plants_) {
        if (p->GetGridX() == gridX && p->GetGridY() == gridY) {
            return p.get();
        }
    }
    return nullptr;
}

bool Map::AddPlant(int gridX, int gridY, ToolType seedType) {
    const Tile* tile = GetTile(gridY, gridX);

    if (!tile->IsPlantable()) return false;

    if (GetPlant(gridX, gridY) != nullptr) return false;

    std::shared_ptr<Plant> newPlant = nullptr;

    switch (seedType) {
        case TOOL_SEEDS_PUMPKIN:   newPlant = std::make_shared<Pumpkin>(gridX, gridY); break;
        case TOOL_SEEDS_MELON:     newPlant = std::make_shared<Melon>(gridX, gridY); break;
        case TOOL_SEEDS_PINEAPPLE: newPlant = std::make_shared<Pineapple>(gridX, gridY); break;
        case TOOL_SEEDS_WHEAT:     newPlant = std::make_shared<Wheat>(gridX, gridY); break;
        default: return false; 
    }

    if (newPlant) {
        plants_.push_back(newPlant);
        return true;
    }
    return false;
}

void Map::RemovePlant(int gridX, int gridY) {
    for (auto it = plants_.begin(); it != plants_.end(); ++it) {
        if ((*it)->GetGridX() == gridX && (*it)->GetGridY() == gridY) {
            plants_.erase(it);
            return;
        }
    }
}
