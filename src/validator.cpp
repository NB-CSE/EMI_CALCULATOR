#include "validator.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <sstream>

namespace Validator {

std::string trim(const std::string& str) {
    std::string s = str;
    // Strip UTF-8 Byte Order Mark (BOM) if present: EF BB BF
    if (s.size() >= 3 &&
        static_cast<unsigned char>(s[0]) == 0xEF &&
        static_cast<unsigned char>(s[1]) == 0xBB &&
        static_cast<unsigned char>(s[2]) == 0xBF) {
        s = s.substr(3);
    }

    auto start = std::find_if_not(s.begin(), s.end(), [](unsigned char ch) {
        return std::isspace(ch) || ch == '\r';
    });
    auto end = std::find_if_not(s.rbegin(), s.rend(), [](unsigned char ch) {
        return std::isspace(ch) || ch == '\r';
    }).base();
    return (start < end) ? std::string(start, end) : std::string();
}

static bool parseDouble(const std::string& rawInput, double& outValue, std::string& parseError) {
    std::string s = trim(rawInput);
    if (s.empty()) {
        parseError = "Input cannot be empty. Please enter a value.";
        return false;
    }

    // Check for invalid spaces in between or unsupported characters
    try {
        size_t idx = 0;
        double val = std::stod(s, &idx);
        if (idx != s.length()) {
            parseError = "Invalid input: Non-numeric characters detected in '" + s + "'. Please enter a valid number.";
            return false;
        }
        if (std::isnan(val) || std::isinf(val)) {
            parseError = "Invalid input: Value must be a finite numerical number.";
            return false;
        }
        outValue = val;
        return true;
    } catch (const std::invalid_argument&) {
        parseError = "Invalid input: '" + s + "' is not a valid number. Please enter digits only.";
        return false;
    } catch (const std::out_of_range&) {
        parseError = "Invalid input: The number entered is out of acceptable range.";
        return false;
    }
}

ValidationResult validatePrincipal(double principal) {
    if (principal <= 0.0) {
        return ValidationResult::error("Principal amount must be greater than zero (P > 0).");
    }
    if (principal > 1e12) {
        return ValidationResult::error("Principal amount exceeds the maximum allowable limit (₹1,00,000 Crores).");
    }
    return ValidationResult::ok();
}

ValidationResult validateInterestRate(double annualInterestRate) {
    if (annualInterestRate < 0.0) {
        return ValidationResult::error("Annual interest rate cannot be negative (Rate >= 0%).");
    }
    if (annualInterestRate > 100.0) {
        return ValidationResult::error("Annual interest rate cannot exceed 100%.");
    }
    return ValidationResult::ok();
}

ValidationResult validateTenure(double tenureValue, TenureUnit unit) {
    if (tenureValue <= 0.0) {
        return ValidationResult::error("Loan tenure must be greater than zero.");
    }
    int months = convertTenureToMonths(tenureValue, unit);
    if (months <= 0) {
        return ValidationResult::error("Loan tenure converted to months must be at least 1 month.");
    }
    if (months > 1200) { // 100 years
        return ValidationResult::error("Loan tenure cannot exceed 100 years (1,200 months).");
    }
    return ValidationResult::ok();
}

ValidationResult parseAndValidatePrincipal(const std::string& rawInput, double& outPrincipal) {
    std::string err;
    if (!parseDouble(rawInput, outPrincipal, err)) {
        return ValidationResult::error(err);
    }
    return validatePrincipal(outPrincipal);
}

ValidationResult parseAndValidateInterestRate(const std::string& rawInput, double& outRate) {
    std::string err;
    if (!parseDouble(rawInput, outRate, err)) {
        return ValidationResult::error(err);
    }
    return validateInterestRate(outRate);
}

ValidationResult parseAndValidateTenure(const std::string& rawInput, double& outTenure) {
    std::string err;
    if (!parseDouble(rawInput, outTenure, err)) {
        return ValidationResult::error(err);
    }
    if (outTenure <= 0.0) {
        return ValidationResult::error("Loan tenure must be greater than zero.");
    }
    return ValidationResult::ok();
}

ValidationResult parseAndValidateTenureUnit(const std::string& rawInput, TenureUnit& outUnit) {
    std::string s = trim(rawInput);
    if (s.empty()) {
        outUnit = TenureUnit::YEARS; // Default to years if empty
        return ValidationResult::ok();
    }

    std::string lower = s;
    std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c) {
        return std::tolower(c);
    });

    if (lower == "1" || lower == "y" || lower == "years" || lower == "year" || lower == "yr") {
        outUnit = TenureUnit::YEARS;
        return ValidationResult::ok();
    } else if (lower == "2" || lower == "m" || lower == "months" || lower == "month" || lower == "mo") {
        outUnit = TenureUnit::MONTHS;
        return ValidationResult::ok();
    } else {
        return ValidationResult::error("Invalid choice. Please enter '1' / 'Y' for Years or '2' / 'M' for Months.");
    }
}

} // namespace Validator
