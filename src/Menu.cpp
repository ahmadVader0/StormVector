#include "Menu.h"
#include "UI.h"
#include <iostream>
#include <string>

// Constructor
Menu::Menu(AVLTree* avl, BST* bst, CommandBuilder* builder) 
    : avlTree(avl), bstTree(bst), cmdBuilder(builder) {}

// Main menu
void Menu::showMainMenu() {
    while (true) {
        UI::clearScreen();
        UI::printBanner();
        
        std::cout << "\n  1. Build Command\n";
        std::cout << "  2. Manage Templates\n";
        std::cout << "  3. Browse Flags\n";
        std::cout << "  4. View Trees\n";
        std::cout << "  5. Command History\n";
        std::cout << "  6. Export Final Command\n";
        std::cout << "  7. Exit\n";
        
        int choice = UI::getIntInput("\nEnter choice: ", "\033[36m");
        
        switch (choice) {
            case 1: showBuildMenu(); break;
            case 2: showTemplateMenu(); break;
            case 3: showBrowseFlagsMenu(); break;
            case 4: showViewTreesMenu(); break;
            case 5: showHistoryMenu(); break;
            case 6: showExportMenu(); break;
            case 7: return;
            default: 
                UI::printError("Invalid choice!");
                UI::waitForEnter();
        }
    }
}

// Build Command Menu
void Menu::showBuildMenu() {
    while (true) {
        UI::clearScreen();
        UI::printSmallLogo(1);
        
        // Show current command preview
        std::string target, flags[20];
        int flagCount;
        cmdBuilder->getState(target, flags, flagCount);
        UI::printCommandPreview(target, flags, flagCount);
        
        std::cout << "\n  \033[32m1. Set Target\033[0m\n";
        std::cout << "  \033[32m2. Add Flag (Guided)\033[0m\n";
        std::cout << "  \033[32m3. Add Flag Manually\033[0m\n";
        std::cout << "  \033[32m4. Remove Flag\033[0m\n";
        std::cout << "  \033[32m5. View Current Flags\033[0m\n";
        std::cout << "  \033[32m6. Load Template\033[0m\n";
        std::cout << "  \033[32m7. Save Current as Template\033[0m\n";
        std::cout << "  \033[32m8. Clear Builder\033[0m\n";
        std::cout << "  \033[32m9. Preview Command\033[0m\n";
        std::cout << "  \033[32m10. Back to Main Menu\033[0m\n";
        
        int choice = UI::getIntInput("\nEnter choice: ", "\033[32m");
        
        switch (choice) {
            case 1: handleSetTarget(); break;
            case 2: handleAddFlagGuided(); break;
            case 3: handleAddFlagManual(); break;
            case 4: handleRemoveFlag(); break;
            case 5: handleViewCurrentFlags(); break;
            case 6: handleLoadTemplate(); break;
            case 7: handleSaveTemplate(); break;
            case 8: cmdBuilder->clear(); UI::printSuccess("Builder cleared!"); UI::waitForEnter(); break;
            case 9: handlePreviewCommand(); break;
            case 10: return;
            default: 
                UI::printError("Invalid choice!");
                UI::waitForEnter();
        }
    }
}

// Template Menu
void Menu::showTemplateMenu() {
    while (true) {
        UI::clearScreen();
        UI::printSmallLogo(2);
        
        std::cout << "\n  \033[35m1. List All Templates\033[0m\n";
        std::cout << "  \033[35m2. Search Template by Prefix\033[0m\n";
        std::cout << "  \033[35m3. Search Template by Flag Token\033[0m\n";
        std::cout << "  \033[35m4. Load Template into Builder\033[0m\n";
        std::cout << "  \033[35m5. Save Current as Template\033[0m\n";
        std::cout << "  \033[35m6. Delete Template\033[0m\n";
        std::cout << "  \033[35m7. Show Top Templates\033[0m\n";
        std::cout << "  \033[35m8. Back to Main Menu\033[0m\n";
        
        int choice = UI::getIntInput("\nEnter choice: ", "\033[35m");
        
        switch (choice) {
            case 1: handleListTemplates(); break;
            case 2: handlePrefixSearch(); break;
            case 3: handleTokenSearch(); break;
            case 4: handleLoadTemplate(); break;
            case 5: handleSaveTemplate(); break;
            case 6: handleDeleteTemplate(); break;
            case 7: handleTopTemplates(); break;
            case 8: return;
            default: 
                UI::printError("Invalid choice!");
                UI::waitForEnter();
        }
    }
}

