#include "FlagsLoader.h"
#include <fstream>
#include <iostream>

// Load flags from CSV file
int FlagsLoader::loadFromCSV(const std::string& filename, AVLTree* avlTree) {
    if (!avlTree) {
        std::cerr << "Error: AVL tree pointer is null" << std::endl;
        return -1;
    }
    
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return -1;
    }
    
    int loadedCount = 0;
    std::string line;
    bool isFirstLine = true;
    
    while (std::getline(file, line)) {
        // Skip empty lines
        if (line.empty() || line == "\r") {
            continue;
        }
        
        // Skip header line (flag,category,description,conflicts)
        if (isFirstLine) {
            isFirstLine = false;
            // Check if it's actually a header
            if (line.find("flag") != std::string::npos && 
                line.find("category") != std::string::npos) {
                continue;
            }
            // If not a header, process it as data
        }
        
        std::string flag, category, description;
        std::string conflicts[5];
        int conflictCount = 0;
        
        // Parse the CSV line
        if (parseCSVLine(line, flag, category, description, conflicts, conflictCount)) {
            // Insert into AVL tree
            avlTree->insert(flag, category, description);
            
            // Add conflicts (bounds checked to 5)
            for (int i = 0; i < conflictCount && i < 5; i++) {
                if (!conflicts[i].empty() && conflicts[i] != "-") {
                    avlTree->addConflict(flag, conflicts[i]);
                }
            }
            
            loadedCount++;
        }
    }
    
    file.close();
    return loadedCount;
}

// Parse CSV line
bool FlagsLoader::parseCSVLine(const std::string& line, 
                                std::string& flag, 
                                std::string& category, 
                                std::string& description, 
                                std::string conflicts[], 
                                int& conflictCount) {
    conflictCount = 0;
    
    // Split by comma
    std::string parts[4];
    int partCount = split(line, ',', parts, 4);
    
    if (partCount < 3 || partCount > 4) {
        return false; // Invalid number of fields
    }
    
    // Extract and trim fields
    flag = trim(parts[0]);
    category = trim(parts[1]);
    description = trim(parts[2]);
    
    // Validate that flag starts with '-'
    if (flag.empty() || flag[0] != '-') {
        return false; // Invalid flag format
    }
    
    // Parse conflicts (if present)
    if (partCount >= 4) {
        std::string conflictStr = trim(parts[3]);
        
        // Check if conflicts exist (not just "-")
        if (!conflictStr.empty() && conflictStr != "-") {
            // Split conflicts by semicolon
            conflictCount = split(conflictStr, ';', conflicts, 5);
            
            // Ensure we don't exceed bounds
            if (conflictCount > 5) conflictCount = 5;
            
            // Trim each conflict
            for (int i = 0; i < conflictCount; i++) {
                conflicts[i] = trim(conflicts[i]);
            }
        }
    }
    
    return !flag.empty();
}

// Trim whitespace from string
std::string FlagsLoader::trim(const std::string& str) {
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

// Split string by delimiter
int FlagsLoader::split(const std::string& str, char delimiter, std::string parts[], int maxParts) {
    int count = 0;
    std::string current = "";
    
    for (size_t i = 0; i < str.length() && count < maxParts; i++) {
        if (str[i] == delimiter) {
            if (count < maxParts) {
                parts[count++] = current;
                current = "";
            }
        } else {
            current += str[i];
        }
    }
    
    // Add last part
    if (count < maxParts && !current.empty()) {
        parts[count++] = current;
    } else if (count < maxParts) {
        // Handle case where string ends with delimiter
        parts[count++] = current;
    }
    
    return count;
}

// Save flags to CSV sorted by usage count
bool FlagsLoader::saveToCSVSortedByUsage(const std::string& filename, AVLTree* avlTree) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
        return false;
    }
    
    // Get top flags (sorted by usage)
    FlagNode* topFlags[200];
    int count = avlTree->getTopFlags(topFlags, 200);
    
    // Write header
    file << "flag,category,description,conflicts\n";
    
    // Write all flags in usage order
    for (int i = 0; i < count; i++) {
        file << topFlags[i]->flag << ",";
        file << topFlags[i]->category << ",";
        file << topFlags[i]->description << ",";
        
        // Write conflicts
        if (topFlags[i]->conflictCount > 0) {
            for (int j = 0; j < topFlags[i]->conflictCount; j++) {
                file << topFlags[i]->conflicts[j];
                if (j < topFlags[i]->conflictCount - 1) file << ";";
            }
        } else {
            file << "-";
        }
        file << "\n";
    }
    
    file.close();
    return true;
}