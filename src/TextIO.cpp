#include "TextIO.h"

bool TextIO::readLine(std::istream&, std::string&) {
    // TODO(member 5): read characters, handle CRLF/EOF and distinguish empty lines.
    return false;
}
bool TextIO::splitFields(const std::string&, char, std::string[], int) {
    // TODO(member 5): split into caller-provided array, reject wrong field count.
    return false;
}
bool TextIO::parseInt(const std::string&, int&) {
    // TODO(member 5): strict full-field integer parse with range checks.
    return false;
}
bool TextIO::parseDouble(const std::string&, double&) {
    // TODO(member 5): strict finite numeric parse; reject malformed values.
    return false;
}
bool TextIO::isRecordText(const std::string&) {
    // TODO(member 5): reject empty fields and record delimiter/newlines.
    return false;
}
