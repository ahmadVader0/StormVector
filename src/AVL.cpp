#include "AVL.h"
#include <iostream>
#include <cstring>

// Constructor
AVLTree::AVLTree() : root(nullptr) {}

// Destructor
AVLTree::~AVLTree() {
    destroyTree(root);
}

// Helper to destroy tree recursively
void AVLTree::destroyTree(FlagNode* node) {
    if (node) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

// Get height of node
int AVLTree::height(FlagNode* node) {
    return node ? node->height : 0;
}

// Get balance factor
int AVLTree::getBalance(FlagNode* node) {
    return node ? height(node->left) - height(node->right) : 0;
}

// Update height of node
void AVLTree::updateHeight(FlagNode* node) {
    if (node) {
        int leftH = height(node->left);
        int rightH = height(node->right);
        node->height = 1 + (leftH > rightH ? leftH : rightH);
    }
}

// Right rotate
FlagNode* AVLTree::rightRotate(FlagNode* y) {
    FlagNode* x = y->left;
    FlagNode* T2 = x->right;
    
    x->right = y;
    y->left = T2;
    
    updateHeight(y);
    updateHeight(x);
    
    return x;
}

// Left rotate
FlagNode* AVLTree::leftRotate(FlagNode* x) {
    FlagNode* y = x->right;
    FlagNode* T2 = y->left;
    
    y->left = x;
    x->right = T2;
    
    updateHeight(x);
    updateHeight(y);
    
    return y;
}

// Insert helper with balancing
FlagNode* AVLTree::insertNode(FlagNode* node, const std::string& flag, 
                               const std::string& category, 
                               const std::string& description) {
    // Standard BST insertion
    if (!node) {
        FlagNode* newNode = new FlagNode();
        newNode->flag = flag;
        newNode->category = category;
        newNode->description = description;
        newNode->conflictCount = 0;
        newNode->usageCount = 0;
        newNode->left = nullptr;
        newNode->right = nullptr;
        newNode->height = 1;
        return newNode;
    }
    
    if (flag < node->flag)
        node->left = insertNode(node->left, flag, category, description);
    else if (flag > node->flag)
        node->right = insertNode(node->right, flag, category, description);
    else
        return node; // Duplicate, don't insert
    
    // Update height
    updateHeight(node);
    
    // Get balance factor
    int balance = getBalance(node);
    
    // Left Left Case
    if (balance > 1 && flag < node->left->flag)
        return rightRotate(node);
    
    // Right Right Case
    if (balance < -1 && flag > node->right->flag)
        return leftRotate(node);
    
    // Left Right Case
    if (balance > 1 && flag > node->left->flag) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    
    // Right Left Case
    if (balance < -1 && flag < node->right->flag) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    
    return node;
}

// Public insert
void AVLTree::insert(const std::string& flag, const std::string& category, 
                     const std::string& description) {
    root = insertNode(root, flag, category, description);
}

// Search for a flag
FlagNode* AVLTree::search(const std::string& flag) {
    return searchNode(root, flag);
}

// Search helper
FlagNode* AVLTree::searchNode(FlagNode* node, const std::string& flag) {
    if (!node || node->flag == flag)
        return node;
    
    if (flag < node->flag)
        return searchNode(node->left, flag);
    else
        return searchNode(node->right, flag);
}

// Add conflict to a flag
void AVLTree::addConflict(const std::string& flag, const std::string& conflictFlag) {
    FlagNode* node = search(flag);
    if (node && node->conflictCount < 5) {
        // Check if conflict already exists
        for (int i = 0; i < node->conflictCount; i++) {
            if (node->conflicts[i] == conflictFlag)
                return;
        }
        node->conflicts[node->conflictCount++] = conflictFlag;
    }
}

// Get flags by category
int AVLTree::getFlagsByCategory(const std::string& category, FlagNode* results[], int maxResults) {
    int count = 0;
    collectByCategory(root, category, results, count, maxResults);
    return count;
}

// Helper to collect flags by category
void AVLTree::collectByCategory(FlagNode* node, const std::string& category, 
                                 FlagNode* results[], int& count, int maxResults) {
    if (!node || count >= maxResults)
        return;
    
    collectByCategory(node->left, category, results, count, maxResults);
    
    if (count < maxResults && node->category == category) {
        results[count++] = node;
    }
    
    collectByCategory(node->right, category, results, count, maxResults);
}

// Display all flags in-order
void AVLTree::displayAll() {
    std::cout << "\n=== All Flags (In-Order) ===\n";
    displayInOrder(root);
    std::cout << "\n";
}

// In-order traversal helper
void AVLTree::displayInOrder(FlagNode* node) {
    if (node) {
        displayInOrder(node->left);
        std::cout << node->flag << " [" << node->category << "] - " 
                  << node->description << "\n";
        if (node->conflictCount > 0) {
            std::cout << "  Conflicts: ";
            for (int i = 0; i < node->conflictCount; i++) {
                std::cout << node->conflicts[i];
                if (i < node->conflictCount - 1) std::cout << ", ";
            }
            std::cout << "\n";
        }
        displayInOrder(node->right);
    }
}

// Display tree structure (sideways ASCII)
void AVLTree::displayTree() {
    std::cout << "\n=== AVL Tree Structure ===\n";
    displayTreeHelper(root, "", false);
    std::cout << "\n";
}

// Helper for ASCII tree display
void AVLTree::displayTreeHelper(FlagNode* node, const std::string& prefix, bool isLeft) {
    if (node) {
        std::cout << prefix;
        std::cout << (isLeft ? "├── " : "└── ");
        std::cout << node->flag << " (h=" << node->height << ")\n";
        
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
int AVLTree::countNodes() {
    return countNodesHelper(root);
}

// Helper to count nodes
int AVLTree::countNodesHelper(FlagNode* node) {
    if (!node)
        return 0;
    return 1 + countNodesHelper(node->left) + countNodesHelper(node->right);
}

// Get tree height
int AVLTree::getHeight() {
    return height(root);
}

// Get all unique categories
int AVLTree::getCategories(std::string categories[], int maxCategories) {
    int count = 0;
    collectCategories(root, categories, count, maxCategories);
    return count;
}

// Helper to collect unique categories
void AVLTree::collectCategories(FlagNode* node, std::string categories[], 
                                 int& count, int maxCategories) {
    if (!node || count >= maxCategories)
        return;
    
    collectCategories(node->left, categories, count, maxCategories);
    
    // Check if category already exists
    bool exists = false;
    for (int i = 0; i < count; i++) {
        if (categories[i] == node->category) {
            exists = true;
            break;
        }
    }
    
    if (!exists && count < maxCategories) {
        categories[count++] = node->category;
    }
    
    collectCategories(node->right, categories, count, maxCategories);
}

// Check if a flag exists
bool AVLTree::flagExists(const std::string& flag) {
    return search(flag) != nullptr;
}

// Get flag details
bool AVLTree::getFlagDetails(const std::string& flag, std::string& category, 
                             std::string& description, std::string conflicts[], int& conflictCount) {
    FlagNode* node = search(flag);
    if (node) {
        category = node->category;
        description = node->description;
        conflictCount = node->conflictCount;
        for (int i = 0; i < node->conflictCount; i++) {
            conflicts[i] = node->conflicts[i];
        }
        return true;
    }
    return false;
}

// Increment usage count for a flag
void AVLTree::incrementUsage(const std::string& flag) {
    FlagNode* node = search(flag);
    if (node) {
        node->usageCount++;
    }
}

// Get top flags by usage count
int AVLTree::getTopFlags(FlagNode* results[], int maxResults) {
    // First collect all flags
    FlagNode* allFlags[200];
    int count = 0;
    collectAllFlags(root, allFlags, count, 200);
    
    // Sort by usageCount (bubble sort for small arrays)
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (allFlags[j]->usageCount < allFlags[j + 1]->usageCount) {
                FlagNode* temp = allFlags[j];
                allFlags[j] = allFlags[j + 1];
                allFlags[j + 1] = temp;
            }
        }
    }
    
    // Copy top results
    int resultCount = count < maxResults ? count : maxResults;
    for (int i = 0; i < resultCount; i++) {
        results[i] = allFlags[i];
    }
    
    return resultCount;
}

// Helper to collect all flags
void AVLTree::collectAllFlags(FlagNode* node, FlagNode* results[], int& count, int maxResults) {
    if (!node || count >= maxResults)
        return;
    
    collectAllFlags(node->left, results, count, maxResults);
    
    if (count < maxResults) {
        results[count++] = node;
    }
    
    collectAllFlags(node->right, results, count, maxResults);
}