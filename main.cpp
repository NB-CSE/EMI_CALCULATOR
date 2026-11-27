#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <cctype>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Formats amount with Indian Rupee symbol and Indian numbering (lakhs & crores)
string formatCurrency(double amount) {
    bool isNegative = (amount < 0.0);
    amount = abs(amount);

    double rounded = round(amount * 100.0) / 100.0;
    long long integerPart = static_cast<long long>(rounded);
    long long decimalPart = static_cast<long long>(round((rounded - integerPart) * 100.0));

    if (decimalPart >= 100) {
        integerPart += 1;
        decimalPart -= 100;
    }

    string s = to_string(integerPart);
    string formattedInt = s;

    // Apply Indian numbering commas: last 3 digits, then pairs of 2
    if (s.length() > 3) {
        string lastThree = s.substr(s.length() - 3);
        string rest = s.substr(0, s.length() - 3);
        string grouped = "";

        while (rest.length() > 2) {
            grouped = "," + rest.substr(rest.length() - 2) + grouped;
            rest = rest.substr(0, rest.length() - 2);
        }
        formattedInt = rest + grouped + "," + lastThree;
    }

    ostringstream oss;
    if (isNegative) {
        oss << "-";
    }
    oss << "\xE2\x82\xB9" << formattedInt << "." << setw(2) << setfill('0') << decimalPart;
    return oss.str();
}

// Cleans input strings, strips carriage returns and UTF-8 BOM
string cleanInput(const string& str) {
    string s = str;
    if (s.size() >= 3 &&
        static_cast<unsigned char>(s[0]) == 0xEF &&
        static_cast<unsigned char>(s[1]) == 0xBB &&
        static_cast<unsigned char>(s[2]) == 0xBF) {
        s = s.substr(3);
    }

    auto start = find_if_not(s.begin(), s.end(), [](unsigned char c) {
        return isspace(c) || c == '\r';
    });
    auto end = find_if_not(s.rbegin(), s.rend(), [](unsigned char c) {
        return isspace(c) || c == '\r';
    }).base();

    return (start < end) ? string(start, end) : "";
}

// Standard Reducing-Balance EMI calculation
double calculateEMI(double principal, double annualRate, int months) {
    if (months <= 0) return 0.0;
    if (annualRate <= 0.0) {
        return principal / months;
    }

    double monthlyRate = annualRate / (12.0 * 100.0);
    double factor = pow(1.0 + monthlyRate, static_cast<double>(months));
    return (principal * monthlyRate * factor) / (factor - 1.0);
}

// Validated reader for numerical values
bool readDouble(const string& prompt, double& outValue, double minVal, double maxVal, const string& label) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return false;
        }

        string cleaned = cleanInput(line);
        if (cleaned.empty()) {
            cout << "  [!] " << label << " cannot be empty. Please enter a value.\n\n";
            continue;
        }

        try {
            size_t idx = 0;
            double parsed = stod(cleaned, &idx);
            if (idx != cleaned.length()) {
                cout << "  [!] Invalid input: Contains non-numeric characters. Please enter a valid number.\n\n";
                continue;
            }
            if (isnan(parsed) || isinf(parsed)) {
                cout << "  [!] Please enter a finite numerical value.\n\n";
                continue;
            }
            if (parsed < minVal) {
                cout << "  [!] " << label << " must be at least " << minVal << ".\n\n";
                continue;
            }
            if (parsed > maxVal) {
                cout << "  [!] " << label << " exceeds the allowable maximum.\n\n";
                continue;
            }

            outValue = parsed;
            return true;
        } catch (const invalid_argument&) {
            cout << "  [!] '" << cleaned << "' is not a valid number. Please enter digits only.\n\n";
        } catch (const out_of_range&) {
            cout << "  [!] Number is out of acceptable range.\n\n";
        }
    }
}

// Prompts user for loan tenure duration and unit (Years or Months)
bool readTenure(int& outMonths) {
    int choice = 1;

    while (true) {
        cout << "Select tenure unit [1 = Years, 2 = Months] (Default: 1): ";
        string line;
        if (!getline(cin, line)) return false;

        string s = cleanInput(line);
        if (s.empty() || s == "1" || s == "y" || s == "years" || s == "yr") {
            choice = 1;
            break;
        } else if (s == "2" || s == "m" || s == "months" || s == "mo") {
            choice = 2;
            break;
        } else {
            cout << "  [!] Invalid choice. Enter 1 for Years or 2 for Months.\n\n";
        }
    }

    string unitLabel = (choice == 1) ? "Years" : "Months";
    double tenureInput = 0.0;
    double maxTenure = (choice == 1) ? 100.0 : 1200.0;

    if (!readDouble("Enter tenure (in " + unitLabel + "): ", tenureInput, 0.08, maxTenure, "Tenure")) {
        return false;
    }

    if (choice == 1) {
        outMonths = static_cast<int>(round(tenureInput * 12.0));
    } else {
        outMonths = static_cast<int>(round(tenureInput));
    }

    if (outMonths <= 0) outMonths = 1;
    return true;
}

