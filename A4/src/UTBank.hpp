#ifndef UTBANK_HPP
#define UTBANK_HPP

#include <iostream>
#include <vector>
#include <memory>
#include <unordered_map>
#include <map>
#include <string>

class Account;
class Customer;
class Loan;

const std::string OPEN_ACCOUNT = "open_account";
const std::string TRANSFER_MONEY = "transfer_money";
const std::string PAY_INTEREST = "pay_interest";
const std::string GRANT_LOAN = "grant_loan";
const std::string PAY_INSTALLMENT = "pay_installment";
const std::string REPORT = "report";
const std::string TOP_DEBTORS = "top_debtors";
const std::string TOP_TRUSTED_CLIENTS = "top_trusted_clients";

const std::string CORPORATE = "Corporate";

struct Debtor 
{
    std::string customerName;
    long long totalRemainingDebt = 0;
    int numOfActiveLoans = 0;
    int largestLoanId = -1;
    long long largestLoanRemainingAmount = -1;
};

struct TrustedClient
{
    std::string customerName;
    int loyaltyScore;
    int numOfCompletedLoans = 0;
    long long totalBorrowedAmount = 0;
};

class UTBank {
public:
    UTBank();
    std::shared_ptr<Customer> findCustomer(const std::string& name) const;
    std::shared_ptr<Account> findAccount(int number) const;
    std::shared_ptr<Loan> findLoan(int loanId) const;
    void readClientData(const std::string& clients_file_path);
    void readAccountData(const std::string& accounts_file_path);

    void openAccount(const std::string& customerName, int newNumber, int rate);
    void transferMoney(int originNumber, int destNumber, long long amount);
    void payInterest();
    void grantLoan(int loanId, int accountNumber, int numOfPayments);
    void payInstallment(int loanId, int accountNumber, int delay);
    void reportTopDebtors(int count);
    void reportTopTrustedClients(int count);
private:
    std::unordered_map<std::string, std::shared_ptr<Customer>> customers_;
    std::unordered_map<int, std::shared_ptr<Account>> accounts_;
    std::unordered_map<int, std::shared_ptr<Loan>> loans_;

    std::string findCustomerName(int accountNumber);
    long long calculateInstallmentAmount(std::shared_ptr<Loan> loan);
    void updateCreditScore(std::shared_ptr<Customer> customer, int delay);
    std::vector<Debtor> collectDebtorsData();
    void printDebtorReport(const std::vector<Debtor>& debtors, int count);
    std::vector<TrustedClient> collectTrustedClientsData();
    void printTrustedClientsReport(const std::vector<TrustedClient>& trustedClients, int count);
};

bool debtors_sorter(const Debtor& x, const Debtor& y);
bool trusted_clients_sorter(const TrustedClient& x, const TrustedClient& y);

#endif