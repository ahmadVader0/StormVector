#include "Exporter.h"
#include <fstream>
#include <iostream>
#include <ctime>
#include <sys/stat.h>

#ifdef _WIN32
    #include <direct.h>  // For _mkdir on Windows
    #define mkdir(dir, mode) _mkdir(dir)
#else
    #include <sys/types.h>
    #include <unistd.h>  // For chmod on Unix
#endif

// Export as plain text
bool Exporter::exportAsText(const std::string& command, const std::string& filename) {
    // Ensure output directory exists
    ensureOutputDirectory("output");
    
    std::string fullPath = "output/" + filename;
    std::ofstream file(fullPath);
    
    if (!file.is_open()) {
        std::cerr << "Error: Could not create file " << fullPath << std::endl;
        return false;
    }
    
    // Write header comment
    file << "# Nmap Command Export\n";
    file << "# Generated: " << getTimestamp() << "\n";
    file << "# Command Builder v1.0\n\n";
    
    // Write command
    file << command << "\n";
    
    file.close();
    return true;
}

// Export as bash script
bool Exporter::exportAsBash(const std::string& command, const std::string& filename) {
    // Ensure output directory exists
    ensureOutputDirectory("output");
    
    std::string fullPath = "output/" + filename;
    std::ofstream file(fullPath);
    
    if (!file.is_open()) {
        std::cerr << "Error: Could not create file " << fullPath << std::endl;
        return false;
    }
    
    // Write bash script with proper structure
    file << "#!/bin/bash\n";
    file << "# Nmap Command Builder Export\n";
    file << "# Generated: " << getTimestamp() << "\n";
    file << "# Command Builder v1.0\n";
    file << "#\n";
    file << "# Usage: chmod +x " << filename << " && ./" << filename << "\n";
    file << "#\n\n";
    
    // Error handling
    file << "set -e  # Exit on error\n";
    file << "set -u  # Exit on undefined variable\n\n";
    
    // Check if running as root (many nmap scans require root)
    file << "# Check if running with sufficient privileges\n";
    file << "if [ \"$EUID\" -ne 0 ]; then\n";
    file << "    echo \"Warning: Many nmap scans require root privileges\"\n";
    file << "    echo \"Consider running with: sudo $0\"\n";
    file << "fi\n\n";
    
    // Display command before execution
    file << "echo \"Executing nmap command...\"\n";
    file << "echo \"Command: " << command << "\"\n";
    file << "echo \"\"\n\n";
    
    // Execute command
    file << "# Execute the nmap command\n";
    file << command << "\n\n";
    
    // Success message
    file << "echo \"\"\n";
    file << "echo \"Scan completed successfully!\"\n";
    
    file.close();
    
    // Make script executable (Unix/Linux)
    #ifndef _WIN32
    chmod(fullPath.c_str(), 0755);
    #endif
    
    return true;
}

// Export as Windows batch script
bool Exporter::exportAsBatch(const std::string& command, const std::string& filename) {
    // Ensure output directory exists
    ensureOutputDirectory("output");
    
    std::string fullPath = "output/" + filename;
    std::ofstream file(fullPath);
    
    if (!file.is_open()) {
        std::cerr << "Error: Could not create file " << fullPath << std::endl;
        return false;
    }
    
    // Write batch script
    file << "@echo off\n";
    file << "REM Nmap Command Builder Export\n";
    file << "REM Generated: " << getTimestamp() << "\n";
    file << "REM Command Builder v1.0\n";
    file << "REM\n\n";
    
    file << "echo Executing nmap command...\n";
    file << "echo Command: " << command << "\n";
    file << "echo.\n\n";
    
    // Execute command
    file << command << "\n\n";
    
    file << "if %ERRORLEVEL% EQU 0 (\n";
    file << "    echo.\n";
    file << "    echo Scan completed successfully!\n";
    file << ") else (\n";
    file << "    echo.\n";
    file << "    echo Error: Scan failed with code %ERRORLEVEL%\n";
    file << ")\n\n";
    
    file << "pause\n";
    
    file.close();
    return true;
}

