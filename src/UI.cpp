#include "UI.h"
#include <iostream>
#include <string>
#include <limits>

// ANSI Color Codes
namespace Color {
    const char* RESET = "\033[0m";
    const char* RED = "\033[31m";
    const char* GREEN = "\033[32m";
    const char* YELLOW = "\033[33m";
    const char* BLUE = "\033[34m";
    const char* MAGENTA = "\033[35m";
    const char* CYAN = "\033[36m";
    const char* WHITE = "\033[37m";
    const char* BOLD = "\033[1m";
    const char* BG_RED = "\033[41m";
    const char* BG_GREEN = "\033[42m";
}

// Clear screen
void UI::clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Print colored text
void UI::printColored(const std::string& text, const char* color) {
    std::cout << color << text << Color::RESET;
}

// Print colored line
void UI::printColoredLine(const std::string& text, const char* color) {
    std::cout << color << text << Color::RESET << "\n";
}

// Print success message
void UI::printSuccess(const std::string& message) {
    std::cout << Color::GREEN << "✓ " << message << Color::RESET << "\n";
}

// Print error message
void UI::printError(const std::string& message) {
    std::cout << Color::RED << "✗ " << message << Color::RESET << "\n";
}

// Print warning message
void UI::printWarning(const std::string& message) {
    std::cout << Color::YELLOW << "⚠ " << message << Color::RESET << "\n";
}

// Print info message
void UI::printInfo(const std::string& message) {
    std::cout << Color::CYAN << "ℹ " << message << Color::RESET << "\n";
}

// Print header
void UI::printHeader(const std::string& title) {
    std::cout << "\n" << Color::BOLD << Color::CYAN << title << Color::RESET << "\n\n";
}

// Print simple boxed content
void UI::printBox(const std::string& content) {
    int length = content.length();
    
    std::cout << Color::CYAN;
    std::cout << "┌";
    for (int i = 0; i < length + 2; i++) std::cout << "─";
    std::cout << "┐\n";
    
    std::cout << "│ " << Color::WHITE << content << Color::CYAN << " │\n";
    
    std::cout << "└";
    for (int i = 0; i < length + 2; i++) std::cout << "─";
    std::cout << "┘";
    std::cout << Color::RESET << "\n";
}

// Print multi-line boxed content
void UI::printBoxed(const std::string& title, const std::string lines[], int lineCount) {
    // Create numbered lines
    std::string numberedLines[50];
    int maxLen = title.length();
    
    for (int i = 0; i < lineCount; i++) {
        std::string numStr = std::to_string(i + 1) + ". " + lines[i];
        numberedLines[i] = numStr;
        if (numStr.length() > (size_t)maxLen)
            maxLen = numStr.length();
    }
    
    int boxWidth = maxLen + 4;
    
    // Top border
    std::cout << Color::CYAN << "┌";
    for (int i = 0; i < boxWidth; i++) std::cout << "─";
    std::cout << "┐\n";
    
    // Title
    std::cout << "│ " << Color::BOLD << Color::YELLOW << title << Color::RESET << Color::CYAN;
    for (int i = title.length(); i < maxLen + 2; i++) std::cout << " ";
    std::cout << "│\n";
    
    // Separator
    std::cout << "├";
    for (int i = 0; i < boxWidth; i++) std::cout << "─";
    std::cout << "┤\n";
    
    // Content lines
    for (int i = 0; i < lineCount; i++) {
        std::cout << "│ " << Color::WHITE << numberedLines[i] << Color::RESET << Color::CYAN;
        for (int j = numberedLines[i].length(); j < maxLen + 2; j++) std::cout << " ";
        std::cout << "│\n";
    }
    
    // Bottom border
    std::cout << "└";
    for (int i = 0; i < boxWidth; i++) std::cout << "─";
    std::cout << "┘";
    std::cout << Color::RESET << "\n";
}

// Print section separator
void UI::printSeparator() {
    std::cout << Color::CYAN << "────────────────────────────────────────────────────────" 
              << Color::RESET << "\n";
}

