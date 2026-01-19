#include "Utils.h"
#include <fstream>
#include <sstream>
#include <cctype>
#include <sys/stat.h>

// Trim whitespace from both ends
std::string Utils::trim(const std::string& str) {
    if (str.empty()) {
        return str;
    }
    
    size_t start = 0;
    size_t end = str.length() - 1;
    
    // Trim from start
    while (start <= end && (str[start] == ' ' || str[start] == '\t' || 
           str[start] == '\n' || str[start] == '\r')) {
        start++;
    }
    
    // Trim from end
    while (end > start && (str[end] == ' ' || str[end] == '\t' || 
           str[end] == '\n' || str[end] == '\r')) {
        end--;
    }
    
    if (start > end) {
        return "";
    }
    
    return str.substr(start, end - start + 1);
}

// Convert to lowercase
std::string Utils::toLower(const std::string& str) {
    std::string result = str;
    for (size_t i = 0; i < result.length(); i++) {
        result[i] = tolower(result[i]);
    }
    return result;
}

// Convert to uppercase
std::string Utils::toUpper(const std::string& str) {
    std::string result = str;
    for (size_t i = 0; i < result.length(); i++) {
        result[i] = toupper(result[i]);
    }
    return result;
}

// Check if string starts with prefix
bool Utils::startsWith(const std::string& str, const std::string& prefix) {
    if (prefix.length() > str.length()) {
        return false;
    }
    return str.substr(0, prefix.length()) == prefix;
}

// Check if string ends with suffix
bool Utils::endsWith(const std::string& str, const std::string& suffix) {
    if (suffix.length() > str.length()) {
        return false;
    }
    return str.substr(str.length() - suffix.length()) == suffix;
}

// Check if string contains substring
bool Utils::contains(const std::string& str, const std::string& substring) {
    return str.find(substring) != std::string::npos;
}

// Split string by delimiter
int Utils::split(const std::string& str, char delimiter, std::string parts[], int maxParts) {
    int count = 0;
    std::string current = "";
    
    for (size_t i = 0; i < str.length() && count < maxParts - 1; i++) {
        if (str[i] == delimiter) {
            parts[count++] = current;
            current = "";
        } else {
            current += str[i];
        }
    }
    
    // Add last part
    if (count < maxParts) {
        // Collect remaining characters
        for (size_t i = str.find_last_of(delimiter) + 1; i < str.length(); i++) {
            current += str[i];
        }
        parts[count++] = current;
    }
    
    return count;
}

// Split by whitespace
int Utils::splitByWhitespace(const std::string& str, std::string parts[], int maxParts) {
    int count = 0;
    std::string current = "";
    bool inWord = false;
    
    for (size_t i = 0; i < str.length() && count < maxParts; i++) {
        if (str[i] == ' ' || str[i] == '\t' || str[i] == '\n' || str[i] == '\r') {
            if (inWord && !current.empty()) {
                parts[count++] = current;
                current = "";
                inWord = false;
            }
        } else {
            current += str[i];
            inWord = true;
        }
    }
    
    // Add last word
    if (!current.empty() && count < maxParts) {
        parts[count++] = current;
    }
    
    return count;
}

// Join strings with separator
std::string Utils::join(const std::string parts[], int count, const std::string& separator) {
    if (count == 0) {
        return "";
    }
    
    std::string result = parts[0];
    for (int i = 1; i < count; i++) {
        result += separator + parts[i];
    }
    
    return result;
}

// Replace first occurrence
std::string Utils::replace(const std::string& str, const std::string& from, const std::string& to) {
    size_t pos = str.find(from);
    if (pos == std::string::npos) {
        return str;
    }
    
    std::string result = str;
    result.replace(pos, from.length(), to);
    return result;
}

// Replace all occurrences
std::string Utils::replaceAll(const std::string& str, const std::string& from, const std::string& to) {
    if (from.empty()) {
        return str;
    }
    
    std::string result = str;
    size_t pos = 0;
    
    while ((pos = result.find(from, pos)) != std::string::npos) {
        result.replace(pos, from.length(), to);
        pos += to.length();
    }
    
    return result;
}

