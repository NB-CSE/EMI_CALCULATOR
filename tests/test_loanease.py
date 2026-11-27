import unittest
import math
from loanease.calculator import (
    TenureUnit,
    LoanInput,
    calculate_emi,
    calculate_loan_summary,
    convert_tenure_to_months,
)
from loanease.validator import (
    validate_principal,
    validate_interest_rate,
    validate_tenure,
    parse_and_validate_principal,
    parse_and_validate_interest_rate,
    parse_and_validate_tenure,
    parse_and_validate_tenure_unit,
)
from loanease.formatter import format_currency


class TestLoanEaseCalculator(unittest.TestCase):
    def test_normal_loan(self):
        """P = 5,00,000, 10% annual, 5 years -> EMI ~ 10,623.52"""
        inp = LoanInput(500000.0, 10.0, 5.0, TenureUnit.YEARS)
        summary = calculate_loan_summary(inp)

        self.assertEqual(summary.tenure_months, 60)
        self.assertAlmostEqual(summary.monthly_emi, 10623.52, places=2)
        self.assertAlmostEqual(summary.total_payment, 637411.34, places=1)
        self.assertAlmostEqual(summary.total_interest, 137411.34, places=1)

    def test_small_loan(self):
        """P = 50,000, 8% annual, 2 years -> EMI ~ 2,261.36"""
        inp = LoanInput(50000.0, 8.0, 2.0, TenureUnit.YEARS)
        summary = calculate_loan_summary(inp)

        self.assertEqual(summary.tenure_months, 24)
        self.assertAlmostEqual(summary.monthly_emi, 2261.36, places=2)
        self.assertAlmostEqual(summary.total_payment, 54272.75, places=1)
        self.assertAlmostEqual(summary.total_interest, 4272.75, places=1)

    def test_large_loan(self):
        """P = 50,00,000, 9% annual, 20 years -> EMI ~ 44,986.30"""
        inp = LoanInput(5000000.0, 9.0, 20.0, TenureUnit.YEARS)
        summary = calculate_loan_summary(inp)

        self.assertEqual(summary.tenure_months, 240)
        self.assertAlmostEqual(summary.monthly_emi, 44986.30, places=2)
        self.assertAlmostEqual(summary.total_payment, 10796711.47, places=0)
        self.assertAlmostEqual(summary.total_interest, 5796711.47, places=0)

    def test_zero_interest_loan(self):
        """P = 1,20,000, 0% annual, 2 years -> EMI = 5,000.00"""
        inp = LoanInput(120000.0, 0.0, 2.0, TenureUnit.YEARS)
        summary = calculate_loan_summary(inp)

        self.assertEqual(summary.tenure_months, 24)
        self.assertAlmostEqual(summary.monthly_emi, 5000.00, places=2)
        self.assertAlmostEqual(summary.total_payment, 120000.00, places=2)
        self.assertAlmostEqual(summary.total_interest, 0.00, places=2)

    def test_tenure_equivalence(self):
        """5 years tenure == 60 months tenure"""
        inp_y = LoanInput(300000.0, 12.0, 3.0, TenureUnit.YEARS)
        inp_m = LoanInput(300000.0, 12.0, 36.0, TenureUnit.MONTHS)
        s_y = calculate_loan_summary(inp_y)
        s_m = calculate_loan_summary(inp_m)

        self.assertEqual(s_y.tenure_months, s_m.tenure_months)
        self.assertAlmostEqual(s_y.monthly_emi, s_m.monthly_emi, places=4)
        self.assertAlmostEqual(s_y.total_payment, s_m.total_payment, places=4)
        self.assertAlmostEqual(s_y.total_interest, s_m.total_interest, places=4)


class TestLoanEaseValidation(unittest.TestCase):
    def test_negative_principal(self):
        res, val = parse_and_validate_principal("-50000")
        self.assertFalse(res.is_valid)
        self.assertIn("greater than zero", res.error_message)

    def test_zero_principal(self):
        res, val = parse_and_validate_principal("0")
        self.assertFalse(res.is_valid)
        self.assertIn("greater than zero", res.error_message)

    def test_negative_interest(self):
        res, val = parse_and_validate_interest_rate("-5")
        self.assertFalse(res.is_valid)
        self.assertIn("cannot be negative", res.error_message)

    def test_zero_tenure(self):
        res, val = parse_and_validate_tenure("0")
        self.assertFalse(res.is_valid)
        self.assertIn("greater than zero", res.error_message)

    def test_empty_input(self):
        res, val = parse_and_validate_principal("")
        self.assertFalse(res.is_valid)
        self.assertIn("cannot be empty", res.error_message)

        res, val = parse_and_validate_principal("   ")
        self.assertFalse(res.is_valid)
        self.assertIn("cannot be empty", res.error_message)

    def test_non_numeric_input(self):
        res, val = parse_and_validate_principal("abc")
        self.assertFalse(res.is_valid)
        self.assertIn("not a valid number", res.error_message)

    def test_tenure_unit_parsing(self):
        res, unit = parse_and_validate_tenure_unit("1")
        self.assertTrue(res.is_valid)
        self.assertEqual(unit, TenureUnit.YEARS)

        res, unit = parse_and_validate_tenure_unit("m")
        self.assertTrue(res.is_valid)
        self.assertEqual(unit, TenureUnit.MONTHS)

        res, unit = parse_and_validate_tenure_unit("invalid")
        self.assertFalse(res.is_valid)


class TestLoanEaseFormatter(unittest.TestCase):
    def test_format_currency(self):
        formatted = format_currency(500000.0)
        self.assertIn("5,00,000.00", formatted)

        emi_str = format_currency(10623.52)
        self.assertIn("10,623.52", emi_str)

        large_str = format_currency(10796712.44)
        self.assertIn("1,07,96,712.44", large_str)


if __name__ == "__main__":
    unittest.main()
