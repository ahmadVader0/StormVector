#ifndef UTILS_H
#define UTILS_H

#include <string>

// Utils class - general utility functions
class Utils {
public:
    // String manipulation
    static std::string trim(const std::string& str);
    static std::string toLower(const std::string& str);
    static std::string toUpper(const std::string& str);
    static bool startsWith(const std::string& str, const std::string& prefix);
    static bool endsWith(const std::string& str, const std::string& suffix);
    static bool contains(const std::string& str, const std::string& substring);
    
    // String splitting
    static int split(const std::string& str, char delimiter, std::string parts[], int maxParts);
    static int splitByWhitespace(const std::string& str, std::string parts[], int maxParts);
    
    // String joining
    static std::string join(const std::string parts[], int count, const std::string& separator);
    
    // String replacement
    static std::string replace(const std::string& str, const std::string& from, const std::string& to);
    static std::string replaceAll(const std::string& str, const std::string& from, const std::string& to);
    
    // Validation
    static bool isValidIPv4(const std::string& ip);
    static bool isValidHostname(const std::string& hostname);
    static bool isValidTarget(const std::string& target);
    static bool isNumeric(const std::string& str);
    
    // Integer conversion
    static int toInt(const std::string& str);
    static std::string toString(int value);
    
    // File operations
    static bool fileExists(const std::string& filename);
    static bool createFile(const std::string& filename);
    static long getFileSize(const std::string& filename);
    
    // Input sanitization
    static std::string sanitizeInput(const std::string& input);
    static std::string removeSpecialChars(const std::string& str);
    
    // Comparison helpers
    static bool equalsIgnoreCase(const std::string& str1, const std::string& str2);
};

#endif // UTILS_H