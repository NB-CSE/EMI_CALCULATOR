#include "calculator.h"
#include <cmath>
#include <stdexcept>

int convertTenureToMonths(double tenureValue, TenureUnit unit) {
    if (unit == TenureUnit::YEARS) {
        return static_cast<int>(std::round(tenureValue * 12.0));
    }
    return static_cast<int>(std::round(tenureValue));
}

double calculateEMI(double principal, double annualInterestRate, int tenureMonths) {
    if (principal <= 0.0) {
        throw std::invalid_argument("Principal amount must be greater than zero.");
    }
    if (annualInterestRate < 0.0) {
        throw std::invalid_argument("Annual interest rate cannot be negative.");
    }
    if (tenureMonths <= 0) {
        throw std::invalid_argument("Loan tenure must be greater than zero months.");
    }

    // Convert annual interest rate into monthly decimal rate: R = Annual Rate / (12 * 100)
    double monthlyRate = annualInterestRate / (12.0 * 100.0);

    // If interest rate is zero: EMI = P / N
    if (monthlyRate == 0.0 || annualInterestRate == 0.0) {
        return principal / static_cast<double>(tenureMonths);
    }

    // Standard formula: EMI = [P * R * (1 + R)^N] / [(1 + R)^N - 1]
    double power = std::pow(1.0 + monthlyRate, static_cast<double>(tenureMonths));
    double emi = (principal * monthlyRate * power) / (power - 1.0);

    return emi;
}

LoanSummary calculateLoanSummary(const LoanInput& input) {
    int months = convertTenureToMonths(input.tenureValue, input.tenureUnit);
    double emi = calculateEMI(input.principal, input.annualInterestRate, months);

    // Actual totals calculated using unrounded EMI value per PRD FR-03 & Business Logic
    double totalPayment = emi * months;
    double totalInterest = totalPayment - input.principal;

    // Handle floating-point slight negative precision in 0% interest case
    if (std::abs(totalInterest) < 1e-9) {
        totalInterest = 0.0;
        totalPayment = input.principal;
    }

    LoanSummary summary;
    summary.principal = input.principal;
    summary.annualInterestRate = input.annualInterestRate;
    summary.tenureMonths = months;
    summary.monthlyInterestRate = input.annualInterestRate / (12.0 * 100.0);
    summary.monthlyEmi = emi;
    summary.totalPayment = totalPayment;
    summary.totalInterest = totalInterest;

    return summary;
}
