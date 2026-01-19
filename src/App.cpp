#include "App.h"
#include "FlagsLoader.h"
#include "TemplatesIO.h"
#include "UI.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <sys/stat.h>

#ifdef _WIN32
    #include <direct.h>
    #define mkdir(dir, mode) _mkdir(dir)
#else
    #include <sys/types.h>
#endif

// Constructor
App::App() : avlTree(nullptr), bstTree(nullptr), cmdBuilder(nullptr), 
             menu(nullptr), initialized(false) {
}

// Destructor
App::~App() {
    cleanup();
}

// Initialize application
bool App::initialize() {
    UI::clearScreen();
    UI::printHeader("Nmap Command Builder - Initialization");
    
    std::cout << "Initializing application...\n\n";
    
    // Step 1: Create data structures
    if (!initializeDataStructures()) {
        UI::printError("Failed to initialize data structures!");
        return false;
    }
    UI::printSuccess("Data structures created");
    
    // Step 2: Create directories
    if (!createDefaultDirectories()) {
        UI::printWarning("Could not create some directories");
    }
    UI::printSuccess("Directories verified");
    
    // Step 3: Create default data files if missing
    createDefaultDataFiles();
    UI::printSuccess("Data files verified");
    
    // Step 4: Load data
    if (!loadData()) {
        UI::printError("Failed to load data files!");
        UI::printWarning("Some features may not work correctly");
    } else {
        UI::printSuccess("Data loaded successfully");
    }
    
    // Step 5: Initialize menu system
    menu = new Menu(avlTree, bstTree, cmdBuilder);
    UI::printSuccess("Menu system initialized");
    
    initialized = true;
    
    std::cout << "\n";
    UI::printSuccess("Application ready!");
    UI::waitForEnter();
    
    return true;
}

// Initialize data structures
bool App::initializeDataStructures() {
    try {
        avlTree = new AVLTree();
        bstTree = new BST();
        cmdBuilder = new CommandBuilder(avlTree, bstTree);
        return true;
    } catch (...) {
        return false;
    }
}

// Load data from files
bool App::loadData() {
    bool success = true;
    
    // Load flags from CSV
    std::cout << "Loading flags database... ";
    int flagCount = FlagsLoader::loadFromCSV("data/flags.csv", avlTree);
    if (flagCount > 0) {
        std::cout << "(" << flagCount << " flags loaded)\n";
    } else if (flagCount == 0) {
        std::cout << "WARNING: No flags loaded\n";
        success = false;
    } else {
        std::cout << "FAILED\n";
        success = false;
    }
    
    // Load templates
    std::cout << "Loading templates... ";
    int templateCount = TemplatesIO::loadFromFile("data/templates.txt", bstTree);
    if (templateCount > 0) {
        std::cout << "(" << templateCount << " templates loaded)\n";
    } else if (templateCount == 0) {
        std::cout << "WARNING: No templates loaded\n";
    } else {
        std::cout << "FAILED\n";
        success = false;
    }
    
    // Load history
    std::cout << "Loading command history... ";
    if (cmdBuilder->loadHistoryFromFile("data/history.txt")) {
        std::cout << "OK\n";
    } else {
        std::cout << "FAILED (no history file)\n";
    }
    
    return success;
}

// Create default directories
bool App::createDefaultDirectories() {
    // Create data directory
    struct stat info;
    if (stat("data", &info) != 0) {
        mkdir("data", 0755);
    }
    
    // Create output directory
    if (stat("output", &info) != 0) {
        mkdir("output", 0755);
    }
    
    return true;
}

