#ifndef CHEF_HPP
#define CHEF_HPP

#include "Person.hpp"
#include "Recipe.hpp" 
#include <vector>
#include <memory>

class Chef : public Person {
public:
    Chef(std::string username, std::string password);

    ~Chef() {}

    void addRecipe(std::shared_ptr<Recipe> recipe);
    std::vector<std::shared_ptr<Recipe>> getRecipes() const;

private:
    std::vector<std::shared_ptr<Recipe>> myRecipes_;
};

#endif
