#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>

enum class TenureUnit {
    YEARS,
    MONTHS
};

struct LoanInput {
    double principal;
    double annualInterestRate;
    double tenureValue;
    TenureUnit tenureUnit;
};

struct LoanSummary {
    double principal;
    double annualInterestRate;
    int tenureMonths;
    double monthlyInterestRate; // Decimal form per month
    double monthlyEmi;
    double totalPayment;
    double totalInterest;
};

// Converts tenure value into total number of whole months
int convertTenureToMonths(double tenureValue, TenureUnit unit);

// Calculates monthly EMI according to standard formula (handling zero-interest separately)
double calculateEMI(double principal, double annualInterestRate, int tenureMonths);

// Computes complete financial summary: EMI, total repayment, total interest payable
LoanSummary calculateLoanSummary(const LoanInput& input);

#endif // CALCULATOR_H
