#include "Person.hpp"

using namespace std;

Person::Person(string username, string password, string role)
    : username_(username), password_(password), role_(role) 
{}

string Person::getRole() const {
    return role_;
}

string Person::getUsername() const {
    return username_;
}

bool Person::checkPassword(const string& input) const {
    return input == password_;
}
