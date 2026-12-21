#include "DateValidator.h"

#include <cctype>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace {

// Returns true if every character in the given range is an ASCII decimal digit.
bool areAllDigits(const std::string& text, std::size_t start, std::size_t length) {
    for (std::size_t i = 0; i < length; ++i) {
        const unsigned char ch = static_cast<unsigned char>(text[start + i]);
        if (!std::isdigit(ch)) {
            return false;
        }
    }
    return true;
}

// Parses a fixed-width non-negative integer from a verified digit substring.
int parseDigits(const std::string& text, std::size_t start, std::size_t length) {
    int result = 0;
    for (std::size_t i = 0; i < length; ++i) {
        result = result * 10 + (text[start + i] - '0');
    }
    return result;
}

} // namespace

bool DateValidator::isLeapYear(int year) {
    if (year <= 0) {
        return false;
    }
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int DateValidator::daysInMonth(int year, int month) {
    if (year <= 0 || month < 1 || month > 12) {
        return 0;
    }

    switch (month) {
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
            return 31;
        case 4:
        case 6:
        case 9:
        case 11:
            return 30;
        case 2:
            return isLeapYear(year) ? 29 : 28;
        default:
            return 0;
    }
}

bool DateValidator::isValidDate(const std::string& date) {
    // Strictly require ISO-8601 format: YYYY-MM-DD (exactly 10 characters).
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }

    if (!areAllDigits(date, 0, 4) ||
        !areAllDigits(date, 5, 2) ||
        !areAllDigits(date, 8, 2)) {
        return false;
    }

    const int year  = parseDigits(date, 0, 4);
    const int month = parseDigits(date, 5, 2);
    const int day   = parseDigits(date, 8, 2);

    const int maxDays = daysInMonth(year, month);
    return maxDays > 0 && day >= 1 && day <= maxDays;
}

std::string DateValidator::getCurrentDate() {
    const std::time_t now = std::time(nullptr);
    if (now == static_cast<std::time_t>(-1)) {
        return std::string();
    }

    std::tm localTime{};
#if defined(_WIN32)
    if (localtime_s(&localTime, &now) != 0) {
        return std::string();
    }
#else
    if (localtime_r(&now, &localTime) == nullptr) {
        return std::string();
    }
#endif

    std::ostringstream out;
    out << std::setfill('0')
        << std::setw(4) << (localTime.tm_year + 1900) << '-'
        << std::setw(2) << (localTime.tm_mon + 1) << '-'
        << std::setw(2) << localTime.tm_mday;
    return out.str();
}

bool DateValidator::isExpired(const std::string& expiryDate) {
    return isExpired(expiryDate, getCurrentDate());
}

bool DateValidator::isExpired(const std::string& expiryDate, const std::string& today) {
    // Fail closed: any malformed date is treated as expired so invalid items cannot be sold.
    if (!isValidDate(expiryDate) || !isValidDate(today)) {
        return true;
    }

    // Both dates are zero-padded YYYY-MM-DD, so lexicographical order matches chronological order.
    // A product expiring today (expiryDate == today) is still valid.
    return expiryDate < today;
}
