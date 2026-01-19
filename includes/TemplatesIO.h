#ifndef TEMPLATESIO_H
#define TEMPLATESIO_H

#include "BST.h"
#include <string>

// TemplatesIO class - handles loading and saving templates to/from BST
class TemplatesIO {
public:
    // Load templates from file into BST
    // File format: name|description|command
    // Returns: number of templates loaded, or -1 on error
    static int loadFromFile(const std::string& filename, BST* bstTree);
    
    // Save templates from BST to file
    // Returns: true if successful
    static bool saveToFile(const std::string& filename, BST* bstTree);
    
    // Parse a single template line
    // Format: name|description|command
    // Returns: true if parsing successful
    static bool parseTemplateLine(const std::string& line, 
                                   std::string& name, 
                                   std::string& description, 
                                   std::string& command);
    
    // Format a template as a line for saving
    static std::string formatTemplateLine(const std::string& name, 
                                          const std::string& description, 
                                          const std::string& command);
    
    // Trim whitespace from string
    static std::string trim(const std::string& str);
    
    // Split string by delimiter
    static int split(const std::string& str, char delimiter, std::string parts[], int maxParts);
    
private:
    // Helper for recursive tree traversal during save
    static void collectTemplates(TemplateNode* node, std::string templates[], int& count, int maxCount);
};

#endif // TEMPLATESIO_H