#include "Ingredient.hpp"

const map<string, int> CALLORIE_TABLE {
{"Vegetables" , 25},
{"Fruits" , 50},
{"Protein" , 250},
{"Dairy" , 150},
{"Grains and Carbohydrates" , 100},
{"Spices" , 5},
{"Fats and Oils" , 120}
};

Ingredient::Ingredient(string name, string category, int price) 
    : name_(name),
      category_(category),
      price_(price)
{}

int Ingredient::getCalorie() const {
    return CALLORIE_TABLE.at(category_);
}
