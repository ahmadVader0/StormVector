#ifndef COMMANDBUILDER_H
#define COMMANDBUILDER_H

#include "AVL.h"
#include "BST.h"
#include <string>

// CommandBuilder class - manages the current command being built
class CommandBuilder {
private:
    AVLTree* avlTree;             // Reference to AVL tree for flag validation
    BST* bstTree;                 // Reference to BST for template operations
    std::string target;           // Target IP/hostname
    std::string flags[20];        // Array of flags (max 20)
    std::string history[50];      // Command history (max 50)
    int flagCount;                // Current number of flags
    int historyCount;             // Number of history entries
    
public:
    // Constructor
    CommandBuilder(AVLTree* avl, BST* bst);
    
    // Target management
    void setTarget(const std::string& target);
    std::string getTarget() const;
    
    // Flag management
    bool addFlag(const std::string& flag);
    bool removeFlag(const std::string& flag);
    void clearFlags();
    int getFlagCount() const;
    
    // State management
    void clear();
    void getState(std::string& outTarget, std::string outFlags[], int& outFlagCount) const;
    
    // Command generation
    std::string generateCommand() const;
    
    // Conflict checking
    bool checkConflicts(const std::string& flag, std::string conflictFlags[], int& conflictCount);
    bool hasConflict(const std::string& flag) const;
    
    // Template operations
    bool saveAsTemplate(const std::string& name, const std::string& description);
    bool loadTemplate(const std::string& name);
    
    // History management
    void addToHistory(const std::string& command);
    int getHistory(std::string historyEntries[], int maxEntries) const;
    void loadFromHistory(int index);
    void clearHistory();
    bool saveHistoryToFile(const std::string& filename);
    bool loadHistoryFromFile(const std::string& filename);
    
    // Export functions
    bool exportToFile(const std::string& filename);
    bool exportToBash(const std::string& filename);
    
    // Validation
    bool isValid() const;
    bool hasTarget() const;
    bool hasFlags() const;
};

#endif // COMMANDBUILDER_H