#ifndef PERSON_HPP
#define PERSON_HPP

#include <string>
using namespace std;

class Person {
public:
    static constexpr const char* CHEF = "chef";
    static constexpr const char* VISITOR = "visitor";

    Person(string name, string password, string role);

    virtual ~Person() {}

    string getRole() const;
    string getUsername() const;
    bool checkPassword(const std::string& input) const;

private:
    string username_;
    string password_;
    string role_;
};

#endif
