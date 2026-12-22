#ifndef TEXT_IO_H
#define TEXT_IO_H

#include <string>
#include <iosfwd>

class TextIO {
public:
    static bool readLine(std::istream& input, std::string& line);
    static bool splitFields(const std::string& line, char delimiter, std::string fields[], int expectedCount);
    static bool parseInt(const std::string& text, int& value);
    static bool parseDouble(const std::string& text, double& value);
    static bool isRecordText(const std::string& text);
};

#endif
