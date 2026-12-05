#include "UTBank.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>

void processCommands(UTBank& utbank)
{
    std::string input;
    while(std::getline(std::cin, input))
    {
        std::stringstream ss(input);
        std::string command;
        ss >> command;

        if(command == OPEN_ACCOUNT)
        {
            std::string customerName, newAccountNumberStr , interestRateStr;
            ss >> customerName >> newAccountNumberStr >> interestRateStr;

            utbank.openAccount(customerName, std::stoi(newAccountNumberStr), std::stoi(interestRateStr));
        }

        else if(command == TRANSFER_MONEY)
        {
            std::string originNumberStr, destNumberStr, amountStr;
            ss >> originNumberStr >> destNumberStr >> amountStr;

            utbank.transferMoney(std::stoi(originNumberStr), std::stoi(destNumberStr), std::stoll(amountStr));
        }

        else if(command == PAY_INTEREST)
        {
            utbank.payInterest();
        }

        else if(command == GRANT_LOAN)
        {
            std::string loanIdStr, accountNumStr, numOfPaymentsStr;
            ss >> loanIdStr >> accountNumStr >> numOfPaymentsStr;

            utbank.grantLoan(std::stoi(loanIdStr), std::stoi(accountNumStr), std::stoi(numOfPaymentsStr));
        }

        else if(command == PAY_INSTALLMENT)
        {
            std::string loanIdStr, accountNumStr, delayStr;
            ss >> loanIdStr >> accountNumStr >> delayStr;
            utbank.payInstallment(std::stoi(loanIdStr), std::stoi(accountNumStr), std::stoi(delayStr));
        }

        else if(command == REPORT)
        {
            std::string reportType, countStr;
            ss >> reportType >> countStr;
            
            if(reportType == TOP_DEBTORS)
            {
                utbank.reportTopDebtors(std::stoi(countStr));
            } 

            else if(reportType == TOP_TRUSTED_CLIENTS)
            {
                utbank.reportTopTrustedClients(std::stoi(countStr));
            }
        }
    }
}

int main(int argc, char* argv[])
{
    (void)argc;
    std::string clientsFilePath = argv[1];
    std::string accountsFilePath = argv[2];
    
    UTBank utbank;

    utbank.readClientData(clientsFilePath);
    utbank.readAccountData(accountsFilePath);

    processCommands(utbank);

    return 0;
}
