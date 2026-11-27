#include "formatter.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cmath>

#ifdef _WIN32
#include <windows.h>
#endif

namespace Formatter {

void initializeConsoleEncoding() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

std::string formatIndianGrouping(long long integerPart) {
    std::string s = std::to_string(integerPart);
    if (s.length() <= 3) {
        return s;
    }

    // Last 3 digits
    std::string lastThree = s.substr(s.length() - 3);
    std::string remaining = s.substr(0, s.length() - 3);

    // Group remaining in chunks of 2 from right to left
    std::string result = "";
    while (remaining.length() > 2) {
        result = "," + remaining.substr(remaining.length() - 2) + result;
        remaining = remaining.substr(0, remaining.length() - 2);
    }
    result = remaining + result + "," + lastThree;
    return result;
}

std::string formatCurrency(double amount, bool useIndianGrouping) {
    bool isNegative = false;
    if (amount < 0.0) {
        isNegative = true;
        amount = std::abs(amount);
    }

    // Round to 2 decimal places
    double rounded = std::round(amount * 100.0) / 100.0;
    long long integerPart = static_cast<long long>(rounded);
    long long decimalPart = static_cast<long long>(std::round((rounded - static_cast<double>(integerPart)) * 100.0));

    if (decimalPart >= 100) {
        integerPart += 1;
        decimalPart -= 100;
    }

    std::string intStr = useIndianGrouping ? formatIndianGrouping(integerPart) : std::to_string(integerPart);

    std::ostringstream oss;
    if (isNegative) {
        oss << "-";
    }
    oss << "\xE2\x82\xB9"; // UTF-8 Indian Rupee symbol (₹)
    oss << intStr << "." << std::setw(2) << std::setfill('0') << decimalPart;

    return oss.str();
}

void displaySummary(const LoanSummary& summary) {
    std::string line = "============================================================";
    std::string subline = "------------------------------------------------------------";

    std::cout << "\n" << line << "\n";
    std::cout << "             LOANEASE - FINANCIAL SUMMARY                  \n";
    std::cout << line << "\n";

    int tenureYears = summary.tenureMonths / 12;
    int remMonths = summary.tenureMonths % 12;
    std::string tenureStr = std::to_string(summary.tenureMonths) + " Months";
    if (remMonths == 0) {
        tenureStr += " (" + std::to_string(tenureYears) + " Years)";
    } else if (tenureYears > 0) {
        tenureStr += " (" + std::to_string(tenureYears) + " Years " + std::to_string(remMonths) + " Months)";
    }

    std::cout << std::left << std::setw(26) << " Principal Loan Amount" << ": " 
              << formatCurrency(summary.principal) << "\n";
    std::cout << std::left << std::setw(26) << " Annual Interest Rate" << ": " 
              << std::fixed << std::setprecision(2) << summary.annualInterestRate << " %\n";
    std::cout << std::left << std::setw(26) << " Loan Tenure" << ": " 
              << tenureStr << "\n";

    std::cout << subline << "\n";

    std::cout << std::left << std::setw(26) << " Monthly EMI" << ": " 
              << formatCurrency(summary.monthlyEmi) << "\n";
    std::cout << std::left << std::setw(26) << " Total Interest Payable" << ": " 
              << formatCurrency(summary.totalInterest) << "\n";
    std::cout << std::left << std::setw(26) << " Total Repayment Amount" << ": " 
              << formatCurrency(summary.totalPayment) << "\n";

    std::cout << line << "\n";

    // Visual breakdown percentage
    double principalPct = (summary.totalPayment > 0.0) 
        ? (summary.principal / summary.totalPayment) * 100.0 : 100.0;
    double interestPct = (summary.totalPayment > 0.0) 
        ? (summary.totalInterest / summary.totalPayment) * 100.0 : 0.0;

    std::cout << " [Breakdown] Principal: " << std::fixed << std::setprecision(1) << principalPct 
              << "% | Interest: " << interestPct << "%\n";
    std::cout << line << "\n\n";
}

} // namespace Formatter
