#ifndef FLAGSLOADER_H
#define FLAGSLOADER_H

#include "AVL.h"
#include <string>

// FlagsLoader class - loads Nmap flags from CSV file into AVL tree
class FlagsLoader {
public:
    // Load flags from CSV file into AVL tree
    // Returns: number of flags loaded, or -1 on error
    static int loadFromCSV(const std::string& filename, AVLTree* avlTree);
    
    // Parse a single CSV line into components
    // Returns: true if parsing successful
    static bool parseCSVLine(const std::string& line, 
                            std::string& flag, 
                            std::string& category, 
                            std::string& description, 
                            std::string conflicts[], 
                            int& conflictCount);
    
    // Trim whitespace from string
    static std::string trim(const std::string& str);
    
    // Split string by delimiter
    static int split(const std::string& str, char delimiter, std::string parts[], int maxParts);
    
    // Save flags to CSV sorted by usage count
    static bool saveToCSVSortedByUsage(const std::string& filename, AVLTree* avlTree);
};

#endif // FLAGSLOADER_H