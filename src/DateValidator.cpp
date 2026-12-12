#include "DateValidator.h"

bool DateValidator::isLeapYear(int) {
    // TODO(member 1): Gregorian leap-year rule.
    return false;
}
int DateValidator::daysInMonth(int, int) {
    // TODO(member 1): validate month and handle February.
    return 0;
}
bool DateValidator::isValidDate(const std::string&) {
    // TODO(member 1): strict ISO format and calendar validation.
    return false;
}
std::string DateValidator::getCurrentDate() {
    // TODO(member 1): local system date using <ctime>.
    return std::string();
}
bool DateValidator::isExpired(const std::string& expiryDate) {
    return isExpired(expiryDate, getCurrentDate());
}
bool DateValidator::isExpired(const std::string&, const std::string&) {
    // TODO(member 1): reject invalid dates; compare normalized dates.
    // Fail closed until implemented so purchases cannot bypass expiry.
    return true;
}
