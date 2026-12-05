#include "Recommender.hpp"
#include <iostream>
#include <algorithm>
using namespace std;

vector<shared_ptr<Recipe>> MatchRecommender::recommend(
    const vector<shared_ptr<Recipe>>& allRecipes,
    const Visitor& user) 
{
    vector<shared_ptr<Recipe>> sortedRecipes = allRecipes;
    
    auto fridgeList = user.getFridge();
    map<string, int> fridgeMap;
    for(auto& item : fridgeList) {
        fridgeMap[item.first->getName()] = item.second;
    }

    sort(sortedRecipes.begin(), sortedRecipes.end(), [&](shared_ptr<Recipe> a, shared_ptr<Recipe> b) {
        
        auto countMissing = [&](shared_ptr<Recipe> r) {
            int missing = 0;
            for (auto& ingPair : r->getIngredients()) {
                if (fridgeMap.find(ingPair.first->getName()) == fridgeMap.end()) {
                    missing++;
                }
            }
            return missing;
        };

        int missingA = countMissing(a);
        int missingB = countMissing(b);

        if (missingA != missingB) return missingA < missingB;

        return a->getName() > b->getName();
    });

    return sortedRecipes;
}

double CostRecommender::calculateCost(const shared_ptr<Recipe>& recipe, const map<string, int>& fridgeMap) const {
    double cost = 0;
    
    for (const auto& pair : recipe->getIngredients()) {
        shared_ptr<Ingredient> ing = pair.first;
        int qtyRequired = pair.second;
        
        int qtyHave = 0;
        if (fridgeMap.count(ing->getName())) {
            qtyHave = fridgeMap.at(ing->getName());
        }

        int qtyNeeded = qtyRequired - qtyHave;
        if (qtyNeeded > 0) {
            cost += qtyNeeded * ing->getPrice();
        }
    }
    return cost;
}

vector<shared_ptr<Recipe>> CostRecommender::recommend(
    const vector<shared_ptr<Recipe>>& allRecipes,
    const Visitor& user) 
{
    vector<shared_ptr<Recipe>> sortedRecipes = allRecipes;

    auto fridgeList = user.getFridge(); 
    map<string, int> fridgeMap;
    for(auto& item : fridgeList) {
        fridgeMap[item.first->getName()] = item.second;
    }

    sort(sortedRecipes.begin(), sortedRecipes.end(), 
        [&](const shared_ptr<Recipe>& a, const shared_ptr<Recipe>& b) {
            
            double costA = calculateCost(a, fridgeMap);
            double costB = calculateCost(b, fridgeMap);

            if (costA != costB) return costA < costB;

            return a->getName() > b->getName();
    });

    return sortedRecipes;
}

int CalorieRecommender::calculateTotalCalories(const shared_ptr<Recipe>& recipe) const {
    int totalCals = 0;
    
    for (const auto& pair : recipe->getIngredients()) {
        shared_ptr<Ingredient> ing = pair.first;
        int quantity = pair.second;
        
        totalCals += quantity * ing->getCalorie(); 
    }
    return totalCals;
}

vector<shared_ptr<Recipe>> CalorieRecommender::recommend(
    const vector<shared_ptr<Recipe>>& allRecipes,
    const Visitor& user) 
{
    (void)user;
    vector<shared_ptr<Recipe>> sortedRecipes = allRecipes;

    sort(sortedRecipes.begin(), sortedRecipes.end(), 
        [&](const shared_ptr<Recipe>& a, const shared_ptr<Recipe>& b) {
            
            int calA = calculateTotalCalories(a);
            int calB = calculateTotalCalories(b);

            if (calA != calB) return calA < calB;

            return a->getName() > b->getName();
    });

    return sortedRecipes;
}

vector<shared_ptr<Recipe>> LikedRecommender::recommend(
    const vector<shared_ptr<Recipe>>& allRecipes,
    const Visitor&)
{
    vector<shared_ptr<Recipe>> sortedRecipes = allRecipes;

    sort(sortedRecipes.begin(), sortedRecipes.end(), [](const shared_ptr<Recipe>& a, const shared_ptr<Recipe>& b) {
        if (a->getLikes() != b->getLikes()) {
            return a->getLikes() > b->getLikes();
        }
        return a->getName() > b->getName();
    });

    return sortedRecipes;
}

vector<shared_ptr<Recipe>> IngredientRecommender::recommend(
    const vector<shared_ptr<Recipe>>& allRecipes,
    const Visitor& user) 
{
    (void)user;
    vector<shared_ptr<Recipe>> filteredRecipes;

    for (const auto& recipe : allRecipes) {
        bool hasAll = true;
        set<string> recipeIngredients;
        for (const auto& pair : recipe->getIngredients()) {
            recipeIngredients.insert(pair.first->getName());
        }

        for (const string& req : requiredIngredients_) {
            if (recipeIngredients.find(req) == recipeIngredients.end()) {
                hasAll = false;
                break;
            }
        }

        if (hasAll) {
            filteredRecipes.push_back(recipe);
        }
    }

    sort(filteredRecipes.begin(), filteredRecipes.end(), 
        [](const shared_ptr<Recipe>& a, const shared_ptr<Recipe>& b) {
            return a->getName() > b->getName();
    });

    return filteredRecipes;
}
