#ifndef INGREDIENTS_HPP
#define INGREDIENTS_HPP

#include <string>
#include <map>
using namespace std;

class Ingredient {
public:
    Ingredient(string name, string category, int price);

    string getName() const { return name_; }
    int getPrice() const { return price_; }
    int getCalorie() const;
private:
    string name_;
    string category_;
    int price_;
};

#endif
