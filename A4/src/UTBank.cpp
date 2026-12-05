#include "UTBank.hpp"
#include "Customer.hpp"
#include "Account.hpp"
#include "Loan.hpp"
#include <sstream>
#include <fstream>
#include <cmath>
#include <algorithm>

UTBank::UTBank() {}

void UTBank::readAccountData(const std::string& accounts_file_path)
{
    std::ifstream accountsFile(accounts_file_path);
    std::string line;
    std::getline(accountsFile, line);
    while(std::getline(accountsFile, line))
    {
        std::stringstream lineStream(line);
        std::string accNumStr, rateStr, balanceStr;
        std::getline(lineStream, accNumStr, ',');
        std::getline(lineStream, rateStr, ',');
        std::getline(lineStream, balanceStr, ',');

        int accountNumber = std::stoi(accNumStr);
        int interestRate = std::stoi(rateStr);
        long long balance = std::stoll(balanceStr);

        std::shared_ptr<Account> newAccount = std::make_shared<Account>(accountNumber, interestRate, balance);
        accounts_[accountNumber] = newAccount;
    }
}

void UTBank::readClientData(const std::string& clients_file_path)
{
    std::ifstream clientsFile(clients_file_path);
    std::string line;
    std::getline(clientsFile, line);
    while(std::getline(clientsFile, line))
    {
        std::stringstream lineStream(line);
        std::string nameStr, typeStr, accountsStr;
        std::getline(lineStream, nameStr, ',');
        std::getline(lineStream, typeStr, ',');
        std::getline(lineStream, accountsStr, ',');

        std::vector<int> accountNumbers;
        std::stringstream accountsStream(accountsStr);
        std::string accNumStr;

        while(std::getline(accountsStream, accNumStr, ';'))
        {
            accountNumbers.push_back(std::stoi(accNumStr));
        }

        std::shared_ptr<Customer> newCustomer =  std::make_shared<Customer>(nameStr, typeStr, accountNumbers);
        customers_[nameStr] = newCustomer;
    }
}

void UTBank::printDebtorReport(const std::vector<Debtor>& debtors, int count)
{
    std::cout << "Top " << count << " debtors report:" << std::endl;

    for(int i = 0 ; i < count ; i++)
    {
        const Debtor& debtor = debtors[i];

        std::cout << '\n' << i + 1 << "." << std::endl;
        std::cout << debtor.customerName << std::endl;
        std::cout << "Total Remaining Debt: " << debtor.totalRemainingDebt << std::endl;
        std::cout << "Number of Active Loans: " << debtor.numOfActiveLoans << std::endl;
        std::cout << "Largest Loan ID: " << debtor.largestLoanId << std::endl;
        std::cout << "Largest Loan Remaining Amount: " << debtor.largestLoanRemainingAmount << std::endl;
    }
}

std::vector<Debtor> UTBank::collectDebtorsData()
{
    std::vector<Debtor> debtors;

    for(auto customer : customers_)
    {
        std::shared_ptr<Customer> customerInfo = customer.second;
        Debtor debtor;
        debtor.customerName = customerInfo->getName();

        for(auto loan : customerInfo->getLoans())
        {
            if (loan->getRemainingAmount() == 0) continue;

            debtor.numOfActiveLoans += 1;
            debtor.totalRemainingDebt += loan->getRemainingAmount();

            if (loan->getRemainingAmount() > debtor.largestLoanRemainingAmount)
            {
                debtor.largestLoanId = loan->getLoanId();
                debtor.largestLoanRemainingAmount = loan->getRemainingAmount();
            }

            else if (loan->getRemainingAmount() == debtor.largestLoanRemainingAmount)
            {
                if (loan->getLoanId() > debtor.largestLoanId)
                    debtor.largestLoanId = loan->getLoanId();
            }
        }

        if (debtor.totalRemainingDebt > 0)
            debtors.push_back(debtor);
    }

    return debtors;
}

