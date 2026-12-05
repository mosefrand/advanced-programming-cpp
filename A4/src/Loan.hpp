#ifndef LOAN_HPP
#define LOAN_HPP

#include <string>

class Loan {
public:
    Loan(int id, long long amount, int payments, const std::string& customerName);

    int getLoanId() const { return loan_id_; }
    long long getInitialAmount() const { return initial_amount_; }
    long long getRemainingAmount() const { return remaining_amount_; }
    int getNumOfPayments() const { return num_of_payments_; }
    const std::string& getCustomerName() const { return customer_name_; }

    void payInstallment(long long amount) { remaining_amount_ -= amount; }
private:
    int loan_id_;
    long long initial_amount_;
    long long remaining_amount_;
    int num_of_payments_;
    std::string customer_name_;
};

#endif