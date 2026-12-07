#ifndef ENDSEM_STREAM_UTILS_H
#define ENDSEM_STREAM_UTILS_H

#include <iostream>
#include <string>

namespace endsem {

// Demonstrates C++ standard stream state inspection (good, fail, eof)
// without any file I/O or stream manipulators.
class StreamUtils {
public:
    static std::string describeStreamState(const std::istream& input);
    static bool readPositiveDouble(std::istream& input,
                                   std::ostream& errOut,
                                   const std::string& prompt,
                                   double& value,
                                   std::ostream* promptOut = nullptr);
    static bool readIntInRange(std::istream& input,
                               std::ostream& errOut,
                               const std::string& prompt,
                               int minVal,
                               int maxVal,
                               int& value,
                               std::ostream* promptOut = nullptr);
    static bool readNonEmptyWord(std::istream& input,
                                 std::ostream& errOut,
                                 const std::string& prompt,
                                 std::string& value,
                                 std::ostream* promptOut = nullptr);
    static void clearFailedStream(std::istream& input);
};

} // namespace endsem

#endif