// Browse Flags Menu
void Menu::showBrowseFlagsMenu() {
    while (true) {
        UI::clearScreen();
        UI::printSmallLogo(3);
        
        std::cout << "\n  \033[33m1. List Categories\033[0m\n";
        std::cout << "  \033[33m2. List All Flags\033[0m\n";
        std::cout << "  \033[33m3. Back to Main Menu\033[0m\n";
        
        int choice = UI::getIntInput("\nEnter choice: ", "\033[33m");
        
        switch (choice) {
            case 1: handleBrowseByCategory(); break;
            case 2: avlTree->displayAll(); UI::waitForEnter(); break;
            case 3: return;
            default: 
                UI::printError("Invalid choice!");
                UI::waitForEnter();
        }
    }
}

// View Trees Menu
void Menu::showViewTreesMenu() {
    while (true) {
        UI::clearScreen();
        UI::printSmallLogo(4);
        
        std::cout << "\n  \033[36m1. View AVL Flag Tree\033[0m\n";
        std::cout << "  \033[36m2. View BST Template Tree\033[0m\n";
        std::cout << "  \033[36m3. Show Tree Statistics\033[0m\n";
        std::cout << "  \033[36m4. Back to Main Menu\033[0m\n";
        
        int choice = UI::getIntInput("\nEnter choice: ", "\033[36m");
        
        switch (choice) {
            case 1: 
                avlTree->displayTree(); 
                UI::waitForEnter(); 
                break;
            case 2: 
                bstTree->displayTree(); 
                UI::waitForEnter(); 
                break;
            case 3: 
                handleTreeStats(); 
                break;
            case 4: 
                return;
            default: 
                UI::printError("Invalid choice!");
                UI::waitForEnter();
        }
    }
}

// History Menu
void Menu::showHistoryMenu() {
    while (true) {
        UI::clearScreen();
        UI::printSmallLogo(5);
        
        std::cout << "\n  \033[34m1. View History\033[0m\n";
        std::cout << "  \033[34m2. Load Entry into Builder\033[0m\n";
        std::cout << "  \033[34m3. Clear History\033[0m\n";
        std::cout << "  \033[34m4. Back to Main Menu\033[0m\n";
        
        int choice = UI::getIntInput("\nEnter choice: ", "\033[34m");
        
        switch (choice) {
            case 1: handleViewHistory(); break;
            case 2: handleLoadHistory(); break;
            case 3: 
                if (UI::confirm("Clear all history?")) {
                    cmdBuilder->clearHistory();
                    UI::printSuccess("History cleared!");
                }
                UI::waitForEnter();
                break;
            case 4: return;
            default: 
                UI::printError("Invalid choice!");
                UI::waitForEnter();
        }
    }
}

// Export Menu
void Menu::showExportMenu() {
    UI::clearScreen();
    UI::printSmallLogo(6);
    
    std::cout << "\n  \033[31m1. Export as Text File\033[0m\n";
    std::cout << "  \033[31m2. Export as Bash Script\033[0m\n";
    std::cout << "  \033[31m3. Show Final Command\033[0m\n";
    std::cout << "  \033[31m4. Back to Main Menu\033[0m\n";
    
    int choice = UI::getIntInput("\nEnter choice: ", "\033[31m");
    
    switch (choice) {
        case 1: handleExportText(); break;
        case 2: handleExportBash(); break;
        case 3: handlePreviewCommand(); break;
        case 4: return;
        default: 
            UI::printError("Invalid choice!");
            UI::waitForEnter();
    }
}

