#ifndef RECOMMENDER_HPP
#define RECOMMENDER_HPP

#include "Recipe.hpp"
#include "Visitor.hpp"
#include <string>
#include <vector>
#include <memory>
#include <set>

const string MATCH_BASED_RECOMMENDER = "Match based recommender";
const string COST_BASED_RECOMMENDER = "Cost based recommender";
const string CALLORIE_BASED_RECOMMENDER = "Calorie based recommender";
const string LIKED_BASE_RECOMMENDER = "Most_liked base recommender";

class Recommender {
public:
    Recommender(std::string name) : name_(name) {}
    virtual ~Recommender() {}

    std::string getName() const { return name_; }

    virtual std::vector<std::shared_ptr<Recipe>> recommend(
        const std::vector<std::shared_ptr<Recipe>>& allRecipes,
        const Visitor& user
    ) = 0;
protected:
    std::string name_;
};

class MatchRecommender : public Recommender {
public:
    MatchRecommender() : Recommender(MATCH_BASED_RECOMMENDER) {}
    std::vector<std::shared_ptr<Recipe>> recommend(
        const std::vector<std::shared_ptr<Recipe>>& allRecipes,
        const Visitor& user) override;
};

class CostRecommender : public Recommender {
public:
    CostRecommender() : Recommender(COST_BASED_RECOMMENDER) {}
    std::vector<std::shared_ptr<Recipe>> recommend(
        const std::vector<std::shared_ptr<Recipe>>& allRecipes,
        const Visitor& user) override;

private:
    double calculateCost(const std::shared_ptr<Recipe>& recipe, const std::map<std::string, int>& fridgeMap) const;
};

class CalorieRecommender : public Recommender {
public:
    CalorieRecommender() : Recommender(CALLORIE_BASED_RECOMMENDER) {}
    std::vector<std::shared_ptr<Recipe>> recommend(
        const std::vector<std::shared_ptr<Recipe>>& allRecipes,
        const Visitor& user) override;

private:
    int calculateTotalCalories(const std::shared_ptr<Recipe>& recipe) const;
};

class LikedRecommender : public Recommender {
public:
    LikedRecommender() : Recommender(LIKED_BASE_RECOMMENDER) {}
    std::vector<std::shared_ptr<Recipe>> recommend(
        const std::vector<std::shared_ptr<Recipe>>& allRecipes,
        const Visitor& user) override;

private:
    int calculateTotalCalories(const std::shared_ptr<Recipe>& recipe) const;
};

class IngredientRecommender : public Recommender {
public:
    IngredientRecommender(std::string name, const std::vector<std::string>& requiredIngredients)
        : Recommender(name), requiredIngredients_(requiredIngredients) {}

    std::vector<std::shared_ptr<Recipe>> recommend(
        const std::vector<std::shared_ptr<Recipe>>& allRecipes,
        const Visitor& user) override;

private:
    std::vector<std::string> requiredIngredients_;
};

#endif
