#include <iostream>
#include <cassert>
#include <cmath>
#include <string>
#include "../include/calculator.h"
#include "../include/validator.h"
#include "../include/formatter.h"

// Tolerance helper for floating point comparisons
bool isClose(double a, double b, double tolerance = 0.05) {
    return std::abs(a - b) <= tolerance;
}

int totalTests = 0;
int passedTests = 0;

#define RUN_TEST(testFunc) \
    do { \
        totalTests++; \
        std::cout << "[RUNNING] " << #testFunc << "... "; \
        try { \
            testFunc(); \
            passedTests++; \
            std::cout << "PASSED\n"; \
        } catch (const std::exception& e) { \
            std::cout << "FAILED: " << e.what() << "\n"; \
        } \
    } while (0)

// Test 1: Normal Loan Calculation (PRD Section 4 & Section 8)
// P = 5,00,000, 10% annual, 5 years (60 months)
// Using unrounded EMI: EMI = ~10,623.52, Total Payment: ~6,37,411.34, Total Interest: ~1,37,411.34
void testNormalLoan() {
    LoanInput input{500000.0, 10.0, 5.0, TenureUnit::YEARS};
    LoanSummary summary = calculateLoanSummary(input);

    assert(summary.tenureMonths == 60);
    assert(isClose(summary.monthlyEmi, 10623.52, 0.05));
    assert(isClose(summary.totalPayment, 637411.34, 0.20));
    assert(isClose(summary.totalInterest, 137411.34, 0.20));
}

// Test 2: Small Loan Calculation (PRD Section 8)
// P = 50,000, 8% annual, 2 years (24 months)
// Expected EMI: ~2,261.36, Total Payment: ~54,272.75, Total Interest: ~4,272.75
void testSmallLoan() {
    LoanInput input{50000.0, 8.0, 2.0, TenureUnit::YEARS};
    LoanSummary summary = calculateLoanSummary(input);

    assert(summary.tenureMonths == 24);
    assert(isClose(summary.monthlyEmi, 2261.36, 0.05));
    assert(isClose(summary.totalPayment, 54272.75, 0.20));
    assert(isClose(summary.totalInterest, 4272.75, 0.20));
}

// Test 3: Large Loan Calculation (PRD Section 8)
// P = 50,00,000, 9% annual, 20 years (240 months)
// Expected EMI: ~44,986.30, Total Payment: ~1,07,96,711.47, Total Interest: ~57,96,711.47
void testLargeLoan() {
    LoanInput input{5000000.0, 9.0, 20.0, TenureUnit::YEARS};
    LoanSummary summary = calculateLoanSummary(input);

    assert(summary.tenureMonths == 240);
    assert(isClose(summary.monthlyEmi, 44986.30, 0.05));
    assert(isClose(summary.totalPayment, 10796711.47, 0.50));
    assert(isClose(summary.totalInterest, 5796711.47, 0.50));
}

// Test 4: Zero Interest Loan (PRD Section 3 FR-02 & Section 8)
// P = 1,20,000, 0% annual, 2 years (24 months)
// Expected EMI: 5,000.00, Total Payment: 1,20,000.00, Total Interest: 0.00
void testZeroInterestLoan() {
    LoanInput input{120000.0, 0.0, 2.0, TenureUnit::YEARS};
    LoanSummary summary = calculateLoanSummary(input);

    assert(summary.tenureMonths == 24);
    assert(isClose(summary.monthlyEmi, 5000.00));
    assert(isClose(summary.totalPayment, 120000.00));
    assert(isClose(summary.totalInterest, 0.00));
}

// Test 5: Tenure in Months vs Years equivalence
// 5 years == 60 months
void testTenureUnitsEquivalence() {
    LoanInput inputYears{300000.0, 12.0, 3.0, TenureUnit::YEARS};
    LoanInput inputMonths{300000.0, 12.0, 36.0, TenureUnit::MONTHS};

    LoanSummary summaryYears = calculateLoanSummary(inputYears);
    LoanSummary summaryMonths = calculateLoanSummary(inputMonths);

    assert(summaryYears.tenureMonths == 36);
    assert(summaryMonths.tenureMonths == 36);
    assert(isClose(summaryYears.monthlyEmi, summaryMonths.monthlyEmi, 0.001));
    assert(isClose(summaryYears.totalPayment, summaryMonths.totalPayment, 0.001));
    assert(isClose(summaryYears.totalInterest, summaryMonths.totalInterest, 0.001));
}