// === Handler Functions ===

void Menu::handleSetTarget() {
    std::string target = UI::getInput("\nEnter target (IP/hostname): ", "\033[36m");
    if (target.empty()) {
        UI::printWarning("Target cannot be empty!");
        UI::waitForEnter();
        return;
    }
    cmdBuilder->setTarget(target);
    UI::printSuccess("Target set to: " + target);
    UI::waitForEnter();
}

void Menu::handleAddFlagGuided() {
    UI::clearScreen();
    UI::printHeader("Add Flag - Select Category");
    
    // Get categories from AVL
    std::string categories[20];
    int catCount = avlTree->getCategories(categories, 20);
    
    if (catCount == 0) {
        UI::printError("No categories found!");
        UI::waitForEnter();
        return;
    }
    
    UI::printNumberedList(categories, catCount, "\033[33m");
    UI::printMenuOption(0, "Back", "\033[37m");
    
    int choice = UI::getIntInput("\nSelect category: ", "\033[36m");
    
    if (choice < 1 || choice > catCount) {
        UI::printWarning("Invalid selection!");
        UI::waitForEnter();
        return;
    }
    
    std::string selectedCat = categories[choice - 1];
    
    // Get flags in this category
    FlagNode* flagResults[50];
    int flagCount = avlTree->getFlagsByCategory(selectedCat, flagResults, 50);
    
    if (flagCount == 0) {
        UI::printError("No flags in this category!");
        UI::waitForEnter();
        return;
    }
    
    UI::clearScreen();
    UI::printHeader("Flags in: " + selectedCat);
    
    for (int i = 0; i < flagCount; i++) {
        std::cout << "  [" << (i + 1) << "] ";
        UI::printFlag(flagResults[i]->flag, flagResults[i]->description, flagResults[i]->category);
        
        if (flagResults[i]->conflictCount > 0) {
            std::cout << "      \033[31mConflicts with: ";
            for (int j = 0; j < flagResults[i]->conflictCount; j++) {
                std::cout << flagResults[i]->conflicts[j];
                if (j < flagResults[i]->conflictCount - 1) std::cout << ", ";
            }
            std::cout << "\033[0m\n";
        }
    }
    
    int flagChoice = UI::getIntInput("\nSelect flag (0 to cancel): ", "\033[36m");
    
    if (flagChoice < 1 || flagChoice > flagCount) {
        UI::printWarning("Invalid selection!");
        UI::waitForEnter();
        return;
    }
    
    std::string selectedFlag = flagResults[flagChoice - 1]->flag;
    
    // Check conflicts
    std::string conflictFlags[5];
    int conflictCount;
    if (cmdBuilder->checkConflicts(selectedFlag, conflictFlags, conflictCount)) {
        UI::printWarning("This flag conflicts with:");
        for (int i = 0; i < conflictCount; i++) {
            std::cout << "  - " << conflictFlags[i] << "\n";
        }
        if (UI::confirm("Add anyway?")) {
            cmdBuilder->addFlag(selectedFlag);
            UI::printSuccess("Flag added!");
        }
    } else {
        cmdBuilder->addFlag(selectedFlag);
        UI::printSuccess("Flag added!");
    }
    
    UI::waitForEnter();
}

void Menu::handleAddFlagManual() {
    std::string flag = UI::getInput("\nEnter flag: ", "\033[36m");
    
    if (!avlTree->flagExists(flag)) {
        UI::printWarning("Flag not found in database. Add anyway?");
        if (!UI::confirm("Continue?")) return;
    }
    
    cmdBuilder->addFlag(flag);
    UI::printSuccess("Flag added!");
    UI::waitForEnter();
}

