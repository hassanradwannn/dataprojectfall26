#include "TextIO.h"

#include <istream>

bool TextIO::readLine(std::istream& input, std::string& line) {
    if (!std::getline(input, line)) {
        line.clear();
        return false;
    }

    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    return true;
}

bool TextIO::splitFields(const std::string& line, char delimiter, std::string fields[], int expectedCount) {
    if (fields == nullptr || expectedCount <= 0) {
        return false;
    }

    int count = 0;
    std::size_t start = 0;

    while (true) {
        const std::size_t pos = line.find(delimiter, start);
        if (count >= expectedCount) {
            return false;
        }

        if (pos == std::string::npos) {
            fields[count] = line.substr(start);
            ++count;
            break;
        }

        fields[count] = line.substr(start, pos - start);
        ++count;
        start = pos + 1;
    }

    return count == expectedCount;
}

bool TextIO::parseInt(const std::string& text, int& value) {
    if (text.empty()) {
        return false;
    }

    std::size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }

    for (std::size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }

    try {
        value = std::stoi(text);
        return true;
    } catch (...) {
        return false;
    }
}

bool TextIO::parseDouble(const std::string& text, double& value) {
    if (text.empty()) {
        return false;
    }

    std::size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }

    bool hasDigit = false;
    bool hasDot = false;

    for (std::size_t i = start; i < text.size(); ++i) {
        char ch = text[i];
        if (ch >= '0' && ch <= '9') {
            hasDigit = true;
        } else if (ch == '.' && !hasDot) {
            hasDot = true;
        } else {
            return false;
        }
    }

    if (!hasDigit) {
        return false;
    }

    try {
        value = std::stod(text);
        return true;
    } catch (...) {
        return false;
    }
}

bool TextIO::isRecordText(const std::string& text) {
    if (text.empty()) {
        return false;
    }

    bool hasChar = false;
    for (char ch : text) {
        if (ch == '|' || ch == '\r' || ch == '\n') {
            return false;
        }
        if (ch != ' ' && ch != '\t') {
            hasChar = true;
        }
    }
    return hasChar;
}
