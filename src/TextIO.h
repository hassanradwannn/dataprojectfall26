#ifndef TEXT_IO_H
#define TEXT_IO_H

#include <string>
#include <iosfwd>

// Member 5: shared console/file text helpers; standard string/stream utilities allowed.
class TextIO {
public:
    static bool readLine(std::istream& input, std::string& line);
    // Caller supplies a fixed-size std::string array; require exactly expectedCount fields.
    static bool splitFields(const std::string& line, char delimiter, std::string fields[], int expectedCount);
    static bool parseInt(const std::string& text, int& value);
    static bool parseDouble(const std::string& text, double& value);
    static bool isRecordText(const std::string& text); // nonempty, no |, CR or LF
};

#endif