void Menu::handleRemoveFlag() {
    std::string target, flags[20];
    int flagCount;
    cmdBuilder->getState(target, flags, flagCount);
    
    if (flagCount == 0) {
        UI::printError("No flags to remove!");
        UI::waitForEnter();
        return;
    }
    
    UI::clearScreen();
    UI::printHeader("Remove Flag");
    UI::printNumberedList(flags, flagCount, "\033[36m");
    
    int choice = UI::getIntInput("\nSelect flag to remove (0 to cancel): ", "\033[36m");
    
    if (choice < 1 || choice > flagCount) {
        if (choice != 0) UI::printWarning("Invalid selection!");
        UI::waitForEnter();
        return;
    }
    
    cmdBuilder->removeFlag(flags[choice - 1]);
    UI::printSuccess("Flag removed!");
    UI::waitForEnter();
}

void Menu::handleViewCurrentFlags() {
    std::string target, flags[20];
    int flagCount;
    cmdBuilder->getState(target, flags, flagCount);
    
    UI::clearScreen();
    UI::printCommandPreview(target, flags, flagCount);
    UI::waitForEnter();
}

void Menu::handleLoadTemplate() {
    std::string name = UI::getInput("\nEnter template name (or prefix): ", "\033[36m");
    if (name.empty()) {
        UI::printWarning("Template name cannot be empty!");
        UI::waitForEnter();
        return;
    }
    
    if (cmdBuilder->loadTemplate(name)) {
        UI::printSuccess("Template loaded!");
    } else {
        UI::printError("Template not found!");
    }
    UI::waitForEnter();
}

void Menu::handleSaveTemplate() {
    std::string name = UI::getInput("\nEnter template name: ", "\033[36m");
    if (name.empty()) {
        UI::printWarning("Template name cannot be empty!");
        UI::waitForEnter();
        return;
    }
    std::string desc = UI::getInput("Enter description: ", "\033[36m");
    
    if (cmdBuilder->saveAsTemplate(name, desc)) {
        UI::printSuccess("Template saved!");
    } else {
        UI::printError("Failed to save template!");
    }
    UI::waitForEnter();
}

void Menu::handlePreviewCommand() {
    std::string cmd = cmdBuilder->generateCommand();
    UI::clearScreen();
    UI::printBox(cmd);
    UI::waitForEnter();
}

void Menu::handleListTemplates() {
    UI::clearScreen();
    UI::printHeader("All Templates");
    bstTree->displayAll();
    UI::waitForEnter();
}

void Menu::handlePrefixSearch() {
    std::string prefix = UI::getInput("\nEnter prefix: ", "\033[36m");
    if (prefix.empty()) {
        UI::printWarning("Prefix cannot be empty!");       UI::waitForEnter();
        return;
    }
    
    TemplateNode* results[20];
    int count = bstTree->prefixSearch(prefix, results, 20);
    
    if (count == 0) {
        UI::printError("No templates found!");
    } else {
        UI::printSuccess("Found " + std::to_string(count) + " template(s):");
        for (int i = 0; i < count; i++) {
            UI::printTemplate(results[i]->name, results[i]->description, 
                            results[i]->command, results[i]->usageCount);
        }
    }
    UI::waitForEnter();
}

void Menu::handleTokenSearch() {
    std::string token = UI::getInput("\nEnter flag to search: ", "\033[36m");
    
    TemplateNode* results[20];
    int count = bstTree->tokenSearch(token, results, 20);
    
    if (count == 0) {
        UI::printError("No templates found with that flag!");
    } else {
        UI::printSuccess("Found " + std::to_string(count) + " template(s):");
        for (int i = 0; i < count; i++) {
            UI::printTemplate(results[i]->name, results[i]->description, 
                            results[i]->command, results[i]->usageCount);
        }
    }
    UI::waitForEnter();
}

void Menu::handleDeleteTemplate() {
    std::string name = UI::getInput("\nEnter template name to delete: ", "\033[36m");
    
    if (UI::confirm("Delete template '" + name + "'?")) {
        if (bstTree->deleteTemplate(name)) {
            UI::printSuccess("Template deleted!");
        } else {
            UI::printError("Template not found!");
        }
    }
    UI::waitForEnter();
}

