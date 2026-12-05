#include "Recipe.hpp"

using namespace std;

Recipe::Recipe(const string& name,
               const vector<pair<shared_ptr<Ingredient>, int>>& ingredients,
               const vector<string>& steps)
                    : name_(name),
                    ingredients_(ingredients),
                    steps_(steps),
                    likes_(0)
{}

bool Recipe::hasIngredient(const string& ingredientName) const {
    for (const auto& pair : ingredients_) {
        if (pair.first->getName() == ingredientName) {
            return true;
        }
    }
    return false;
}
