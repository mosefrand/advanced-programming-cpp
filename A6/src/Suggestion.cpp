#include "Suggestion.hpp"
using namespace std;

Suggestion::Suggestion(std::shared_ptr<Ingredient> ingredient, int quantity, string type) 
    : ingredient_(ingredient), quantity_(quantity), type_(type)
{}

string Suggestion::getType() const {
    return type_;
}