void UTBank::printTrustedClientsReport(const std::vector<TrustedClient>& trustedClients, int count)
{
    std::cout << "Top " << count << " trusted clients report:" << std::endl;

    for(int i = 0 ; i < count ; i++)
    {
        const TrustedClient& trusted = trustedClients[i];

        std::cout << '\n' << i + 1 << "." << std::endl;
        std::cout << trusted.customerName << std::endl;
        std::cout << "Loyalty Score: " << trusted.loyaltyScore << std::endl;
        std::cout << "Number of Completed Loans: " << trusted.numOfCompletedLoans << std::endl;
        std::cout << "Total Borrowed Amount: " << trusted.totalBorrowedAmount << std::endl;
    }
}

std::vector<TrustedClient> UTBank::collectTrustedClientsData()
{
    std::vector<TrustedClient> trustedClients;

    for(auto customer : customers_)
    {
        std::shared_ptr<Customer> customerInfo = customer.second;
        TrustedClient trusted;

        trusted.customerName = customerInfo->getName();
        trusted.loyaltyScore = customerInfo->getCreditScore();

        for(auto loan : customerInfo->getLoans())
        {
            if (loan->getRemainingAmount() == 0)
                trusted.numOfCompletedLoans += 1;
            
            trusted.totalBorrowedAmount += loan->getInitialAmount();
        }

        trustedClients.push_back(trusted);
    }

    return trustedClients;
}

void UTBank::updateCreditScore(std::shared_ptr<Customer> customer, int delay)
{
    double alpha = customer->getAlpha();
    double oldCredit = static_cast<double>(customer->getCreditScore());
    double delayDouble = static_cast<double>(delay);

    double newCreditDouble = std::floor( (alpha * oldCredit) + ((1.0 - alpha) * ( ((-delayDouble / 60.0) * 100.0) + 50.0)) );
    int newCredit = static_cast<int>(newCreditDouble);

    customer->setCreditScore(newCredit);
}

long long UTBank::calculateInstallmentAmount(std::shared_ptr<Loan> loan)
{
    long long initialAmount = loan->getInitialAmount();
    long long remainingAmount = loan->getRemainingAmount();
    int numOfPayments = loan->getNumOfPayments();

    long long regularInstallment = static_cast<long long>(
        std::floor(static_cast<double>(initialAmount) / numOfPayments));

    long long totalRegularPaid = regularInstallment * numOfPayments;
    long long finalInstallment = initialAmount - totalRegularPaid + regularInstallment;
    
    if(remainingAmount <= finalInstallment)
    {
        return remainingAmount;
    } else {
        return regularInstallment;
    }
}

std::string UTBank::findCustomerName(int accountNumber)
{
    for (const auto& pair : customers_)
    {
        std::vector<int> customerAccounts = pair.second->getAccountNumbers();

        for (int accNum : customerAccounts)
        {
            if (accNum == accountNumber)
            {
                return pair.first;
            }
        }
    }

    return "";
}

std::shared_ptr<Account> UTBank::findAccount(int number) const
{
    auto it = accounts_.find(number);
    if (it != accounts_.end())
    {
        return it->second;
    }
    return nullptr;
}

std::shared_ptr<Customer> UTBank::findCustomer(const std::string& name) const
{
    auto it = customers_.find(name);
    if (it != customers_.end())
    {
        return it->second;
    }
    return nullptr;
}

std::shared_ptr<Loan> UTBank::findLoan(int id) const
{
    auto it = loans_.find(id);
    if (it != loans_.end())
    {
        return it->second;
    }
    return nullptr;
}

void UTBank::openAccount(const std::string& customerName, int newNumber, int rate)
{
    std::shared_ptr<Account> newAccount = std::make_shared<Account>(newNumber, rate, 0);
    std::shared_ptr<Customer> customerPtr = findCustomer(customerName);

    accounts_[newNumber] = newAccount;
    customerPtr->addAccount(newNumber);

    std::cout << "An account with account number " << newNumber << " was created and assigned to " << customerName << "." << std::endl;
}

void UTBank::transferMoney(int originNumber, int destNumber, long long amount)
{
    std::shared_ptr<Account> originAccount = findAccount(originNumber);
    std::shared_ptr<Account> destAccount = findAccount(destNumber);

    std::string originName = findCustomerName(originNumber);
    std::string destName = findCustomerName(destNumber);

    if(originAccount->getBalance() >= amount)
    {
        originAccount->withdraw(amount);
        destAccount->deposit(amount);

        std::cout << amount << " transferred successfully from " << originName << " to " << destName << "." << std::endl;
    }

    else 
        std::cout << "Insufficient balance." << std::endl;
}

