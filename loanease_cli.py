#!/usr/bin/env python3
"""
LoanEase - Interactive Loan EMI Calculator (Python CLI)
"""
import sys
from loanease.calculator import LoanInput, calculate_loan_summary
from loanease.validator import (
    parse_and_validate_principal,
    parse_and_validate_interest_rate,
    parse_and_validate_tenure,
    parse_and_validate_tenure_unit,
    validate_tenure,
)
from loanease.formatter import display_summary


def prompt_principal() -> float:
    while True:
        try:
            raw = input("Enter Principal Loan Amount (e.g., 500000): ")
        except (EOFError, KeyboardInterrupt):
            sys.exit(0)
        res, val = parse_and_validate_principal(raw)
        if res.is_valid and val is not None:
            return val
        print(f" [Error] {res.error_message}\n")


def prompt_interest_rate() -> float:
    while True:
        try:
            raw = input("Enter Annual Interest Rate in % (e.g., 10.5 or 0 for 0%): ")
        except (EOFError, KeyboardInterrupt):
            sys.exit(0)
        res, val = parse_and_validate_interest_rate(raw)
        if res.is_valid and val is not None:
            return val
        print(f" [Error] {res.error_message}\n")


def prompt_tenure():
    # 1. Prompt for tenure unit
    while True:
        try:
            unit_raw = input("Select Tenure Unit [1 for Years, 2 for Months] (Default: 1): ")
        except (EOFError, KeyboardInterrupt):
            sys.exit(0)
        unit_res, unit = parse_and_validate_tenure_unit(unit_raw)
        if unit_res.is_valid:
            break
        print(f" [Error] {unit_res.error_message}\n")

    # 2. Prompt for tenure duration in the selected unit
    unit_label = "Years" if unit.value == "years" else "Months"
    while True:
        try:
            tenure_raw = input(f"Enter Loan Tenure (in {unit_label}): ")
        except (EOFError, KeyboardInterrupt):
            sys.exit(0)
        res, val = parse_and_validate_tenure(tenure_raw)
        if not res.is_valid or val is None:
            print(f" [Error] {res.error_message}\n")
            continue

        tenure_res = validate_tenure(val, unit)
        if not tenure_res.is_valid:
            print(f" [Error] {tenure_res.error_message}\n")
            continue

        return val, unit


def main():
    print("=" * 60)
    print("           LoanEase - Loan EMI Calculator v1.0              ")
    print("        Accurate Financial Planning & Calculation           ")
    print("=" * 60)
    print("Calculate your monthly EMI, total interest, and repayment.\n")

    while True:
        principal = prompt_principal()
        rate = prompt_interest_rate()
        tenure_val, tenure_unit = prompt_tenure()

        loan_input = LoanInput(
            principal=principal,
            annual_interest_rate=rate,
            tenure_value=tenure_val,
            tenure_unit=tenure_unit,
        )

        try:
            summary = calculate_loan_summary(loan_input)
            display_summary(summary)
        except Exception as e:
            print(f"\n[Calculation Error] {e}\n")

        try:
            choice = input("Would you like to calculate another loan? (Y/N, default Y): ").strip().lower()
        except (EOFError, KeyboardInterrupt):
            break

        if choice in ("n", "no", "2"):
            break
        print()

    print("\nThank you for using LoanEase! Have a financially secure day.")


if __name__ == "__main__":
    main()
