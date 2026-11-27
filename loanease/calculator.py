from dataclasses import dataclass
from enum import Enum
import math


class TenureUnit(Enum):
    YEARS = "years"
    MONTHS = "months"


@dataclass
class LoanInput:
    principal: float
    annual_interest_rate: float
    tenure_value: float
    tenure_unit: TenureUnit = TenureUnit.YEARS


@dataclass
class LoanSummary:
    principal: float
    annual_interest_rate: float
    tenure_months: int
    monthly_interest_rate: float
    monthly_emi: float
    total_payment: float
    total_interest: float


def convert_tenure_to_months(tenure_value: float, unit: TenureUnit) -> int:
    """Converts loan tenure into total number of months."""
    if unit == TenureUnit.YEARS:
        return int(round(tenure_value * 12.0))
    return int(round(tenure_value))


def calculate_emi(principal: float, annual_interest_rate: float, tenure_months: int) -> float:
    """
    Calculates monthly EMI using standard formula:
    EMI = [P * R * (1 + R)^N] / [(1 + R)^N - 1]
    
    If interest rate is 0%:
    EMI = P / N
    """
    if principal <= 0:
        raise ValueError("Principal amount must be greater than zero.")
    if annual_interest_rate < 0:
        raise ValueError("Annual interest rate cannot be negative.")
    if tenure_months <= 0:
        raise ValueError("Loan tenure must be greater than zero months.")

    # Convert annual interest rate into monthly decimal rate: R = Annual Rate / (12 * 100)
    monthly_rate = annual_interest_rate / (12.0 * 100.0)

    if monthly_rate == 0.0 or annual_interest_rate == 0.0:
        return principal / float(tenure_months)

    # Standard EMI formula
    power = math.pow(1.0 + monthly_rate, float(tenure_months))
    emi = (principal * monthly_rate * power) / (power - 1.0)
    return emi


def calculate_loan_summary(loan_input: LoanInput) -> LoanSummary:
    """
    Computes complete financial summary:
    - Monthly EMI
    - Total repayment amount = EMI * N (using unrounded EMI per PRD FR-03)
    - Total interest payable = Total Payment - Principal
    """
    tenure_months = convert_tenure_to_months(loan_input.tenure_value, loan_input.tenure_unit)
    emi = calculate_emi(loan_input.principal, loan_input.annual_interest_rate, tenure_months)

    total_payment = emi * tenure_months
    total_interest = total_payment - loan_input.principal

    if abs(total_interest) < 1e-9:
        total_interest = 0.0
        total_payment = loan_input.principal

    monthly_rate = loan_input.annual_interest_rate / (12.0 * 100.0)

    return LoanSummary(
        principal=loan_input.principal,
        annual_interest_rate=loan_input.annual_interest_rate,
        tenure_months=tenure_months,
        monthly_interest_rate=monthly_rate,
        monthly_emi=emi,
        total_payment=total_payment,
        total_interest=total_interest,
    )
