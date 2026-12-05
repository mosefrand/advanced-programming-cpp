#ifndef UT_COOK_HPP
#define UT_COOK_HPP

#include <vector>
#include <string>
#include <memory>
#include "Ingredient.hpp"
#include "Recipe.hpp"
#include "Person.hpp"
#include "Recommender.hpp"
#include "CsvReader.hpp"

struct Data {
    std::vector<std::shared_ptr<Ingredient>> ingredients;
    std::vector<std::shared_ptr<Recipe>> recipes;
};

class UTCook {
public:
    UTCook(const std::string& ingredientsFilePath, const std::string& recipesFilePath);
    void run();

    std::shared_ptr<Person> signup(std::string username, std::string password, std::string role);
    std::shared_ptr<Person> login(std::string username, std::string password);

    std::shared_ptr<Person> findPerson(const std::string& username);
    std::shared_ptr<Ingredient> findIngredient(const std::string& name);

    std::vector<std::shared_ptr<Recipe>> getRecipes() const { return recipes_; }
    void addRecipe(shared_ptr<Recipe> recipe) { recipes_.push_back(recipe); }
    std::shared_ptr<Recommender> findRecommender(const std::string& name);
private:
    std::vector<std::shared_ptr<Ingredient>> ingredients_;
    std::vector<std::shared_ptr<Recipe>> recipes_;
    std::vector<std::shared_ptr<Person>> users_;
    std::shared_ptr<Person> currentUser_;
    std::vector<std::shared_ptr<Recommender>> recommenders_;
};

#endif