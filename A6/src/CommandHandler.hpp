#ifndef COMMAND_HANDLER_HPP
#define COMMAND_HANDLER_HPP

#include <vector>
#include <string>
#include <memory>
#include <sstream>
#include "Ingredient.hpp"
#include "Recipe.hpp"
#include "Person.hpp"
#include "Chef.hpp"
#include "Visitor.hpp"
#include "Recommender.hpp"

class CommandHandler {
public:
    CommandHandler(std::vector<std::shared_ptr<Ingredient>>& ingredients,
                   std::vector<std::shared_ptr<Recipe>>& recipes,
                   std::vector<std::shared_ptr<Person>>& users,
                   std::shared_ptr<Person>& currentUser,
                   std::vector<std::shared_ptr<Recommender>>& recommenders);

    void run();

private:
    std::vector<std::shared_ptr<Ingredient>>& ingredients_;
    std::vector<std::shared_ptr<Recipe>>& recipes_;
    std::vector<std::shared_ptr<Person>>& users_;
    std::shared_ptr<Person>& currentUser_;
    std::vector<std::shared_ptr<Recommender>>& recommenders_;

    void handlePost(std::stringstream& ss);
    void handleGet(std::stringstream& ss);
    void handlePut(std::stringstream& ss);
    void handleDelete(std::stringstream& ss);
    
    void handleSignup(std::stringstream& ss);
    void handleLogin(std::stringstream& ss);
    void handleLogout(std::stringstream& ss);
    void handlePostRecipe(std::stringstream& ss);
    void handlePutIngredient(std::stringstream& ss);
    void handleGetRecommenders(std::stringstream& ss);
    void handleGetRecommendations(std::stringstream& ss);
    void handleGetReport(std::stringstream& ss);
    void handleLike(std::stringstream& ss);
    void handleAddRecommender(std::stringstream& ss);
    void handleSuggestion(std::stringstream& ss);

    std::string ignoreQuotes(std::string val);
    std::string parseValue(std::stringstream& ss);
    bool isUsernameTaken(const std::string& username);
    bool parseSignupArgs(std::stringstream& ss, std::string& role, std::string& username, std::string& password);
    bool parseLoginArgs(std::stringstream& ss, std::string& username, std::string& password);
    std::shared_ptr<Person> findUser(const std::string& username);
    int parseIngredients(const std::string& rawString, std::vector<std::pair<std::shared_ptr<Ingredient>, int>>& parsedIngredients);
    bool parsePutArgs(std::stringstream& ss, std::string& name, std::string& amountStr);
    int validatePositiveInt(const std::string& valStr);
    std::shared_ptr<Ingredient> findIngredient(const std::string& name);
    int calculateRecipeCalories(const std::shared_ptr<Recipe>& recipe);
    bool parseRecommendationArgs(std::stringstream& ss, std::string& recName);
    std::shared_ptr<Recommender> findRecommender(const std::string& name);
    void printRecipeDetails(const std::shared_ptr<Recipe>& recipe);
    int parseReportArgs(stringstream& ss, int& count);
    void printFridgeReport(const std::shared_ptr<Visitor>& visitor);
    bool parseLikeArgs(std::stringstream& ss, string& recipeName);
    shared_ptr<Recipe> findRecipe(const string& recipeName);
    void parseAddRecommenderArgs(std::stringstream& ss, std::string& name, std::string& ingredientsStr);
    std::vector<std::string> parseRequiredIngredients(std::stringstream& ss);
    void parseSuggestionArgs(std::stringstream& ss, std::string& recipeName, std::string& ingName, int& amount);
};

#endif
