#include "TemplatesIO.h"
#include <fstream>
#include <iostream>

// Load templates from file
int TemplatesIO::loadFromFile(const std::string& filename, BST* bstTree) {
    if (!bstTree) {
        std::cerr << "Error: BST tree pointer is null" << std::endl;
        return -1;
    }
    
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return -1;
    }
    
    int loadedCount = 0;
    std::string line;
    
    while (std::getline(file, line)) {
        // Skip empty lines
        if (line.empty() || line == "\r") {
            continue;
        }
        
        std::string name, description, command;
        
        // Parse the template line
        if (parseTemplateLine(line, name, description, command)) {
            // Insert into BST
            bstTree->insert(name, description, command);
            loadedCount++;
        } else {
            std::cerr << "Warning: Could not parse line: " << line << std::endl;
        }
    }
    
    file.close();
    return loadedCount;
}

// Save templates to file
bool TemplatesIO::saveToFile(const std::string& filename, BST* bstTree) {
    if (!bstTree) {
        std::cerr << "Error: BST tree pointer is null" << std::endl;
        return false;
    }
    
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
        return false;
    }
    
    // Collect all templates from BST
    std::string formattedTemplates[100];
    int count = 0;
    
    // Get all template names
    std::string names[100];
    int nameCount = bstTree->listAllNames(names, 100);
    
    // For each name, get details and format
    for (int i = 0; i < nameCount && i < 100; i++) {
        std::string desc, cmd;
        int usage;
        
        if (bstTree->getTemplateDetails(names[i], desc, cmd, usage)) {
            formattedTemplates[count++] = formatTemplateLine(names[i], desc, cmd);
        }
    }
    
    // Write to file
    for (int i = 0; i < count; i++) {
        file << formattedTemplates[i] << "\n";
    }
    
    file.close();
    return true;
}

// Parse template line
bool TemplatesIO::parseTemplateLine(const std::string& line, 
                                     std::string& name, 
                                     std::string& description, 
                                     std::string& command) {
    // Skip empty lines
    if (line.empty()) {
        return false;
    }
    
    // Split by pipe character
    std::string parts[3];
    int partCount = split(line, '|', parts, 3);
    
    if (partCount != 3) {
        return false; // Must have exactly 3 fields
    }
    
    // Extract and trim fields
    name = trim(parts[0]);
    description = trim(parts[1]);
    command = trim(parts[2]);
    
    // Validate
    if (name.empty() || command.empty()) {
        return false;
    }
    
    // Additional safety: limit string lengths
    if (name.length() > 100 || description.length() > 500 || command.length() > 1000) {
        return false;
    }
    
    return true;
}

// Format template line for saving
std::string TemplatesIO::formatTemplateLine(const std::string& name, 
                                            const std::string& description, 
                                            const std::string& command) {
    return name + "|" + description + "|" + command;
}

// Trim whitespace from string
std::string TemplatesIO::trim(const std::string& str) {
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
int TemplatesIO::split(const std::string& str, char delimiter, std::string parts[], int maxParts) {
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
    
    // Add last part (everything after last delimiter)
    if (count < maxParts) {
        // Continue collecting the rest of the string
        for (size_t i = str.find_last_of(delimiter) + 1; i < str.length(); i++) {
            current += str[i];
        }
        parts[count++] = current;
    }
    
    return count;
}

// Collect templates recursively (helper for saving)
void TemplatesIO::collectTemplates(TemplateNode* node, std::string templates[], int& count, int maxCount) {
    if (!node || count >= maxCount) {
        return;
    }
    
    // In-order traversal
    collectTemplates(node->left, templates, count, maxCount);
    
    if (count < maxCount) {
        templates[count++] = formatTemplateLine(node->name, node->description, node->command);
    }
    
    collectTemplates(node->right, templates, count, maxCount);
}