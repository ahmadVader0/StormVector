#include "CommandBuilder.h"
#include <iostream>
#include <fstream>
#include <cstring>

// Constructor
CommandBuilder::CommandBuilder(AVLTree* avl, BST* bst) 
    : avlTree(avl), bstTree(bst), target(""), flagCount(0), historyCount(0) {
}

// Set target
void CommandBuilder::setTarget(const std::string& newTarget) {
    target = newTarget;
}

// Get target
std::string CommandBuilder::getTarget() const {
    return target;
}

// Add flag
bool CommandBuilder::addFlag(const std::string& flag) {
    // Validate input
    if (flag.empty()) {
        return false;
    }
    
    // Check if already exists
    for (int i = 0; i < flagCount; i++) {
        if (flags[i] == flag) {
            return false; // Already added
        }
    }
    
    // Check capacity
    if (flagCount >= 20) {
        return false; // Max flags reached
    }
    
    // Add flag only if AVL tree pointer is valid
    if (avlTree) {
        // Add flag
        flags[flagCount++] = flag;
        // Track usage
        avlTree->incrementUsage(flag);
        return true;
    }
    
    return false;
}

// Remove flag
bool CommandBuilder::removeFlag(const std::string& flag) {
    for (int i = 0; i < flagCount; i++) {
        if (flags[i] == flag) {
            // Shift remaining flags
            for (int j = i; j < flagCount - 1; j++) {
                flags[j] = flags[j + 1];
            }
            flagCount--;
            return true;
        }
    }
    return false; // Flag not found
}

// Clear all flags
void CommandBuilder::clearFlags() {
    flagCount = 0;
}

// Get flag count
int CommandBuilder::getFlagCount() const {
    return flagCount;
}

// Clear everything
void CommandBuilder::clear() {
    target = "";
    flagCount = 0;
}

// Get current state
void CommandBuilder::getState(std::string& outTarget, std::string outFlags[], int& outFlagCount) const {
    outTarget = target;
    outFlagCount = flagCount;
    for (int i = 0; i < flagCount; i++) {
        outFlags[i] = flags[i];
    }
}

// Generate command string
std::string CommandBuilder::generateCommand() const {
    std::string cmd = "nmap";
    
    // Add flags
    for (int i = 0; i < flagCount; i++) {
        cmd += " " + flags[i];
    }
    
    // Add target
    if (!target.empty()) {
        cmd += " " + target;
    } else {
        cmd += " <target>";
    }
    
    return cmd;
}

// Check conflicts for a specific flag
bool CommandBuilder::checkConflicts(const std::string& flag, std::string conflictFlags[], int& conflictCount) {
    conflictCount = 0;
    
    // Get flag details from AVL
    FlagNode* node = avlTree->search(flag);
    if (!node) {
        return false; // Flag not in database
    }
    
    // Check if any current flags conflict with this flag
    for (int i = 0; i < flagCount; i++) {
        // Check if current flag is in conflict list of new flag
        for (int j = 0; j < node->conflictCount; j++) {
            if (flags[i] == node->conflicts[j]) {
                conflictFlags[conflictCount++] = flags[i];
                break;
            }
        }
        
        // Check if new flag is in conflict list of current flag
        FlagNode* currentNode = avlTree->search(flags[i]);
        if (currentNode) {
            for (int j = 0; j < currentNode->conflictCount; j++) {
                if (flag == currentNode->conflicts[j]) {
                    // Check if not already added
                    bool alreadyAdded = false;
                    for (int k = 0; k < conflictCount; k++) {
                        if (conflictFlags[k] == flags[i]) {
                            alreadyAdded = true;
                            break;
                        }
                    }
                    if (!alreadyAdded) {
                        conflictFlags[conflictCount++] = flags[i];
                    }
                    break;
                }
            }
        }
    }
    
    return conflictCount > 0;
}

// Check if flag has any conflicts with current flags
bool CommandBuilder::hasConflict(const std::string& flag) const {
    std::string dummyConflicts[5];
    int dummyCount;
    return const_cast<CommandBuilder*>(this)->checkConflicts(flag, dummyConflicts, dummyCount);
}

// Save current command as template
bool CommandBuilder::saveAsTemplate(const std::string& name, const std::string& description) {
    if (flagCount == 0) {
        return false; // Nothing to save
    }
    
    // Build command with <target> placeholder
    std::string cmd = "nmap";
    for (int i = 0; i < flagCount; i++) {
        cmd += " " + flags[i];
    }
    cmd += " <target>";
    
    // Insert into BST
    bstTree->insert(name, description, cmd);
    return true;
}

