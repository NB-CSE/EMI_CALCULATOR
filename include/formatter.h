#ifndef FORMATTER_H
#define FORMATTER_H

#include <string>
#include "calculator.h"

namespace Formatter {
    // Formats a monetary number with the Indian Rupee symbol (₹) and 2 decimal places.
    // Supports the Indian numbering format (e.g. ₹5,00,000.00, ₹10,623.52)
    std::string formatCurrency(double amount, bool useIndianGrouping = true);

    // Prints a clean, professional financial summary card to standard output
    void displaySummary(const LoanSummary& summary);

    // Ensures console is configured for UTF-8 output on Windows
    void initializeConsoleEncoding();
}

#endif // FORMATTER_H
