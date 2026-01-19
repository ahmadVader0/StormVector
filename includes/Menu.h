#ifndef MENU_H
#define MENU_H

#include "AVL.h"
#include "BST.h"
#include "CommandBuilder.h"
#include <string>

// Menu system class - manages all user interface menus
class Menu {
private:
    AVLTree* avlTree;           // Pointer to AVL tree (flags)
    BST* bstTree;               // Pointer to BST (templates)
    CommandBuilder* cmdBuilder; // Pointer to command builder
    
    // Handler functions for menu actions
    void handleSetTarget();
    void handleAddFlagGuided();
    void handleAddFlagManual();
    void handleRemoveFlag();
    void handleViewCurrentFlags();
    void handleLoadTemplate();
    void handleSaveTemplate();
    void handlePreviewCommand();
    
    void handleListTemplates();
    void handlePrefixSearch();
    void handleTokenSearch();
    void handleDeleteTemplate();
    void handleTopTemplates();
    
    void handleBrowseByCategory();
    
    void handleTreeStats();
    
    void handleViewHistory();
    void handleLoadHistory();
    
    void handleExportText();
    void handleExportBash();
    
public:
    // Constructor
    Menu(AVLTree* avl, BST* bst, CommandBuilder* builder);
    
    // Main menu display functions
    void showMainMenu();
    void showBuildMenu();
    void showTemplateMenu();
    void showBrowseFlagsMenu();
    void showViewTreesMenu();
    void showHistoryMenu();
    void showExportMenu();
};

#endif // MENU_H