#include "Customer.hpp"

Customer::Customer(const std::string& name, std::string type, const std::vector<int>& accountNumbers)
    : name_(name),
      type_(type),
      account_numbers_(accountNumbers)
{

}