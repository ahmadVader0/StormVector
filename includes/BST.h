#ifndef BST_H
#define BST_H

#include <string>

// Node structure for BST (stores command templates)
struct TemplateNode {
    std::string name;                  // Template name (e.g., "WebQuick")
    std::string description;           // Short description
    std::string command;               // Command with <target> placeholder
    int usageCount;                    // Track how often template is used
    TemplateNode* left;
    TemplateNode* right;
};

// Binary Search Tree class for template management
class BST {
private:
    TemplateNode* root;
    
    // Helper functions
    void destroyTree(TemplateNode* node);
    
    // Insertion (unbalanced)
    TemplateNode* insertNode(TemplateNode* node, const std::string& name, 
                            const std::string& description, 
                            const std::string& command);
    
    // Deletion
    TemplateNode* deleteNode(TemplateNode* node, const std::string& name);
    TemplateNode* findMin(TemplateNode* node);
    
    // Search helper
    TemplateNode* searchNode(TemplateNode* node, const std::string& name);
    
    // Collection helpers
    void collectByPrefix(TemplateNode* node, const std::string& prefix, 
                        TemplateNode* results[], int& count, int maxResults);
    void collectByToken(TemplateNode* node, const std::string& token, 
                       TemplateNode* results[], int& count, int maxResults);
    void collectAll(TemplateNode* node, TemplateNode* results[], 
                   int& count, int maxResults);
    void collectNames(TemplateNode* node, std::string names[], 
                     int& count, int maxNames);
    
    // Display helpers
    void displayInOrder(TemplateNode* node);
    void displayTreeHelper(TemplateNode* node, const std::string& prefix, bool isLeft);
    
    // Counting helpers
    int countNodesHelper(TemplateNode* node);
    int getHeightHelper(TemplateNode* node);
    
public:
    // Constructor & Destructor
    BST();
    ~BST();
    
    // Core operations
    void insert(const std::string& name, const std::string& description, 
                const std::string& command);
    TemplateNode* search(const std::string& name);
    bool deleteTemplate(const std::string& name);
    
    // Search operations
    int prefixSearch(const std::string& prefix, TemplateNode* results[], int maxResults);
    int tokenSearch(const std::string& token, TemplateNode* results[], int maxResults);
    int getTopTemplates(TemplateNode* results[], int maxResults);
    
    // Usage tracking
    void incrementUsage(const std::string& name);
    
    // Query operations
    bool templateExists(const std::string& name);
    bool getTemplateDetails(const std::string& name, std::string& description, 
                           std::string& command, int& usageCount);
    int listAllNames(std::string names[], int maxNames);
    
    // Display operations
    void displayAll();
    void displayTree();
    
    // Statistics
    int countNodes();
    int getHeight();
};

#endif // BST_H