// Create default data files
bool App::createDefaultDataFiles() {
    // Create default flags.csv if missing
    if (!Utils::fileExists("data/flags.csv")) {
        std::cout << "Creating default flags.csv...\n";
        
        std::ofstream flagsFile("data/flags.csv");
        if (flagsFile.is_open()) {
            flagsFile << "flag,category,description,conflicts\n";
            flagsFile << "-sS,Port_Scanning,TCP SYN stealth scan,-sT;-sA\n";
            flagsFile << "-sT,Port_Scanning,TCP connect scan,-sS\n";
            flagsFile << "-sU,Port_Scanning,UDP scan,-\n";
            flagsFile << "-sV,Service,Version detection,-\n";
            flagsFile << "-sC,Service,Default script scan,-\n";
            flagsFile << "-O,OS_Detection,OS detection,-\n";
            flagsFile << "-A,Comprehensive,Aggressive scan (OS+version+scripts),-\n";
            flagsFile << "-T0,Timing,Paranoid timing,-T1;-T2;-T3;-T4;-T5\n";
            flagsFile << "-T1,Timing,Sneaky timing,-T0;-T2;-T3;-T4;-T5\n";
            flagsFile << "-T2,Timing,Polite timing,-T0;-T1;-T3;-T4;-T5\n";
            flagsFile << "-T3,Timing,Normal timing,-T0;-T1;-T2;-T4;-T5\n";
            flagsFile << "-T4,Timing,Aggressive timing,-T0;-T1;-T2;-T3;-T5\n";
            flagsFile << "-T5,Timing,Insane timing,-T0;-T1;-T2;-T3;-T4\n";
            flagsFile << "-p-,Port_Scanning,Scan all 65535 ports,--top-ports\n";
            flagsFile << "--top-ports 100,Port_Scanning,Scan top 100 ports,-p-\n";
            flagsFile << "--top-ports 1000,Port_Scanning,Scan top 1000 ports,-p-\n";
            flagsFile << "-Pn,Host_Discovery,Skip host discovery,-\n";
            flagsFile << "-n,DNS,No DNS resolution,-\n";
            flagsFile << "-R,DNS,Always do DNS resolution,-n\n";
            flagsFile << "-oN,Output,Normal output,-\n";
            flagsFile << "-oX,Output,XML output,-\n";
            flagsFile << "-oG,Output,Grepable output,-\n";
            flagsFile << "-v,Verbosity,Verbose output,-\n";
            flagsFile << "-vv,Verbosity,Very verbose output,-\n";
            flagsFile.close();
        }
    }
    
    // Create default templates.txt if missing
    if (!Utils::fileExists("data/templates.txt")) {
        std::cout << "Creating default templates.txt...\n";
        
        std::ofstream templatesFile("data/templates.txt");
        if (templatesFile.is_open()) {
            templatesFile << "QuickScan|Fast scan of top ports|nmap -T4 --top-ports 100 <target>\n";
            templatesFile << "WebScan|Web server scan|nmap -sV -T4 -p 80,443,8080,8443 <target>\n";
            templatesFile << "StealthScan|Stealth SYN scan|nmap -sS -T2 <target>\n";
            templatesFile << "FullScan|Comprehensive scan|nmap -A -T4 <target>\n";
            templatesFile << "QuickPing|Fast ping sweep|nmap -sn <target>\n";
            templatesFile << "OSDetect|OS detection|nmap -O <target>\n";
            templatesFile << "VersionScan|Service version detection|nmap -sV <target>\n";
            templatesFile << "AllPorts|Scan all 65535 ports|nmap -p- -T4 <target>\n";
            templatesFile.close();
        }
    }
    
    // Create empty history.txt if missing
    if (!Utils::fileExists("data/history.txt")) {
        Utils::createFile("data/history.txt");
    }
    
    return true;
}

// Run the application
void App::run() {
    if (!initialized) {
        UI::printError("Application not initialized!");
        return;
    }
    
    // Show main menu
    menu->showMainMenu();
}

// Shutdown application
void App::shutdown() {
    UI::clearScreen();
    UI::printHeader("Shutdown");
    
    std::cout << "Saving data...\n";
    
    // Save templates
    if (TemplatesIO::saveToFile("data/templates.txt", bstTree)) {
        UI::printSuccess("Templates saved");
    } else {
        UI::printWarning("Could not save templates");
    }
    
    // Save flags sorted by usage
    if (FlagsLoader::saveToCSVSortedByUsage("data/flags.csv", avlTree)) {
        UI::printSuccess("Flags saved (sorted by usage)");
    } else {
        UI::printWarning("Could not save flags");
    }
    
    // Save history
    if (cmdBuilder->saveHistoryToFile("data/history.txt")) {
        UI::printSuccess("History saved");
    } else {
        UI::printWarning("Could not save history");
    }
    
    // Cleanup
    cleanup();
    
    std::cout << "\n";
    UI::printSuccess("Goodbye!");
    std::cout << "\n";
}

// Cleanup resources
void App::cleanup() {
    if (menu) {
        delete menu;
        menu = nullptr;
    }
    
    if (cmdBuilder) {
        delete cmdBuilder;
        cmdBuilder = nullptr;
    }
    
    if (bstTree) {
        delete bstTree;
        bstTree = nullptr;
    }
    
    if (avlTree) {
        delete avlTree;
        avlTree = nullptr;
    }
    
    initialized = false;
}

// Getters
AVLTree* App::getAVLTree() const {
    return avlTree;
}

BST* App::getBST() const {
    return bstTree;
}

CommandBuilder* App::getCommandBuilder() const {
    return cmdBuilder;
}

bool App::isInitialized() const {
    return initialized;
}