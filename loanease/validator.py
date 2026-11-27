from dataclasses import dataclass
import math
from typing import Tuple, Optional
from .calculator import TenureUnit, convert_tenure_to_months


@dataclass
class ValidationResult:
    is_valid: bool
    error_message: str = ""

    @classmethod
    def ok(cls) -> "ValidationResult":
        return cls(is_valid=True, error_message="")

    @classmethod
    def error(cls, message: str) -> "ValidationResult":
        return cls(is_valid=False, error_message=message)


def _clean_str(raw_input: str) -> str:
    return raw_input.strip().lstrip("\ufeff").replace("\r", "")


def _parse_float(raw_input: str) -> Tuple[bool, Optional[float], str]:
    cleaned = _clean_str(raw_input)
    if not cleaned:
        return False, None, "Input cannot be empty. Please enter a value."
    try:
        val = float(cleaned)
        if math.isnan(val) or math.isinf(val):
            return False, None, "Invalid input: Value must be a finite numerical number."
        return True, val, ""
    except ValueError:
        return False, None, f"Invalid input: '{cleaned}' is not a valid number. Please enter digits only."


def validate_principal(principal: float) -> ValidationResult:
    if principal <= 0.0:
        return ValidationResult.error("Principal amount must be greater than zero (P > 0).")
    if principal > 1e12:
        return ValidationResult.error("Principal amount exceeds the maximum allowable limit (₹1,00,000 Crores).")
    return ValidationResult.ok()


def validate_interest_rate(annual_interest_rate: float) -> ValidationResult:
    if annual_interest_rate < 0.0:
        return ValidationResult.error("Annual interest rate cannot be negative (Rate >= 0%).")
    if annual_interest_rate > 100.0:
        return ValidationResult.error("Annual interest rate cannot exceed 100%.")
    return ValidationResult.ok()


def validate_tenure(tenure_value: float, unit: TenureUnit) -> ValidationResult:
    if tenure_value <= 0.0:
        return ValidationResult.error("Loan tenure must be greater than zero.")
    months = convert_tenure_to_months(tenure_value, unit)
    if months <= 0:
        return ValidationResult.error("Loan tenure converted to months must be at least 1 month.")
    if months > 1200:
        return ValidationResult.error("Loan tenure cannot exceed 100 years (1,200 months).")
    return ValidationResult.ok()


def parse_and_validate_principal(raw_input: str) -> Tuple[ValidationResult, Optional[float]]:
    ok, val, err = _parse_float(raw_input)
    if not ok:
        return ValidationResult.error(err), None
    res = validate_principal(val)
    if not res.is_valid:
        return res, None
    return ValidationResult.ok(), val


def parse_and_validate_interest_rate(raw_input: str) -> Tuple[ValidationResult, Optional[float]]:
    ok, val, err = _parse_float(raw_input)
    if not ok:
        return ValidationResult.error(err), None
    res = validate_interest_rate(val)
    if not res.is_valid:
        return res, None
    return ValidationResult.ok(), val


def parse_and_validate_tenure(raw_input: str) -> Tuple[ValidationResult, Optional[float]]:
    ok, val, err = _parse_float(raw_input)
    if not ok:
        return ValidationResult.error(err), None
    if val <= 0.0:
        return ValidationResult.error("Loan tenure must be greater than zero."), None
    return ValidationResult.ok(), val


def parse_and_validate_tenure_unit(raw_input: str) -> Tuple[ValidationResult, TenureUnit]:
    cleaned = _clean_str(raw_input).lower()
    if not cleaned:
        return ValidationResult.ok(), TenureUnit.YEARS
    if cleaned in ("1", "y", "years", "year", "yr"):
        return ValidationResult.ok(), TenureUnit.YEARS
    elif cleaned in ("2", "m", "months", "month", "mo"):
        return ValidationResult.ok(), TenureUnit.MONTHS
    else:
        return ValidationResult.error("Invalid choice. Please enter '1' / 'Y' for Years or '2' / 'M' for Months."), TenureUnit.YEARS
