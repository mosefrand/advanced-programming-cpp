#ifndef VISITOR_HPP
#define VISITOR_HPP

#include "Person.hpp"
#include "Recipe.hpp"
#include <vector>
#include <memory>

class Recommender;

class Visitor : public Person {
public:
    Visitor(std::string username, std::string password);

    ~Visitor() {}    

    void addToFridge(std::shared_ptr<Ingredient> ingredient, int quantity);
    const std::vector<std::pair<std::shared_ptr<Ingredient>, int>>& getFridge() const;

    void addRecommender(std::shared_ptr<Recommender> recommender);
    bool hasRecommender(const std::string& name) const;
    const std::vector<std::shared_ptr<Recommender>>& getCustomRecommenders() const;
    
private:
    std::vector<std::pair<std::shared_ptr<Ingredient>, int>> fridge_;
    std::vector<std::shared_ptr<Recommender>> myRecommenders_;
};

#endif