// Validate IPv4 address
bool Utils::isValidIPv4(const std::string& ip) {
    std::string parts[4];
    int count = split(ip, '.', parts, 4);
    
    if (count != 4) {
        return false;
    }
    
    for (int i = 0; i < 4; i++) {
        if (parts[i].empty() || parts[i].length() > 3) {
            return false;
        }
        
        // Check if numeric
        for (size_t j = 0; j < parts[i].length(); j++) {
            if (!isdigit(parts[i][j])) {
                return false;
            }
        }
        
        // Check range (0-255)
        int octet = toInt(parts[i]);
        if (octet < 0 || octet > 255) {
            return false;
        }
    }
    
    return true;
}

// Validate hostname
bool Utils::isValidHostname(const std::string& hostname) {
    if (hostname.empty() || hostname.length() > 253) {
        return false;
    }
    
    // Check for valid characters (alphanumeric, dash, dot)
    for (size_t i = 0; i < hostname.length(); i++) {
        char c = hostname[i];
        if (!isalnum(c) && c != '-' && c != '.' && c != '_') {
            return false;
        }
    }
    
    return true;
}

// Validate target (IP, hostname, or CIDR)
bool Utils::isValidTarget(const std::string& target) {
    if (target.empty()) {
        return false;
    }
    
    // Check if it's an IP address
    if (isValidIPv4(target)) {
        return true;
    }
    
    // Check if it's CIDR notation (e.g., 192.168.1.0/24)
    if (contains(target, "/")) {
        std::string parts[2];
        int count = split(target, '/', parts, 2);
        if (count == 2 && isValidIPv4(parts[0]) && isNumeric(parts[1])) {
            int cidr = toInt(parts[1]);
            return cidr >= 0 && cidr <= 32;
        }
    }
    
    // Check if it's a hostname
    return isValidHostname(target);
}

// Check if string is numeric
bool Utils::isNumeric(const std::string& str) {
    if (str.empty()) {
        return false;
    }
    
    for (size_t i = 0; i < str.length(); i++) {
        if (!isdigit(str[i])) {
            return false;
        }
    }
    
    return true;
}

// Convert string to integer
int Utils::toInt(const std::string& str) {
    int result = 0;
    bool negative = false;
    size_t start = 0;
    
    if (!str.empty() && str[0] == '-') {
        negative = true;
        start = 1;
    }
    
    for (size_t i = start; i < str.length(); i++) {
        if (isdigit(str[i])) {
            result = result * 10 + (str[i] - '0');
        } else {
            break;
        }
    }
    
    return negative ? -result : result;
}

// Convert integer to string
std::string Utils::toString(int value) {
    if (value == 0) {
        return "0";
    }
    
    bool negative = value < 0;
    if (negative) {
        value = -value;
    }
    
    std::string result = "";
    while (value > 0) {
        result = char('0' + (value % 10)) + result;
        value /= 10;
    }
    
    if (negative) {
        result = "-" + result;
    }
    
    return result;
}

// Check if file exists
bool Utils::fileExists(const std::string& filename) {
    struct stat buffer;
    return (stat(filename.c_str(), &buffer) == 0);
}

// Create empty file
bool Utils::createFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    file.close();
    return true;
}

// Get file size
long Utils::getFileSize(const std::string& filename) {
    struct stat buffer;
    if (stat(filename.c_str(), &buffer) != 0) {
        return -1;
    }
    return buffer.st_size;
}

// Sanitize user input
std::string Utils::sanitizeInput(const std::string& input) {
    std::string result = trim(input);
    
    // Remove dangerous characters for shell commands
    std::string dangerous = ";|&$`<>(){}[]!*?~";
    std::string cleaned = "";
    
    for (size_t i = 0; i < result.length(); i++) {
        bool isDangerous = false;
        for (size_t j = 0; j < dangerous.length(); j++) {
            if (result[i] == dangerous[j]) {
                isDangerous = true;
                break;
            }
        }
        if (!isDangerous) {
            cleaned += result[i];
        }
    }
    
    return cleaned;
}

// Remove special characters
std::string Utils::removeSpecialChars(const std::string& str) {
    std::string result = "";
    
    for (size_t i = 0; i < str.length(); i++) {
        if (isalnum(str[i]) || str[i] == ' ' || str[i] == '-' || str[i] == '_') {
            result += str[i];
        }
    }
    
    return result;
}

// Case-insensitive comparison
bool Utils::equalsIgnoreCase(const std::string& str1, const std::string& str2) {
    if (str1.length() != str2.length()) {
        return false;
    }
    
    for (size_t i = 0; i < str1.length(); i++) {
        if (tolower(str1[i]) != tolower(str2[i])) {
            return false;
        }
    }
    
    return true;
}