void UTBank::payInterest()
{
    std::vector<int> sortedAccountsNumbers;
    for(const auto& pair : accounts_)
    {
        sortedAccountsNumbers.push_back(pair.first);
    }
    std::sort(sortedAccountsNumbers.begin(), sortedAccountsNumbers.end());

    std::cout << "Interest paid successfully, new balances:" << std::endl;

    for(int accNum : sortedAccountsNumbers)
    {
        std::shared_ptr<Account> account = findAccount(accNum);

        double oldBalance = static_cast<double>(account->getBalance());
        double interestRate = static_cast<double>(account->getInterestRate());

        double newBalance = std::floor(oldBalance * (1.0 + (interestRate / 100.0)));
        long long differenceAmount = static_cast<long long>(newBalance) - account->getBalance();

        account->deposit(differenceAmount);

        std::cout << "New balance of " << accNum << " = " << account->getBalance() << std::endl;
    }
}

void UTBank::grantLoan(int loanId, int accountNumber, int numOfPayments)
{
    std::string customerName = findCustomerName(accountNumber);
    std::shared_ptr<Customer> customerPtr = findCustomer(customerName);
    std::shared_ptr<Account> accountPtr = findAccount(accountNumber);

    long long loanAmount;
    std::shared_ptr<Loan> newLoan;

    if(customerPtr->getLoans().empty())
    {
        double balance = static_cast<double>(accountPtr->getBalance());
        loanAmount = static_cast<long long>(std::floor(0.5 * balance));
    }
    
    else
    {
        double creditScore = customerPtr->getCreditScore();
        std::shared_ptr<Loan> previousLoan = customerPtr->getLoans().back();
        long long oldLoanAmount = previousLoan->getInitialAmount();

        loanAmount = static_cast<long long>(
            std::floor(oldLoanAmount * (1 + (creditScore / 100.0))));
    }

    newLoan = std::make_shared<Loan>(loanId, loanAmount, numOfPayments, customerName);
    customerPtr->addLoan(newLoan);
    
    loans_[loanId] = newLoan;

    accountPtr->deposit(loanAmount);

    std::cout << "A " << loanAmount << " loan granted to " << customerName << " successfully." << std::endl;
}

void UTBank::payInstallment(int loanId, int accountNumber, int delay)
{
    std::shared_ptr<Loan> loan = findLoan(loanId);
    std::shared_ptr<Account> account = findAccount(accountNumber);
    std::shared_ptr<Customer> customer = findCustomer(loan->getCustomerName());

    long long installmentAmount = calculateInstallmentAmount(loan);

    account->withdraw(installmentAmount);
    loan->payInstallment(installmentAmount);

    updateCreditScore(customer, delay);

    std::cout << customer->getName() << " successfully paid " << installmentAmount
        << " for one installment." << std::endl;
}

bool debtors_sorter(const Debtor& x, const Debtor& y)
{
    if (x.totalRemainingDebt != y.totalRemainingDebt)
    {
        return x.totalRemainingDebt > y.totalRemainingDebt;
    }

    return x.customerName < y.customerName;
}

void UTBank::reportTopDebtors(int count)
{
    std::vector<Debtor> debtors = collectDebtorsData();

    std::sort(debtors.begin(), debtors.end(), debtors_sorter);

    printDebtorReport(debtors, count);
}

bool trusted_clients_sorter(const TrustedClient& x, const TrustedClient& y)
{
    if (x.loyaltyScore != y.loyaltyScore)
    {
        return x.loyaltyScore > y.loyaltyScore;
    }

    return x.customerName < y.customerName;
}

void UTBank::reportTopTrustedClients(int count)
{
    std::vector<TrustedClient> trustedClients = collectTrustedClientsData();

    std::sort(trustedClients.begin(), trustedClients.end(), trusted_clients_sorter);

    printTrustedClientsReport(trustedClients, count);
}
