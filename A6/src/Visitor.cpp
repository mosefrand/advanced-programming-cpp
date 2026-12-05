#include "Visitor.hpp"
#include "Recommender.hpp"

using namespace std;

Visitor::Visitor(string username, string password)
    : Person(username, password, VISITOR) 
{}

void Visitor::addToFridge(shared_ptr<Ingredient> ingredient, int quantity) {
    for (auto& item : fridge_) {
        if (item.first->getName() == ingredient->getName()) {
            item.second += quantity;
            return;
        }
    }

    fridge_.push_back({ingredient, quantity});
}

const vector<pair<shared_ptr<Ingredient>, int>>& Visitor::getFridge() const {
    return fridge_;
}

void Visitor::addRecommender(shared_ptr<Recommender> recommender) {
    myRecommenders_.push_back(recommender);
}

bool Visitor::hasRecommender(const string& name) const {
    for (const auto& rec : myRecommenders_) {
        if(rec->getName() == name) return true;
    }
    return false;
}

const vector<shared_ptr<Recommender>>& Visitor::getCustomRecommenders() const {
    return myRecommenders_;
}
