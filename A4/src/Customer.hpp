#ifndef CUSTOMER_HPP
#define CUSTOMER_HPP

#include <string>
#include <vector>
#include <memory>

#include "UTBank.hpp"

class Loan;

class Customer {
public:
    Customer(const std::string& name, std::string type, const std::vector<int>& accountNumbers);

    const std::string& getName() const { return name_; }
    const std::string& getType() const { return type_; }
    int getCreditScore() const { return credit_score_; }
    const std::vector<int>& getAccountNumbers() const { return account_numbers_; }
    const std::vector<std::shared_ptr<Loan>>& getLoans() const { return loans_; }
    double getAlpha() const { return (type_ == CORPORATE) ? 0.2 : 0.1; }
    
    void setCreditScore(int newScore) { credit_score_ = newScore; }
    void addAccount(int accountNumber) { account_numbers_.push_back(accountNumber); }
    void addLoan(std::shared_ptr<Loan> newLoan) { loans_.push_back(newLoan); }
private:
    std::string name_;
    std::string type_;
    int credit_score_ = 50;
    std::vector<int> account_numbers_;
    std::vector<std::shared_ptr<Loan>> loans_;
};

#endif