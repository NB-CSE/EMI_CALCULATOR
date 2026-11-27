from .calculator import LoanSummary


def format_indian_grouping(integer_part: int) -> str:
    s = str(integer_part)
    if len(s) <= 3:
        return s

    last_three = s[-3:]
    remaining = s[:-3]

    result = []
    while len(remaining) > 2:
        result.insert(0, remaining[-2:])
        remaining = remaining[:-2]
    if remaining:
        result.insert(0, remaining)

    return ",".join(result) + "," + last_three


def format_currency(amount: float, use_indian_grouping: bool = True) -> str:
    """Formats a number into Indian currency format with ₹ and 2 decimal places."""
    is_negative = amount < 0
    amount = abs(amount)

    rounded = round(amount, 2)
    integer_part = int(rounded)
    decimal_part = int(round((rounded - integer_part) * 100))
    if decimal_part >= 100:
        integer_part += 1
        decimal_part -= 100

    int_str = format_indian_grouping(integer_part) if use_indian_grouping else f"{integer_part:,}"
    dec_str = f"{decimal_part:02d}"

    prefix = "-" if is_negative else ""
    return f"{prefix}₹{int_str}.{dec_str}"


def display_summary(summary: LoanSummary) -> None:
    line = "=" * 60
    subline = "-" * 60

    print(f"\n{line}")
    print("             LOANEASE - FINANCIAL SUMMARY                  ")
    print(line)

    tenure_years = summary.tenure_months // 12
    rem_months = summary.tenure_months % 12
    tenure_str = f"{summary.tenure_months} Months"
    if rem_months == 0:
        tenure_str += f" ({tenure_years} Years)"
    elif tenure_years > 0:
        tenure_str += f" ({tenure_years} Years {rem_months} Months)"

    print(f" {'Principal Loan Amount':<25}: {format_currency(summary.principal)}")
    print(f" {'Annual Interest Rate':<25}: {summary.annual_interest_rate:.2f} %")
    print(f" {'Loan Tenure':<25}: {tenure_str}")

    print(subline)
    print(f" {'Monthly EMI':<25}: {format_currency(summary.monthly_emi)}")
    print(f" {'Total Interest Payable':<25}: {format_currency(summary.total_interest)}")
    print(f" {'Total Repayment Amount':<25}: {format_currency(summary.total_payment)}")
    print(line)

    if summary.total_payment > 0:
        principal_pct = (summary.principal / summary.total_payment) * 100.0
        interest_pct = (summary.total_interest / summary.total_payment) * 100.0
    else:
        principal_pct, interest_pct = 100.0, 0.0

    print(f" [Breakdown] Principal: {principal_pct:.1f}% | Interest: {interest_pct:.1f}%")
    print(f"{line}\n")