// Load template by name
bool CommandBuilder::loadTemplate(const std::string& name) {
    if (name.empty()) {
        return false; // Empty name
    }
    
    TemplateNode* node = bstTree->search(name);
    if (!node) {
        return false; // Template not found
    }
    
    // Clear current state
    clear();
    
    // Parse command and extract flags
    std::string cmd = node->command;
    std::string currentFlag = "";
    bool inFlag = false;
    int flagsAdded = 0;
    
    for (size_t i = 0; i < cmd.length(); i++) {
        char c = cmd[i];
        
        if (c == '-' && (i == 0 || cmd[i-1] == ' ')) {
            // Start of a flag
            if (!currentFlag.empty() && inFlag) {
                // Save previous flag
                if (currentFlag != "<target>" && flagsAdded < 20) {
                    addFlag(currentFlag);
                    flagsAdded++;
                }
            }
            currentFlag = "-";
            inFlag = true;
        } else if (c == ' ' && inFlag) {
            // End of flag
            if (!currentFlag.empty() && currentFlag != "<target>" && flagsAdded < 20) {
                addFlag(currentFlag);
                flagsAdded++;
            }
            currentFlag = "";
            inFlag = false;
        } else if (inFlag) {
            currentFlag += c;
        }
    }
    
    // Add last flag if exists
    if (!currentFlag.empty() && currentFlag != "<target>" && flagsAdded < 20) {
        addFlag(currentFlag);
    }
    
    // Increment usage count
    bstTree->incrementUsage(name);
    
    return true;
}

// Add command to history
void CommandBuilder::addToHistory(const std::string& command) {
    if (command.empty()) {
        return; // Don't add empty commands
    }
    
    if (historyCount >= 50) {
        // Shift history (remove oldest)
        for (int i = 0; i < 49; i++) {
            history[i] = history[i + 1];
        }
        historyCount = 49;
    }
    
    history[historyCount++] = command;
}

// Get history
int CommandBuilder::getHistory(std::string historyEntries[], int maxEntries) const {
    int count = historyCount < maxEntries ? historyCount : maxEntries;
    for (int i = 0; i < count; i++) {
        historyEntries[i] = history[i];
    }
    return count;
}

// Load command from history
void CommandBuilder::loadFromHistory(int index) {
    if (index < 0 || index >= historyCount) {
        return;
    }
    
    std::string cmd = history[index];
    clear();
    
    // Parse command
    std::string currentToken = "";
    bool foundNmap = false;
    
    for (size_t i = 0; i < cmd.length(); i++) {
        char c = cmd[i];
        
        if (c == ' ') {
            if (!currentToken.empty()) {
                if (!foundNmap && currentToken == "nmap") {
                    foundNmap = true;
                } else if (foundNmap) {
                    if (currentToken[0] == '-') {
                        addFlag(currentToken);
                    } else {
                        target = currentToken;
                    }
                }
                currentToken = "";
            }
        } else {
            currentToken += c;
        }
    }
    
    // Handle last token
    if (!currentToken.empty() && foundNmap) {
        if (currentToken[0] == '-') {
            addFlag(currentToken);
        } else {
            target = currentToken;
        }
    }
}

// Clear history
void CommandBuilder::clearHistory() {
    historyCount = 0;
}

// Save history to file
bool CommandBuilder::saveHistoryToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open history file for writing" << std::endl;
        return false;
    }
    
    for (int i = 0; i < historyCount; i++) {
        file << history[i] << "\n";
    }
    
    if (!file.good()) {
        std::cerr << "Error: Failed to write to history file" << std::endl;
        file.close();
        return false;
    }
    
    file.close();
    return true;
}

// Load history from file
bool CommandBuilder::loadHistoryFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    historyCount = 0;
    std::string line;
    while (std::getline(file, line) && historyCount < 50) {
        if (!line.empty()) {
            history[historyCount++] = line;
        }
    }
    
    file.close();
    return true;
}

// Export to text file
bool CommandBuilder::exportToFile(const std::string& filename) {
    std::string cmd = generateCommand();
    
    // Add to history
    if (!target.empty()) {
        addToHistory(cmd);
        saveHistoryToFile("data/history.txt");
    }
    
    std::ofstream file("output/" + filename);
    if (!file.is_open()) {
        return false;
    }
    
    file << cmd << "\n";
    file.close();
    return true;
}

// Export to bash script
bool CommandBuilder::exportToBash(const std::string& filename) {
    std::string cmd = generateCommand();
    
    // Add to history
    if (!target.empty()) {
        addToHistory(cmd);
        saveHistoryToFile("data/history.txt");
    }
    
    std::ofstream file("output/" + filename);
    if (!file.is_open()) {
        return false;
    }
    
    file << "#!/bin/bash\n";
    file << "# Nmap Command Builder Export\n";
    file << "# Generated command\n\n";
    file << "set -e\n\n";
    file << cmd << "\n";
    
    file.close();
    return true;
}

// Validate current state
bool CommandBuilder::isValid() const {
    return !target.empty() && flagCount > 0;
}

// Check if target is set
bool CommandBuilder::hasTarget() const {
    return !target.empty();
}

// Check if flags are set
bool CommandBuilder::hasFlags() const {
    return flagCount > 0;
}