// Export multiple commands as text
bool Exporter::exportMultipleAsText(const std::string commands[], int count, const std::string& filename) {
    if (count == 0) {
        return false;
    }
    
    // Ensure output directory exists
    ensureOutputDirectory("output");
    
    std::string fullPath = "output/" + filename;
    std::ofstream file(fullPath);
    
    if (!file.is_open()) {
        std::cerr << "Error: Could not create file " << fullPath << std::endl;
        return false;
    }
    
    // Write header
    file << "# Nmap Command Batch Export\n";
    file << "# Generated: " << getTimestamp() << "\n";
    file << "# Command Builder v1.0\n";
    file << "# Total commands: " << count << "\n\n";
    
    // Write all commands
    for (int i = 0; i < count; i++) {
        file << "# Command " << (i + 1) << "\n";
        file << commands[i] << "\n\n";
    }
    
    file.close();
    return true;
}

// Export multiple commands as bash script
bool Exporter::exportMultipleAsBash(const std::string commands[], int count, const std::string& filename) {
    if (count == 0) {
        return false;
    }
    
    // Ensure output directory exists
    ensureOutputDirectory("output");
    
    std::string fullPath = "output/" + filename;
    std::ofstream file(fullPath);
    
    if (!file.is_open()) {
        std::cerr << "Error: Could not create file " << fullPath << std::endl;
        return false;
    }
    
    // Write bash script header
    file << "#!/bin/bash\n";
    file << "# Nmap Command Batch Export\n";
    file << "# Generated: " << getTimestamp() << "\n";
    file << "# Command Builder v1.0\n";
    file << "# Total commands: " << count << "\n\n";
    
    file << "set -e\n";
    file << "set -u\n\n";
    
    // Check privileges
    file << "if [ \"$EUID\" -ne 0 ]; then\n";
    file << "    echo \"Warning: Many nmap scans require root privileges\"\n";
    file << "    echo \"Consider running with: sudo $0\"\n";
    file << "fi\n\n";
    
    file << "echo \"Executing " << count << " nmap commands...\"\n";
    file << "echo \"\"\n\n";
    
    // Write all commands with separators
    for (int i = 0; i < count; i++) {
        file << "# Command " << (i + 1) << " of " << count << "\n";
        file << "echo \"Running command " << (i + 1) << "/" << count << "...\"\n";
        file << "echo \"" << commands[i] << "\"\n";
        file << commands[i] << "\n";
        file << "echo \"Command " << (i + 1) << " completed.\"\n";
        file << "echo \"\"\n\n";
    }
    
    file << "echo \"All " << count << " scans completed successfully!\"\n";
    
    file.close();
    
    // Make executable
    #ifndef _WIN32
    chmod(fullPath.c_str(), 0755);
    #endif
    
    return true;
}

// Ensure output directory exists
bool Exporter::ensureOutputDirectory(const std::string& dirPath) {
    struct stat info;
    
    // Check if directory exists
    if (stat(dirPath.c_str(), &info) != 0) {
        // Directory doesn't exist, try to create it
        int result = mkdir(dirPath.c_str(), 0755);
        
        if (result != 0) {
            std::cerr << "Warning: Could not create directory " << dirPath << std::endl;
            return false;
        }
    } else if (!(info.st_mode & S_IFDIR)) {
        // Path exists but is not a directory
        std::cerr << "Error: " << dirPath << " exists but is not a directory" << std::endl;
        return false;
    }
    
    return true;
}

// Get timestamp string
std::string Exporter::getTimestamp() {
    time_t now = time(0);
    char buffer[80];
    struct tm* timeinfo = localtime(&now);
    
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    
    return std::string(buffer);
}

// Append command to history file
bool Exporter::appendToHistory(const std::string& command, const std::string& historyFile) {
    std::ofstream file(historyFile, std::ios::app);
    
    if (!file.is_open()) {
        std::cerr << "Warning: Could not append to history file " << historyFile << std::endl;
        return false;
    }
    
    file << command << "\n";
    file.close();
    
    return true;
}