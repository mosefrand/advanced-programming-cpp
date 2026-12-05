#include "Chef.hpp"

using namespace std;

Chef::Chef(string username, string password)
    : Person(username, password, CHEF)
{}

void Chef::addRecipe(shared_ptr<Recipe> recipe) {
    myRecipes_.push_back(recipe);
}

vector<shared_ptr<Recipe>> Chef::getRecipes() const {
    return myRecipes_;
}
