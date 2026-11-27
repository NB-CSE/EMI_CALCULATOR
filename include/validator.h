#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <string>
#include "calculator.h"

struct ValidationResult {
    bool isValid;
    std::string errorMessage;

    static ValidationResult ok() {
        return {true, ""};
    }

    static ValidationResult error(const std::string& message) {
        return {false, message};
    }
};

namespace Validator {
    // String trimming utility
    std::string trim(const std::string& str);

    // Numeric validations
    ValidationResult validatePrincipal(double principal);
    ValidationResult validateInterestRate(double annualInterestRate);
    ValidationResult validateTenure(double tenureValue, TenureUnit unit);

    // Raw string input parsing and validation
    ValidationResult parseAndValidatePrincipal(const std::string& rawInput, double& outPrincipal);
    ValidationResult parseAndValidateInterestRate(const std::string& rawInput, double& outRate);
    ValidationResult parseAndValidateTenure(const std::string& rawInput, double& outTenure);
    ValidationResult parseAndValidateTenureUnit(const std::string& rawInput, TenureUnit& outUnit);
}

#endif // VALIDATOR_H
