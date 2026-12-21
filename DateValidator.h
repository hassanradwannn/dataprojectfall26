#ifndef DATE_VALIDATOR_H
#define DATE_VALIDATOR_H

#include <string>

// Member 1: expiry validation. Dates use YYYY-MM-DD.
class DateValidator {
public:
    static bool isLeapYear(int year);
    static int daysInMonth(int year, int month);
    static bool isValidDate(const std::string& date);
    static std::string getCurrentDate();
    // Invalid date/current date must fail closed. Expiry today is valid.
    static bool isExpired(const std::string& expiryDate);
    // Explicit reference date makes boundary tests deterministic.
    static bool isExpired(const std::string& expiryDate, const std::string& today);
};

#endif
