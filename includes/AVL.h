#ifndef AVL_H
#define AVL_H

#include <string>

// Node structure for AVL tree (stores Nmap flags)
struct FlagNode {
    std::string flag;                  // e.g., "-sS"
    std::string category;              // e.g., "Port_Scanning"
    std::string description;           // e.g., "TCP SYN stealth scan"
    std::string conflicts[5];          // Array of conflicting flags
    int conflictCount;                 // Number of conflicts
    int usageCount;                    // Track how often flag is used
    FlagNode* left;
    FlagNode* right;
    int height;                        // Height for balancing
};

// AVL Tree class for flag database
class AVLTree {
private:
    FlagNode* root;
    
    // Helper functions
    void destroyTree(FlagNode* node);
    int height(FlagNode* node);
    int getBalance(FlagNode* node);
    void updateHeight(FlagNode* node);
    
    // Rotation functions
    FlagNode* rightRotate(FlagNode* y);
    FlagNode* leftRotate(FlagNode* x);
    
    // Insertion with balancing
    FlagNode* insertNode(FlagNode* node, const std::string& flag, 
                         const std::string& category, 
                         const std::string& description);
    
    // Search helper
    FlagNode* searchNode(FlagNode* node, const std::string& flag);
    
    // Collection helpers
    void collectByCategory(FlagNode* node, const std::string& category, 
                          FlagNode* results[], int& count, int maxResults);
    void collectCategories(FlagNode* node, std::string categories[], 
                          int& count, int maxCategories);
    
    // Display helpers
    void displayInOrder(FlagNode* node);
    void displayTreeHelper(FlagNode* node, const std::string& prefix, bool isLeft);
    
    // Counting helper
    int countNodesHelper(FlagNode* node);
    
public:
    // Constructor & Destructor
    AVLTree();
    ~AVLTree();
    
    // Core operations
    void insert(const std::string& flag, const std::string& category, 
                const std::string& description);
    FlagNode* search(const std::string& flag);
    void addConflict(const std::string& flag, const std::string& conflictFlag);
    
    // Query operations
    int getFlagsByCategory(const std::string& category, FlagNode* results[], int maxResults);
    int getCategories(std::string categories[], int maxCategories);
    bool flagExists(const std::string& flag);
    bool getFlagDetails(const std::string& flag, std::string& category, 
                       std::string& description, std::string conflicts[], int& conflictCount);
    
    // Usage tracking
    void incrementUsage(const std::string& flag);
    int getTopFlags(FlagNode* results[], int maxResults);
    void collectAllFlags(FlagNode* node, FlagNode* results[], int& count, int maxResults);
    
    // Display operations
    void displayAll();
    void displayTree();
    
    // Statistics
    int countNodes();
    int getHeight();
};

#endif // AVL_H