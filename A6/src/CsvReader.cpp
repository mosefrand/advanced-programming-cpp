#include "CsvReader.hpp"
#include "UTCook.hpp"
#include <fstream>
#include <sstream>

CsvReader::CsvReader(const string& ingredientsFilePath, const string& recipesFilePath, Data& data) {
    ReadIngredientsFile(ingredientsFilePath, data);
    ReadRecipesFile(recipesFilePath, data);
}

void CsvReader::ReadIngredientsFile(const string& ingredientsFilePath, Data& data) {
    ifstream ingredientsFile(ingredientsFilePath);

    string line;
    getline(ingredientsFile, line);

    while(getline(ingredientsFile, line)) {
        stringstream lineStream(line);

        string name, category, price;
        getline(lineStream, name, ',');
        getline(lineStream, category, ',');
        getline(lineStream, price, ',');

        shared_ptr<Ingredient> ingredient = make_shared<Ingredient>(name, category, stoi(price));
        data.ingredients.push_back(ingredient);
    }
}

void CsvReader::ReadRecipesFile(const string& recipesFilePath, Data& data) {
    ifstream recipesFile(recipesFilePath);

    string line;
    getline(recipesFile, line);

    map<string, shared_ptr<Ingredient>> ingredientMap;
    for (const auto& item : data.ingredients) {
        ingredientMap[item->getName()] = item;
    }

    while(getline(recipesFile, line)) {
        stringstream lineStream(line);

        string recipeName, allIngredientsStr, allStepsStr;
        getline(lineStream, recipeName, ',');
        getline(lineStream, allIngredientsStr, ',');
        getline(lineStream, allStepsStr, ',');

        vector<pair<shared_ptr<Ingredient>, int>> recipeIngredients;
        stringstream ingredientsStream(allIngredientsStr);
        string ingredientQuantity;
    
        while(getline(ingredientsStream, ingredientQuantity, ';')) {
            stringstream ingredienQuantityStream(ingredientQuantity);
            string ingName, quantityStr;

            getline(ingredienQuantityStream, ingName, ':');
            getline(ingredienQuantityStream, quantityStr);

            shared_ptr<Ingredient> foundIngredient = ingredientMap[ingName];
            recipeIngredients.push_back({foundIngredient, stoi(quantityStr)});
        }

        vector<string> steps;
        stringstream stepsStream(allStepsStr);
        string step;

        while(getline(stepsStream, step, ';')) {
            steps.push_back(step);
        }

        shared_ptr<Recipe> recipe = make_shared<Recipe>(recipeName, recipeIngredients, steps);
        data.recipes.push_back(recipe);
    }
}