// Prints the financial loan summary
void printSummary(double principal, double annualRate, int months, double emi, double totalPayment, double totalInterest) {
    cout << "\n------------------------------------------------------------\n";
    cout << "                    LOAN SUMMARY                            \n";
    cout << "------------------------------------------------------------\n";

    int years = months / 12;
    int remMonths = months % 12;
    string tenureStr = to_string(months) + " Months";
    if (remMonths == 0) {
        tenureStr += " (" + to_string(years) + " Years)";
    } else if (years > 0) {
        tenureStr += " (" + to_string(years) + " Y " + to_string(remMonths) + " M)";
    }

    cout << left << setw(26) << " Principal Amount" << ": " << formatCurrency(principal) << "\n";
    cout << left << setw(26) << " Annual Interest Rate" << ": " << fixed << setprecision(2) << annualRate << " %\n";
    cout << left << setw(26) << " Loan Tenure" << ": " << tenureStr << "\n";
    cout << "------------------------------------------------------------\n";
    cout << left << setw(26) << " Monthly EMI" << ": " << formatCurrency(emi) << "\n";
    cout << left << setw(26) << " Total Interest" << ": " << formatCurrency(totalInterest) << "\n";
    cout << left << setw(26) << " Total Repayment" << ": " << formatCurrency(totalPayment) << "\n";
    cout << "------------------------------------------------------------\n";

    double pPct = (totalPayment > 0.0) ? (principal / totalPayment) * 100.0 : 100.0;
    double iPct = (totalPayment > 0.0) ? (totalInterest / totalPayment) * 100.0 : 0.0;

    cout << " Breakdown: Principal " << fixed << setprecision(1) << pPct << "% | Interest " << iPct << "%\n";
    cout << "------------------------------------------------------------\n";

    // Optional Year-by-Year Schedule Preview
    double monthlyRate = annualRate / (12.0 * 100.0);
    double balance = principal;

    cout << "\n Yearly Schedule Preview:\n";
    cout << " " << left << setw(8) << "Year" 
         << right << setw(18) << "Principal Paid" 
         << right << setw(18) << "Interest Paid" 
         << right << setw(18) << "Balance" << "\n";
    cout << " " << string(62, '-') << "\n";

    int curYear = 1;
    double yrPrincipal = 0.0;
    double yrInterest = 0.0;

    for (int m = 1; m <= months; ++m) {
        double intPart = monthlyRate * balance;
        double prinPart = emi - intPart;
        balance = max(0.0, balance - prinPart);

        yrPrincipal += prinPart;
        yrInterest += intPart;

        if (m % 12 == 0 || m == months) {
            cout << " " << left << setw(8) << ("Year " + to_string(curYear))
                 << right << setw(18) << formatCurrency(yrPrincipal)
                 << right << setw(18) << formatCurrency(yrInterest)
                 << right << setw(18) << formatCurrency(balance) << "\n";
            curYear++;
            yrPrincipal = 0.0;
            yrInterest = 0.0;
        }
    }
    cout << " " << string(62, '-') << "\n\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    cout << "============================================================\n";
    cout << "                   EMI Calculator                           \n";
    cout << "============================================================\n\n";

    while (true) {
        double principal = 0.0;
        double annualRate = 0.0;
        int months = 0;

        if (!readDouble("Enter loan amount (\xE2\x82\xB9): ", principal, 1.0, 1e11, "Loan amount")) {
            break;
        }

        if (!readDouble("Enter annual interest rate (%): ", annualRate, 0.0, 100.0, "Interest rate")) {
            break;
        }

        if (!readTenure(months)) {
            break;
        }

        double emi = calculateEMI(principal, annualRate, months);
        double totalPayment = emi * months;
        double totalInterest = totalPayment - principal;
        if (abs(totalInterest) < 1e-9) totalInterest = 0.0;

        printSummary(principal, annualRate, months, emi, totalPayment, totalInterest);

        cout << "Calculate another loan? (y/n) [default: y]: ";
        string choice;
        if (!getline(cin, choice)) {
            break;
        }

        string s = cleanInput(choice);
        if (!s.empty() && (s[0] == 'n' || s[0] == 'N')) {
            break;
        }
        cout << "\n";
    }

    cout << "\nExiting calculator.\n";
    return 0;
}
