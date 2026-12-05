#ifndef ACCOUNT_HPP
#define ACCOUNT_HPP

class Account {
public:
    Account(int number, int rate, long long balance);

    int getAccountNumber() const { return account_number_; }
    int getInterestRate() const { return interest_rate_; }
    long long getBalance() const { return balance_; }

    void withdraw(long long amount) { balance_ -= amount; }
    void deposit(long long amount) { balance_ += amount; }
private:
    int account_number_;
    int interest_rate_;
    long long balance_;
};

#endif