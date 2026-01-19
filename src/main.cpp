#include "App.h"
#include "UI.h"
#include <iostream>
#include <exception>

int main() {
    try {
        // Create application instance
        App app;
        
        // Initialize application
        if (!app.initialize()) {
            UI::printError("Failed to initialize application!");
            UI::printInfo("Please check that data files are accessible");
            return 1;
        }
        
        // Run main application loop
        app.run();
        
        // Shutdown gracefully
        app.shutdown();
        
        return 0;
        
    } catch (const std::exception& e) {
        UI::clearScreen();
        UI::printError("Fatal error occurred!");
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
        
    } catch (...) {
        UI::clearScreen();
        UI::printError("Unknown fatal error occurred!");
        return 1;
    }
}