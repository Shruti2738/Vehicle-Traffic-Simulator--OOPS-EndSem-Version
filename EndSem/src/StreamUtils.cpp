#include "StreamUtils.h"
#include <limits>

namespace endsem {

std::string StreamUtils::describeStreamState(const std::istream& input) {
    if (input.eof()) return "EOF";
    if (input.fail()) return "FAIL";
    if (input.bad()) return "BAD";
    if (input.good()) return "GOOD";
    return "UNKNOWN";
}

void StreamUtils::clearFailedStream(std::istream& input) {
    if (input.fail() && !input.eof()) {
        input.clear();
        input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

bool StreamUtils::readPositiveDouble(std::istream& input,
                                     std::ostream& errOut,
                                     const std::string& prompt,
                                     double& value,
                                     std::ostream* promptOut) {
    while (true) {
        if (promptOut != nullptr && !prompt.empty()) {
            (*promptOut) << prompt;
        }
        double candidate = 0.0;
        input >> candidate;
        if (input.fail()) {
            if (input.eof()) {
                errOut << "Stream reached EOF while reading numeric value.\n";
                return false;
            }
            errOut << "Invalid numeric input detected (stream state: "
                   << describeStreamState(input) << "). Please enter a valid number.\n";
            clearFailedStream(input);
            continue;
        }
        if (candidate <= 0.0) {
            errOut << "Value must be greater than zero.\n";
            continue;
        }
        value = candidate;
        return true;
    }
}

bool StreamUtils::readIntInRange(std::istream& input,
                                 std::ostream& errOut,
                                 const std::string& prompt,
                                 int minVal,
                                 int maxVal,
                                 int& value,
                                 std::ostream* promptOut) {
    while (true) {
        if (promptOut != nullptr && !prompt.empty()) {
            (*promptOut) << prompt;
        }
        int candidate = 0;
        input >> candidate;
        if (input.fail()) {
            if (input.eof()) {
                errOut << "Stream reached EOF while reading integer value.\n";
                return false;
            }
            errOut << "Invalid integer input detected (stream state: "
                   << describeStreamState(input) << "). Please enter a whole number.\n";
            clearFailedStream(input);
            continue;
        }
        if (candidate < minVal || candidate > maxVal) {
            errOut << "Value must be between " << minVal << " and " << maxVal << ".\n";
            continue;
        }
        value = candidate;
        return true;
    }
}

bool StreamUtils::readNonEmptyWord(std::istream& input,
                                   std::ostream& errOut,
                                   const std::string& prompt,
                                   std::string& value,
                                   std::ostream* promptOut) {
    if (promptOut != nullptr && !prompt.empty()) {
        (*promptOut) << prompt;
    }
    std::string candidate;
    input >> candidate;
    if (input.eof() && candidate.empty()) {
        errOut << "Stream reached EOF before reading input.\n";
        return false;
    }
    if (input.fail() || candidate.empty()) {
        errOut << "Failed to read text input (stream state: "
               << describeStreamState(input) << ").\n";
        clearFailedStream(input);
        return false;
    }
    value = candidate;
    return true;
}

} // namespace endsem
