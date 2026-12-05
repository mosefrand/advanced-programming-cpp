#ifndef SUGGESTION_HPP
#define SUGGESTION_HPP

#include "Ingredient.hpp"
#include <memory>
#include <string>

const std::string ADD = "add";
const std::string MODIFY = "modify";

class Suggestion {
public:
    Suggestion(std::shared_ptr<Ingredient> ingredient, int quantity, std::string type);

    virtual ~Suggestion() {}

    std::string getType() const;

protected:
    std::shared_ptr<Ingredient> ingredient_;
    int quantity_;
    std::string type_;
};

class AddIngredientSuggestion : public Suggestion {
public:
    AddIngredientSuggestion(std::shared_ptr<Ingredient> ingredient, int quantity)
        : Suggestion(ingredient, quantity, ADD) {}
};

class ModifyIngredientSuggestion : public Suggestion {
public:
    ModifyIngredientSuggestion(std::shared_ptr<Ingredient> ingredient, int quantity)
        : Suggestion(ingredient, quantity, MODIFY) {}
};

#endif
