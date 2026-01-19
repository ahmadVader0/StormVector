#include "BST.h"
#include <iostream>
#include <cstring>

// Constructor
BST::BST() : root(nullptr) {}

// Destructor
BST::~BST() {
    destroyTree(root);
}

// Helper to destroy tree recursively
void BST::destroyTree(TemplateNode* node) {
    if (node) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

// Insert template (unbalanced BST)
TemplateNode* BST::insertNode(TemplateNode* node, const std::string& name, 
                               const std::string& description, 
                               const std::string& command) {
    if (!node) {
        TemplateNode* newNode = new TemplateNode();
        newNode->name = name;
        newNode->description = description;
        newNode->command = command;
        newNode->usageCount = 0;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }
    
    if (name < node->name)
        node->left = insertNode(node->left, name, description, command);
    else if (name > node->name)
        node->right = insertNode(node->right, name, description, command);
    // If equal, don't insert duplicate
    
    return node;
}

// Public insert
void BST::insert(const std::string& name, const std::string& description, 
                 const std::string& command) {
    root = insertNode(root, name, description, command);
}

// Search exact by name
TemplateNode* BST::search(const std::string& name) {
    return searchNode(root, name);
}

// Search helper
TemplateNode* BST::searchNode(TemplateNode* node, const std::string& name) {
    if (!node || node->name == name)
        return node;
    
    if (name < node->name)
        return searchNode(node->left, name);
    else
        return searchNode(node->right, name);
}

// Delete node by name
TemplateNode* BST::deleteNode(TemplateNode* node, const std::string& name) {
    if (!node)
        return nullptr;
    
    if (name < node->name) {
        node->left = deleteNode(node->left, name);
    } else if (name > node->name) {
        node->right = deleteNode(node->right, name);
    } else {
        // Node found, delete it
        
        // Case 1: No children or one child
        if (!node->left) {
            TemplateNode* temp = node->right;
            delete node;
            return temp;
        } else if (!node->right) {
            TemplateNode* temp = node->left;
            delete node;
            return temp;
        }
        
        // Case 2: Two children
        // Find inorder successor (minimum in right subtree)
        TemplateNode* temp = findMin(node->right);
        
        // Copy successor's data
        node->name = temp->name;
        node->description = temp->description;
        node->command = temp->command;
        node->usageCount = temp->usageCount;
        
        // Delete successor
        node->right = deleteNode(node->right, temp->name);
    }
    
    return node;
}

// Public delete
bool BST::deleteTemplate(const std::string& name) {
    if (!search(name))
        return false;
    root = deleteNode(root, name);
    return true;
}

// Find minimum node (leftmost)
TemplateNode* BST::findMin(TemplateNode* node) {
    while (node && node->left)
        node = node->left;
    return node;
}

// Prefix search - find all templates starting with prefix
int BST::prefixSearch(const std::string& prefix, TemplateNode* results[], int maxResults) {
    int count = 0;
    collectByPrefix(root, prefix, results, count, maxResults);
    return count;
}

// Helper to collect templates by prefix
void BST::collectByPrefix(TemplateNode* node, const std::string& prefix, 
                          TemplateNode* results[], int& count, int maxResults) {
    if (!node || count >= maxResults)
        return;
    
    // Check if we should explore left subtree
    if (node->name >= prefix || node->name.substr(0, prefix.length()) >= prefix)
        collectByPrefix(node->left, prefix, results, count, maxResults);
    
    // Check if current node matches prefix (with bounds check)
    if (count < maxResults && node->name.length() >= prefix.length() && 
        node->name.substr(0, prefix.length()) == prefix) {
        results[count++] = node;
    }
    
    // Check if we should explore right subtree
    if (node->name <= prefix + "zzzz" || node->name.substr(0, prefix.length()) <= prefix)
        collectByPrefix(node->right, prefix, results, count, maxResults);
}

// Token search - find templates containing a specific flag
int BST::tokenSearch(const std::string& token, TemplateNode* results[], int maxResults) {
    int count = 0;
    collectByToken(root, token, results, count, maxResults);
    return count;
}

// Helper to collect templates containing token
void BST::collectByToken(TemplateNode* node, const std::string& token, 
                         TemplateNode* results[], int& count, int maxResults) {
    if (!node || count >= maxResults)
        return;
    
    collectByToken(node->left, token, results, count, maxResults);
    
    // Check if command contains the token
    if (count < maxResults && node->command.find(token) != std::string::npos) {
        results[count++] = node;
    }
    
    collectByToken(node->right, token, results, count, maxResults);
}

// Get top templates by usage count
int BST::getTopTemplates(TemplateNode* results[], int maxResults) {
    // First collect all templates
    TemplateNode* allTemplates[100];
    int count = 0;
    collectAll(root, allTemplates, count, 100);
    
    // Sort by usageCount (simple bubble sort for small arrays)
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (allTemplates[j]->usageCount < allTemplates[j + 1]->usageCount) {
                TemplateNode* temp = allTemplates[j];
                allTemplates[j] = allTemplates[j + 1];
                allTemplates[j + 1] = temp;
            }
        }
    }
    
    // Copy top results
    int resultCount = count < maxResults ? count : maxResults;
    for (int i = 0; i < resultCount; i++) {
        results[i] = allTemplates[i];
    }
    
    return resultCount;
}

