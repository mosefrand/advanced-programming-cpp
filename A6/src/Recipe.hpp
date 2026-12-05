#ifndef RECIPE_HPP
#define RECIPE_HPP

#include <string>
#include <vector>
#include <memory>
#include <utility>
#include "Ingredient.hpp"
#include "Suggestion.hpp"

class Recipe {
public:
    Recipe(const string& name,
           const vector<pair<shared_ptr<Ingredient>, int>>& ingredients,
           const vector<string>& steps);

    string getName() const { return name_; };
    vector<std::pair<std::shared_ptr<Ingredient>, int>> getIngredients() const { return ingredients_; }
    vector<std::string> getSteps() const { return steps_; }

    void addLike() { likes_++; };
    int getLikes() const { return likes_; };

    void addSuggestion(std::shared_ptr<Suggestion> suggestion) {
        suggestions_.push_back(suggestion);
    }
    bool hasIngredient(const std::string& ingredientName) const;
private:
    string name_;
    vector<pair<shared_ptr<Ingredient>, int>> ingredients_;
    vector<string> steps_;
    int likes_;
    std::vector<std::shared_ptr<Suggestion>> suggestions_;
};

#endif
