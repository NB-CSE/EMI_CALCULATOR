# Loan EMI Calculator

[![CI Verification](https://github.com/NB-CSE/EMI_CALCULATOR/actions/workflows/ci.yml/badge.svg)](https://github.com/NB-CSE/EMI_CALCULATOR/actions/workflows/ci.yml)
[![GitHub Pages](https://github.com/NB-CSE/EMI_CALCULATOR/actions/workflows/deploy.yml/badge.svg)](https://nb-cse.github.io/EMI_CALCULATOR/)

A simple, accurate, and interactive Loan EMI Calculator implemented in C++ and Python. It calculates monthly installments (EMI), total interest payable, and total loan repayment using the standard reducing-balance loan formula.

👉 **Live Web App:** **[https://nb-cse.github.io/EMI_CALCULATOR/](https://nb-cse.github.io/EMI_CALCULATOR/)**

---

## Features

- **Standard EMI Formula**: Calculates monthly installments accurately using reducing-balance amortization.
- **Zero-Interest Loan Support**: Correctly handles 0% interest loans without division-by-zero errors ($EMI = P / N$).
- **Flexible Tenure**: Enter loan duration in either **Years** or **Months**.
- **Indian Currency Formatting**: Displays amounts with the rupee symbol (`₹`), 2 decimal places, and Indian comma grouping (lakhs & crores).
- **Interactive Web Interface**: Clean, responsive UI with sliders and visual principal vs interest breakdown.
- **Console Application**: Fast, lightweight C++ CLI with input validation against empty, negative, or non-numeric inputs.

---

## How It Works

### EMI Formula ($R > 0$)

$$EMI = \frac{P \times R \times (1 + R)^N}{(1 + R)^N - 1}$$

Where:
- **$P$** = Principal loan amount
- **$R$** = Monthly interest rate in decimal form:
  $$R = \frac{\text{Annual Interest Rate}}{12 \times 100}$$
- **$N$** = Total number of monthly installments

### Zero-Interest Loans ($R = 0$)

$$EMI = \frac{P}{N}$$

### Total Payment & Interest

$$\text{Total Payment} = EMI \times N$$
$$\text{Total Interest} = \text{Total Payment} - P$$

*Note: Totals are calculated using the unrounded EMI value before formatting for display.*

---

## Getting Started

### 1. Web Application (Localhost)

Start the local server:
```bash
python server.py
```
Then open your browser at:
**[http://localhost:8080](http://localhost:8080)**

---

### 2. C++ Console Application

Compile using `g++`:
```bash
g++ -O2 main.cpp -o emi_calculator.exe
```

Run the application:
```bash
.\emi_calculator.exe
```

Example run:
```
============================================================
                   EMI Calculator                           
============================================================

Enter loan amount (₹): 500000
Enter annual interest rate (%): 10
Select tenure unit [1 = Years, 2 = Months] (Default: 1): 1
Enter tenure (in Years): 5

------------------------------------------------------------
                    LOAN SUMMARY                            
------------------------------------------------------------
 Principal Amount         : ₹5,00,000.00
 Annual Interest Rate     : 10.00 %
 Loan Tenure              : 60 Months (5 Years)
------------------------------------------------------------
 Monthly EMI              : ₹10,623.52
 Total Interest           : ₹1,37,411.34
 Total Repayment          : ₹6,37,411.34
------------------------------------------------------------
 Breakdown: Principal 78.4% | Interest 21.6%
------------------------------------------------------------

 Yearly Schedule Preview:
 Year        Principal Paid     Interest Paid           Balance
 --------------------------------------------------------------
 Year 1        ₹81,134.06      ₹46,348.21    ₹4,18,865.94
 Year 2        ₹89,629.86      ₹37,852.41    ₹3,29,236.08
 Year 3        ₹99,015.27      ₹28,466.99    ₹2,30,220.81
 Year 4      ₹1,09,383.47      ₹18,098.80    ₹1,20,837.34
 Year 5      ₹1,20,837.34       ₹6,644.92           ₹0.00
 --------------------------------------------------------------

Calculate another loan? (y/n) [default: y]: n

Exiting calculator.
```

---

### 3. Python CLI

```bash
python loanease_cli.py
```

---

## Running Tests

Unit tests are included to verify calculations against test cases (normal loan, small loan, large loan, zero interest, and input validation):

```bash
# Python test suite
python -m unittest discover tests

# C++ test suite
g++ -std=c++17 -I./include src/calculator.cpp src/validator.cpp src/formatter.cpp tests/test_calculator.cpp -o tests/test_calculator.exe
.\tests\test_calculator.exe
```