// Test 6: Input Validation - Negative and Zero Principal (PRD Section 8)
void testValidationPrincipal() {
    double val;
    ValidationResult res;

    // Negative principal
    res = Validator::parseAndValidatePrincipal("-50000", val);
    assert(!res.isValid);
    assert(res.errorMessage.find("greater than zero") != std::string::npos);

    // Zero principal
    res = Validator::parseAndValidatePrincipal("0", val);
    assert(!res.isValid);
    assert(res.errorMessage.find("greater than zero") != std::string::npos);

    // Valid principal
    res = Validator::parseAndValidatePrincipal("500000", val);
    assert(res.isValid);
    assert(val == 500000.0);
}

// Test 7: Input Validation - Negative Interest (PRD Section 8)
void testValidationInterestRate() {
    double val;
    ValidationResult res;

    // Negative interest
    res = Validator::parseAndValidateInterestRate("-5", val);
    assert(!res.isValid);
    assert(res.errorMessage.find("cannot be negative") != std::string::npos);

    // Zero interest (valid)
    res = Validator::parseAndValidateInterestRate("0", val);
    assert(res.isValid);
    assert(val == 0.0);

    // Exceeding 100% interest
    res = Validator::parseAndValidateInterestRate("150", val);
    assert(!res.isValid);
    assert(res.errorMessage.find("cannot exceed 100%") != std::string::npos);

    // Valid interest
    res = Validator::parseAndValidateInterestRate("10.5", val);
    assert(res.isValid);
    assert(val == 10.5);
}

// Test 8: Input Validation - Zero and Negative Tenure (PRD Section 8)
void testValidationTenure() {
    double val;
    ValidationResult res;

    // Zero tenure
    res = Validator::parseAndValidateTenure("0", val);
    assert(!res.isValid);
    assert(res.errorMessage.find("greater than zero") != std::string::npos);

    // Negative tenure
    res = Validator::parseAndValidateTenure("-2", val);
    assert(!res.isValid);
    assert(res.errorMessage.find("greater than zero") != std::string::npos);

    // Valid tenure
    res = Validator::parseAndValidateTenure("5", val);
    assert(res.isValid);
    assert(val == 5.0);

    // Tenure limit check (> 100 years)
    ValidationResult limitRes = Validator::validateTenure(105.0, TenureUnit::YEARS);
    assert(!limitRes.isValid);
    assert(limitRes.errorMessage.find("cannot exceed 100 years") != std::string::npos);
}

// Test 9: Input Validation - Empty and Non-Numeric Input (PRD Section 8)
void testValidationEmptyAndNonNumeric() {
    double val;
    ValidationResult res;

    // Empty input
    res = Validator::parseAndValidatePrincipal("", val);
    assert(!res.isValid);
    assert(res.errorMessage.find("cannot be empty") != std::string::npos);

    res = Validator::parseAndValidatePrincipal("   ", val);
    assert(!res.isValid);
    assert(res.errorMessage.find("cannot be empty") != std::string::npos);

    // Non-numeric input
    res = Validator::parseAndValidatePrincipal("abc", val);
    assert(!res.isValid);
    assert(res.errorMessage.find("not a valid number") != std::string::npos);

    res = Validator::parseAndValidateInterestRate("10.5%", val);
    assert(!res.isValid);
    assert(res.errorMessage.find("Non-numeric") != std::string::npos);
}

// Test 10: Formatter - Currency and Indian Numbering System
void testFormatter() {
    std::string formatted = Formatter::formatCurrency(500000.0);
    // Should end with 5,00,000.00
    assert(formatted.find("5,00,000.00") != std::string::npos);

    std::string emiFormatted = Formatter::formatCurrency(10623.52);
    assert(emiFormatted.find("10,623.52") != std::string::npos);

    std::string largeFormatted = Formatter::formatCurrency(10796712.44);
    assert(largeFormatted.find("1,07,96,712.44") != std::string::npos);
}

int main() {
    Formatter::initializeConsoleEncoding();

    std::cout << "============================================================\n";
    std::cout << "           LoanEase C++ Test Suite Execution                \n";
    std::cout << "============================================================\n\n";

    RUN_TEST(testNormalLoan);
    RUN_TEST(testSmallLoan);
    RUN_TEST(testLargeLoan);
    RUN_TEST(testZeroInterestLoan);
    RUN_TEST(testTenureUnitsEquivalence);
    RUN_TEST(testValidationPrincipal);
    RUN_TEST(testValidationInterestRate);
    RUN_TEST(testValidationTenure);
    RUN_TEST(testValidationEmptyAndNonNumeric);
    RUN_TEST(testFormatter);

    std::cout << "\n============================================================\n";
    std::cout << "Test Summary: " << passedTests << " / " << totalTests << " passed.\n";
    std::cout << "============================================================\n";

    return (passedTests == totalTests) ? 0 : 1;
}