// Wait for Enter key
void UI::waitForEnter() {
    std::cout << "\n" << Color::YELLOW << "Press Enter to continue..." << Color::RESET;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Print menu option
void UI::printMenuOption(int number, const std::string& text, const char* color) {
    std::cout << "  " << color << "[" << number << "]" << Color::RESET 
              << " " << text << "\n";
}

// Print flag with details
void UI::printFlag(const std::string& flag, const std::string& description, 
                   const std::string& category) {
    std::cout << "  " << Color::CYAN << flag << Color::RESET 
              << " " << Color::YELLOW << "[" << category << "]" << Color::RESET << "\n"
              << "      " << description << "\n";
}

// Print conflict warning
void UI::printConflict(const std::string& flag1, const std::string& flag2) {
    std::cout << Color::RED << "  ⚠ CONFLICT: " << Color::CYAN << flag1 
              << Color::RED << " conflicts with " << Color::CYAN << flag2 
              << Color::RESET << "\n";
}

// Print template
void UI::printTemplate(const std::string& name, const std::string& description, 
                       const std::string& command, int usageCount) {
    std::cout << "  " << Color::MAGENTA << Color::BOLD << name << Color::RESET << "\n"
              << "    " << description << "\n"
              << "    " << Color::CYAN << "Command: " << Color::WHITE << command << Color::RESET << "\n"
              << "    " << Color::YELLOW << "Used " << usageCount << " times" << Color::RESET << "\n";
}

// Print command preview box
void UI::printCommandPreview(const std::string& target, const std::string flags[], 
                            int flagCount) {
    std::cout << Color::CYAN << "Current Command:" << Color::RESET << "\n";
    std::cout << "  Target: " << (target.empty() ? "(not set)" : target) << "\n";
    
    if (flagCount == 0) {
        std::cout << "  Flags: (none)\n";
    } else {
        std::cout << "  Flags:";
        for (int i = 0; i < flagCount; i++) {
            std::cout << " " << flags[i];
        }
        std::cout << "\n";
    }
    
    // Build command
    std::string cmd = "nmap";
    for (int i = 0; i < flagCount; i++) {
        cmd += " " + flags[i];
    }
    cmd += " " + (target.empty() ? "<target>" : target);
    std::cout << "  Command: " << cmd << "\n";
    std::cout << "\n";
}

// Print banner/logo
void UI::printBanner() {
    clearScreen();
    std::cout << Color::RED << Color::BOLD;
    std::cout << "\n";
    std::cout << "  ███████╗████████╗ ██████╗ ██████╗ ███╗   ███╗ ██████╗██╗   ██╗███████╗ ██████╗████████╗ ██████╗ ██████╗ \n";
    std::cout << "  ██╔════╝╚══██╔══╝██╔═══██╗██╔══██╗████╗ ████║██╔════╝██║   ██║██╔════╝██╔════╝╚══██╔══╝██╔═══██╗██╔══██╗\n";
    std::cout << "  ███████╗   ██║   ██║   ██║██████╔╝██╔████╔██║╚█████╗ ██║   ██║█████╗  ██║        ██║   ██║   ██║██████╔╝\n";
    std::cout << "  ╚════██║   ██║   ██║   ██║██╔══██╗██║╚██╔╝██║ ╚═══██╗╚██╗ ██╔╝██╔══╝  ██║        ██║   ██║   ██║██╔══██╗\n";
    std::cout << "  ███████║   ██║   ╚██████╔╝██║  ██║██║ ╚═╝ ██║██████╔╝ ╚████╔╝ ███████╗╚██████╗   ██║   ╚██████╔╝██║  ██║\n";
    std::cout << "  ╚══════╝   ╚═╝    ╚═════╝ ╚═╝  ╚═╝╚═╝     ╚═╝╚═════╝   ╚═══╝  ╚══════╝ ╚═════╝   ╚═╝    ╚═════╝ ╚═╝  ╚═╝\n";
    std::cout << Color::RESET;
    std::cout << Color::WHITE<< "                    Nmap Command Builder v1.0\n" << Color::RESET;
    std::cout << Color::GREEN <<Color::BOLD<< "                         Ahmad Kamal\n" << Color::RESET;
    std::cout << "\n";
}

// Print numbered list
void UI::printNumberedList(const std::string items[], int count, const char* color) {
    for (int i = 0; i < count; i++) {
        std::cout << "  " << color << "[" << (i + 1) << "]" << Color::RESET 
                  << " " << items[i] << "\n";
    }
}

// Get user input with prompt
std::string UI::getInput(const std::string& prompt, const char* color) {
    std::string input;
    std::cout << color << prompt << Color::RESET;
    std::getline(std::cin, input);
    return input;
}

// Get integer input with prompt
int UI::getIntInput(const std::string& prompt, const char* color) {
    std::string input;
    std::cout << color << prompt << Color::RESET;
    std::getline(std::cin, input);
    
    // Simple conversion
    int result = 0;
    for (char c : input) {
        if (c >= '0' && c <= '9') {
            result = result * 10 + (c - '0');
        }
    }
    return result;
}

// Confirm action (y/n)
bool UI::confirm(const std::string& message) {
    std::string input;
    std::cout << Color::YELLOW << message << " (y/n): " << Color::RESET;
    std::getline(std::cin, input);
    return !input.empty() && (input[0] == 'y' || input[0] == 'Y');
}

// Small ASCII logos for submenus
void UI::printSmallLogo(int logoType) {
    std::cout << "\n";
    switch(logoType) {
        case 1: // Build Command
            std::cout << Color::GREEN << Color::BOLD;
            std::cout << "  ⚙️ ╔═══════════════════╗\n";
            std::cout << "     ║  BUILD COMMAND    ║\n";
            std::cout << "     ╚═══════════════════╝\n";
            std::cout << Color::RESET;
            break;
        case 2: // Templates
            std::cout << Color::MAGENTA << Color::BOLD;
            std::cout << "  📦 ╔═══════════════════╗\n";
            std::cout << "     ║   TEMPLATES       ║\n";
            std::cout << "     ╚═══════════════════╝\n";
            std::cout << Color::RESET;
            break;
        case 3: // Browse Flags
            std::cout << Color::YELLOW << Color::BOLD;
            std::cout << "  🔍 ╔═══════════════════╗\n";
            std::cout << "     ║  BROWSE FLAGS     ║\n";
            std::cout << "     ╚═══════════════════╝\n";
            std::cout << Color::RESET;
            break;
        case 4: // View Trees
            std::cout << Color::CYAN << Color::BOLD;
            std::cout << "  🌳 ╔═══════════════════╗\n";
            std::cout << "     ║   VIEW TREES      ║\n";
            std::cout << "     ╚═══════════════════╝\n";
            std::cout << Color::RESET;
            break;
        case 5: // History
            std::cout << Color::BLUE << Color::BOLD;
            std::cout << "  ⏱️ ╔═══════════════════╗\n";
            std::cout << "     ║   HISTORY         ║\n";
            std::cout << "     ╚═══════════════════╝\n";
            std::cout << Color::RESET;
            break;
        case 6: // Export
            std::cout << Color::RED << Color::BOLD;
            std::cout << "  💾 ╔═══════════════════╗\n";
            std::cout << "     ║     EXPORT        ║\n";
            std::cout << "     ╚═══════════════════╝\n";
            std::cout << Color::RESET;
            break;
    }
    std::cout << "\n";
}