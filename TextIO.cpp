#include "TextIO.h"

#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <istream>
#include <limits>

bool TextIO::readLine(std::istream& input, std::string& line) {
    if (!std::getline(input, line)) {
        line.clear();
        return false;
    }

    // Normalize Windows CRLF line endings so callers always receive clean lines.
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    return true;
}

bool TextIO::splitFields(const std::string& line, char delimiter, std::string fields[], int expectedCount) {
    if (fields == nullptr || expectedCount <= 0) {
        return false;
    }

    int fieldIndex = 0;
    std::size_t start = 0;

    while (true) {
        const std::size_t delimPos = line.find(delimiter, start);
        if (fieldIndex >= expectedCount) {
            // More fields than expected.
            return false;
        }

        if (delimPos == std::string::npos) {
            fields[fieldIndex] = line.substr(start);
            ++fieldIndex;
            break;
        }

        fields[fieldIndex] = line.substr(start, delimPos - start);
        ++fieldIndex;
        start = delimPos + 1;
    }

    return fieldIndex == expectedCount;
}

bool TextIO::parseInt(const std::string& text, int& value) {
    if (text.empty()) {
        return false;
    }

    std::size_t index = 0;
    if (text[0] == '+' || text[0] == '-') {
        index = 1;
    }

    // Must have at least one digit, and every remaining character must be an ASCII digit.
    if (index >= text.size()) {
        return false;
    }
    for (std::size_t i = index; i < text.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }

    errno = 0;
    char* endPtr = nullptr;
    const long long parsed = std::strtoll(text.c_str(), &endPtr, 10);

    if (errno == ERANGE || endPtr != text.c_str() + text.size()) {
        return false;
    }
    if (parsed < std::numeric_limits<int>::min() || parsed > std::numeric_limits<int>::max()) {
        return false;
    }

    value = static_cast<int>(parsed);
    return true;
}

bool TextIO::parseDouble(const std::string& text, double& value) {
    if (text.empty()) {
        return false;
    }

    std::size_t index = 0;
    if (text[0] == '+' || text[0] == '-') {
        index = 1;
    }

    bool hasDigit = false;
    bool hasDecimalPoint = false;

    for (std::size_t i = index; i < text.size(); ++i) {
        const unsigned char ch = static_cast<unsigned char>(text[i]);
        if (std::isdigit(ch)) {
            hasDigit = true;
        } else if (ch == '.' && !hasDecimalPoint) {
            hasDecimalPoint = true;
        } else {
            // Reject whitespace, letters (nan/inf/hex), extra dots, or symbols.
            return false;
        }
    }

    if (!hasDigit) {
        return false;
    }

    errno = 0;
    char* endPtr = nullptr;
    const double parsed = std::strtod(text.c_str(), &endPtr);

    if (errno == ERANGE || endPtr != text.c_str() + text.size() || !std::isfinite(parsed)) {
        return false;
    }

    value = parsed;
    return true;
}

bool TextIO::isRecordText(const std::string& text) {
    if (text.empty()) {
        return false;
    }

    bool hasVisibleChar = false;
    for (char ch : text) {
        if (ch == '|' || ch == '\r' || ch == '\n') {
            return false;
        }
        if (!std::isspace(static_cast<unsigned char>(ch))) {
            hasVisibleChar = true;
        }
    }
    return hasVisibleChar;
}
