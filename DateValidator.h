#ifndef DATE_VALIDATOR_H
#define DATE_VALIDATOR_H

#include <string>

class DateValidator {
public:
    static bool isLeapYear(int year);
    static int daysInMonth(int year, int month);
    static bool isValidDate(const std::string& date);
    static std::string getCurrentDate();
    static bool isExpired(const std::string& expiryDate);
    static bool isExpired(const std::string& expiryDate, const std::string& today);
};

#endif
