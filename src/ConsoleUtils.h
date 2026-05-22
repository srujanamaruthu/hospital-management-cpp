#ifndef CONSOLE_UTILS_H
#define CONSOLE_UTILS_H

#include <iostream>
#include <string>
#include <limits>
#include <iomanip>

namespace Console {
    // ANSI Color Escape Codes
    const std::string RESET   = "\033[0m";
    const std::string BLACK   = "\033[30m";
    const std::string RED     = "\033[31m";
    const std::string GREEN   = "\033[32m";
    const std::string YELLOW  = "\033[33m";
    const std::string BLUE    = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string CYAN    = "\033[36m";
    const std::string WHITE   = "\033[37m";
    
    // Formatting
    const std::string BOLD      = "\033[1m";
    const std::string UNDERLINE = "\033[4m";

    // Clear console screen
    inline void clearScreen() {
#ifdef _WIN32
        std::system("cls");
#else
        std::system("clear");
#endif
    }

    // Pause terminal execution
    inline void pause() {
        std::cout << "\n" << YELLOW << "Press Enter to continue..." << RESET;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    // Print a gorgeous centered header
    inline void printHeader(const std::string& title) {
        std::string separator(60, '=');
        std::cout << CYAN << BOLD << separator << RESET << "\n";
        
        // Calculate padding to center text
        int width = 60;
        int padding = (width - static_cast<int>(title.length())) / 2;
        if (padding > 0) {
            std::cout << std::string(padding, ' ');
        }
        
        std::cout << MAGENTA << BOLD << title << RESET << "\n";
        std::cout << CYAN << BOLD << separator << RESET << "\n\n";
    }

    // Helper for robust string input
    inline std::string getValidString(const std::string& prompt) {
        std::string input;
        while (true) {
            std::cout << BLUE << prompt << RESET;
            std::getline(std::cin, input);
            
            // Trim leading/trailing spaces check
            if (input.empty() || input.find_first_not_of(" \t\r\n") == std::string::npos) {
                std::cout << RED << "Input cannot be empty. Please enter a valid value.\n" << RESET;
            } else {
                break;
            }
        }
        return input;
    }

    // Helper for robust integer input within an optional range
    inline int getValidInt(const std::string& prompt, 
                           int minVal = std::numeric_limits<int>::min(), 
                           int maxVal = std::numeric_limits<int>::max()) {
        int value;
        std::string rawInput;
        while (true) {
            std::cout << BLUE << prompt << RESET;
            std::getline(std::cin, rawInput);
            
            try {
                size_t pos;
                value = std::stoi(rawInput, &pos);
                // Ensure the entire string was parsed (no trailing alphabetic characters)
                if (pos == rawInput.length()) {
                    if (value >= minVal && value <= maxVal) {
                        break;
                    } else {
                        std::cout << RED << "Value out of range (" << minVal << " to " << maxVal << "). Please try again.\n" << RESET;
                    }
                } else {
                    std::cout << RED << "Invalid numeric format. Please enter an integer.\n" << RESET;
                }
            } catch (...) {
                std::cout << RED << "Invalid numeric format. Please enter an integer.\n" << RESET;
            }
        }
        return value;
    }

    // Helper for robust double input within an optional range
    inline double getValidDouble(const std::string& prompt, 
                                 double minVal = std::numeric_limits<double>::min(), 
                                 double maxVal = std::numeric_limits<double>::max()) {
        double value;
        std::string rawInput;
        while (true) {
            std::cout << BLUE << prompt << RESET;
            std::getline(std::cin, rawInput);
            
            try {
                size_t pos;
                value = std::stod(rawInput, &pos);
                if (pos == rawInput.length()) {
                    if (value >= minVal && value <= maxVal) {
                        break;
                    } else {
                        std::cout << RED << "Value out of range (" << std::fixed << std::setprecision(2) 
                                  << minVal << " to " << maxVal << "). Please try again.\n" << RESET;
                    }
                } else {
                    std::cout << RED << "Invalid format. Please enter a valid decimal number.\n" << RESET;
                }
            } catch (...) {
                std::cout << RED << "Invalid format. Please enter a valid decimal number.\n" << RESET;
            }
        }
        return value;
    }

    // Helper for Y/N confirmations
    inline bool getYesNo(const std::string& prompt) {
        while (true) {
            std::string input = getValidString(prompt + " (y/n): ");
            if (input == "Y" || input == "y") return true;
            if (input == "N" || input == "n") return false;
            std::cout << RED << "Invalid input. Please enter 'y' or 'n'.\n" << RESET;
        }
    }
}

#endif // CONSOLE_UTILS_H
