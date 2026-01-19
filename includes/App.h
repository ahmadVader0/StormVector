#ifndef APP_H
#define APP_H

#include "AVL.h"
#include "BST.h"
#include "CommandBuilder.h"
#include "Menu.h"
#include <string>

// App class - Main application controller
class App {
private:
    AVLTree* avlTree;           // AVL tree for flags
    BST* bstTree;               // BST for templates
    CommandBuilder* cmdBuilder; // Command builder
    Menu* menu;                 // Menu system
    
    bool initialized;           // Initialization status
    
    // Initialization helpers
    bool initializeDataStructures();
    bool loadData();
    bool createDefaultDirectories();
    bool createDefaultDataFiles();
    
    // Cleanup
    void cleanup();
    
public:
    // Constructor & Destructor
    App();
    ~App();
    
    // Main application flow
    bool initialize();
    void run();
    void shutdown();
    
    // Getters for components (if needed)
    AVLTree* getAVLTree() const;
    BST* getBST() const;
    CommandBuilder* getCommandBuilder() const;
    
    // Status
    bool isInitialized() const;
};

#endif // APP_H