// Helper to collect all templates
void BST::collectAll(TemplateNode* node, TemplateNode* results[], int& count, int maxResults) {
    if (!node || count >= maxResults)
        return;
    
    collectAll(node->left, results, count, maxResults);
    
    if (count < maxResults) {
        results[count++] = node;
    }
    
    collectAll(node->right, results, count, maxResults);
}

// Increment usage count
void BST::incrementUsage(const std::string& name) {
    TemplateNode* node = search(name);
    if (node) {
        node->usageCount++;
    }
}

// Display all templates in-order
void BST::displayAll() {
    std::cout << "\n=== All Templates (Alphabetical) ===\n";
    displayInOrder(root);
    std::cout << "\n";
}

// In-order traversal helper
void BST::displayInOrder(TemplateNode* node) {
    if (node) {
        displayInOrder(node->left);
        std::cout << node->name << " - " << node->description 
                  << " (used " << node->usageCount << " times)\n";
        std::cout << "  Command: " << node->command << "\n";
        displayInOrder(node->right);
    }
}

// Display tree structure (sideways ASCII)
void BST::displayTree() {
    std::cout << "\n=== BST Template Tree Structure ===\n";
    displayTreeHelper(root, "", false);
    std::cout << "\n";
}

// Helper for ASCII tree display
void BST::displayTreeHelper(TemplateNode* node, const std::string& prefix, bool isLeft) {
    if (node) {
        std::cout << prefix;
        std::cout << (isLeft ? "├── " : "└── ");
        std::cout << node->name << " (u=" << node->usageCount << ")\n";
        
        if (node->left || node->right) {
            if (node->left)
                displayTreeHelper(node->left, prefix + (isLeft ? "│   " : "    "), true);
            else {
                std::cout << prefix << (isLeft ? "│   " : "    ") << "├── [null]\n";
            }
            
            if (node->right)
                displayTreeHelper(node->right, prefix + (isLeft ? "│   " : "    "), false);
            else {
                std::cout << prefix << (isLeft ? "│   " : "    ") << "└── [null]\n";
            }
        }
    }
}

// Count total nodes
int BST::countNodes() {
    return countNodesHelper(root);
}

// Helper to count nodes
int BST::countNodesHelper(TemplateNode* node) {
    if (!node)
        return 0;
    return 1 + countNodesHelper(node->left) + countNodesHelper(node->right);
}

// Get tree height
int BST::getHeight() {
    return getHeightHelper(root);
}

// Helper to get height
int BST::getHeightHelper(TemplateNode* node) {
    if (!node)
        return 0;
    
    int leftH = getHeightHelper(node->left);
    int rightH = getHeightHelper(node->right);
    
    return 1 + (leftH > rightH ? leftH : rightH);
}

// Check if template exists
bool BST::templateExists(const std::string& name) {
    return search(name) != nullptr;
}

// Get template details
bool BST::getTemplateDetails(const std::string& name, std::string& description, 
                             std::string& command, int& usageCount) {
    TemplateNode* node = search(name);
    if (node) {
        description = node->description;
        command = node->command;
        usageCount = node->usageCount;
        return true;
    }
    return false;
}

// List all template names
int BST::listAllNames(std::string names[], int maxNames) {
    int count = 0;
    collectNames(root, names, count, maxNames);
    return count;
}

// Helper to collect all names
void BST::collectNames(TemplateNode* node, std::string names[], int& count, int maxNames) {
    if (!node || count >= maxNames)
        return;
    
    collectNames(node->left, names, count, maxNames);
    
    if (count < maxNames) {
        names[count++] = node->name;
    }
    
    collectNames(node->right, names, count, maxNames);
}