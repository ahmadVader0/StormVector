#ifndef UI_H
#define UI_H

#include <string>

// UI utility class for ANSI-based colorful terminal interface
class UI {
public:
    // Screen control
    static void clearScreen();
    static void printBanner();
    static void printHeader(const std::string& title);
    static void printSeparator();
    
    // Small ASCII logos for submenus
    static void printSmallLogo(int logoType);
    
    // Colored text output
    static void printColored(const std::string& text, const char* color);
    static void printColoredLine(const std::string& text, const char* color);
    
    // Message types
    static void printSuccess(const std::string& message);
    static void printError(const std::string& message);
    static void printWarning(const std::string& message);
    static void printInfo(const std::string& message);
    
    // Boxed content
    static void printBox(const std::string& content);
    static void printBoxed(const std::string& title, const std::string lines[], int lineCount);
    
    // Menu helpers
    static void printMenuOption(int number, const std::string& text, const char* color);
    static void printNumberedList(const std::string items[], int count, const char* color);
    
    // Specialized printers
    static void printFlag(const std::string& flag, const std::string& description, 
                         const std::string& category);
    static void printConflict(const std::string& flag1, const std::string& flag2);
    static void printTemplate(const std::string& name, const std::string& description, 
                             const std::string& command, int usageCount);
    static void printCommandPreview(const std::string& target, const std::string flags[], 
                                   int flagCount);
    
    // User input
    static std::string getInput(const std::string& prompt, const char* color);
    static int getIntInput(const std::string& prompt, const char* color);
    static bool confirm(const std::string& message);
    static void waitForEnter();
};

#endif // UI_H