void Menu::handleTopTemplates() {
    TemplateNode* results[10];
    int count = bstTree->getTopTemplates(results, 10);
    
    UI::clearScreen();
    UI::printHeader("Top Templates by Usage");
    
    for (int i = 0; i < count; i++) {
        UI::printTemplate(results[i]->name, results[i]->description, 
                        results[i]->command, results[i]->usageCount);
    }
    UI::waitForEnter();
}

void Menu::handleBrowseByCategory() {
    std::string categories[20];
    int catCount = avlTree->getCategories(categories, 20);
    
    if (catCount == 0) {
        UI::printError("No categories available!");
        UI::waitForEnter();
        return;
    }
    
    UI::clearScreen();
    UI::printHeader("Select Category");
    UI::printNumberedList(categories, catCount, "\033[33m");
    
    int choice = UI::getIntInput("\nSelect category: ", "\033[36m");
    
    if (choice < 1 || choice > catCount) {
        UI::printWarning("Invalid selection!");
        UI::waitForEnter();
        return;
    }
    
    FlagNode* results[50];
    int flagCount = avlTree->getFlagsByCategory(categories[choice - 1], results, 50);
    
    UI::clearScreen();
    UI::printHeader("Flags in: " + categories[choice - 1]);
    
    for (int i = 0; i < flagCount; i++) {
        UI::printFlag(results[i]->flag, results[i]->description, results[i]->category);
    }
    
    UI::waitForEnter();
}

void Menu::handleTreeStats() {
    UI::clearScreen();
    UI::printHeader("Tree Statistics");
    
    std::cout << "\n\033[32mAVL Tree (Flags):\033[0m\n";
    std::cout << "  Nodes: " << avlTree->countNodes() << "\n";
    std::cout << "  Height: " << avlTree->getHeight() << "\n\n";
    
    std::cout << "\033[35mBST (Templates):\033[0m\n";
    std::cout << "  Nodes: " << bstTree->countNodes() << "\n";
    std::cout << "  Height: " << bstTree->getHeight() << "\n";
    
    UI::waitForEnter();
}

void Menu::handleViewHistory() {
    std::string history[50];
    int count = cmdBuilder->getHistory(history, 50);
    
    if (count == 0) {
        UI::printError("No history entries!");
    } else {
        UI::printSuccess("Command History:");
        UI::printNumberedList(history, count, "\033[36m");
    }
    UI::waitForEnter();
}

void Menu::handleLoadHistory() {
    std::string history[50];
    int count = cmdBuilder->getHistory(history, 50);
    
    if (count == 0) {
        UI::printError("No history entries!");
        UI::waitForEnter();
        return;
    }
    
    UI::clearScreen();
    UI::printHeader("Command History");
    UI::printNumberedList(history, count, "\033[36m");
    int choice = UI::getIntInput("\nSelect entry (0 to cancel): ", "\033[36m");
    
    if (choice < 1 || choice > count) {
        if (choice != 0) UI::printWarning("Invalid selection!");
        UI::waitForEnter();
        return;
    }
    
    cmdBuilder->loadFromHistory(choice - 1);
    UI::printSuccess("History entry loaded!");
    UI::waitForEnter();
}

void Menu::handleExportText() {
    std::string filename = UI::getInput("\nEnter filename (without extension): ", "\033[36m");
    if (cmdBuilder->exportToFile(filename + ".txt")) {
        UI::printSuccess("Exported to output/" + filename + ".txt");
    } else {
        UI::printError("Export failed!");
    }
    UI::waitForEnter();
}

void Menu::handleExportBash() {
    std::string filename = UI::getInput("\nEnter filename (without extension): ", "\033[36m");
    if (cmdBuilder->exportToBash(filename + ".sh")) {
        UI::printSuccess("Exported to output/" + filename + ".sh");
    } else {
        UI::printError("Export failed!");
    }
    UI::waitForEnter();
}