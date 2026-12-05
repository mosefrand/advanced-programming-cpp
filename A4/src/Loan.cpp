#include "Loan.hpp"

Loan::Loan(int id, long long amount, int payments, const std::string& customerName)
    : loan_id_(id),
      initial_amount_(amount),
      remaining_amount_(amount),
      num_of_payments_(payments),
      customer_name_(customerName)
{

}