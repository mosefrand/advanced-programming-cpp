#include "UTCook.hpp"
#include "Chef.hpp"
#include "Visitor.hpp"
#include "CommandHandler.hpp"
#include <iostream>
using namespace std;

UTCook::UTCook(const string& ingredientsFilePath, const string& recipesFilePath) 
    : currentUser_(nullptr)
{
    Data data;
    CsvReader csvFilesReader(ingredientsFilePath, recipesFilePath, data);
    ingredients_ = data.ingredients;
    recipes_ = data.recipes;

    recommenders_.push_back(make_shared<MatchRecommender>());
    recommenders_.push_back(make_shared<CostRecommender>());
    recommenders_.push_back(make_shared<CalorieRecommender>());
    recommenders_.push_back(make_shared<LikedRecommender>());
}

void UTCook::run() {
    CommandHandler commandHandler(ingredients_, recipes_, users_, currentUser_, recommenders_);
    commandHandler.run();
}

shared_ptr<Person> UTCook::signup(string username, string password, string role) {
    for (const auto& user : users_) {
        if (user->getUsername() == username) {
            throw runtime_error("User already exists");
        }
    }

    shared_ptr<Person> newUser;
    if (role == Person::CHEF) {
        newUser = make_shared<Chef>(username, password);
    } else if (role == Person::VISITOR) {
        newUser = make_shared<Visitor>(username, password);
    } else {
        throw runtime_error("Invalid role");
    }

    users_.push_back(newUser);
    
    return newUser;
}

shared_ptr<Person> UTCook::login(string username, string password) {
    for (const auto& user : users_) {
        if (user->getUsername() == username && user->checkPassword(password)) {
            return user;
        }
    }
    return nullptr;
}

shared_ptr<Person> UTCook::findPerson(const string& username) {
    for(auto user : users_) {
        if (user->getUsername() == username) {
            return user;
        }
    }
    return nullptr;
}

shared_ptr<Ingredient> UTCook::findIngredient(const string& name) {
    for (auto& ing : ingredients_) {
        if (ing->getName() == name) {
            return ing;
        }
    }
    return nullptr;
}

shared_ptr<Recommender> UTCook::findRecommender(const string& name) {
    for (auto& rec : recommenders_) {
        if (rec->getName() == name) { 
            return rec;
        }
    }
    return nullptr;
}