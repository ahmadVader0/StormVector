#ifndef EXPORTER_H
#define EXPORTER_H

#include <string>

// Exporter class - handles exporting commands to various formats
class Exporter {
public:
    // Export command as plain text file
    // Returns: true if successful
    static bool exportAsText(const std::string& command, const std::string& filename);
    
    // Export command as bash script (.sh)
    // Includes shebang and error handling
    // Returns: true if successful
    static bool exportAsBash(const std::string& command, const std::string& filename);
    
    // Export command as batch script (.bat) for Windows
    // Returns: true if successful
    static bool exportAsBatch(const std::string& command, const std::string& filename);
    
    // Export multiple commands to a single file
    // Returns: true if successful
    static bool exportMultipleAsText(const std::string commands[], int count, const std::string& filename);
    
    // Export multiple commands as bash script
    // Returns: true if successful
    static bool exportMultipleAsBash(const std::string commands[], int count, const std::string& filename);
    
    // Create output directory if it doesn't exist
    static bool ensureOutputDirectory(const std::string& dirPath);
    
    // Generate timestamp string for filenames
    static std::string getTimestamp();
    
    // Add command to history file
    static bool appendToHistory(const std::string& command, const std::string& historyFile);
};

#endif // EXPORTER_H