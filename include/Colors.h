#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

// ANSI Color Codes
#define RESET       "\033[0m"
#define BOLD        "\033[1m"

#define BLACK       "\033[30m"
#define RED         "\033[31m"
#define GREEN       "\033[32m"
#define YELLOW      "\033[33m"
#define BLUE        "\033[34m"
#define MAGENTA     "\033[35m"
#define CYAN        "\033[36m"
#define WHITE       "\033[37m"

#define BG_BLACK    "\033[40m"
#define BG_RED      "\033[41m"
#define BG_GREEN    "\033[42m"
#define BG_YELLOW   "\033[43m"
#define BG_BLUE     "\033[44m"
#define BG_MAGENTA  "\033[45m"
#define BG_CYAN     "\033[46m"
#define BG_WHITE    "\033[47m"

#define BOLD_GREEN  "\033[1;32m"
#define BOLD_CYAN   "\033[1;36m"
#define BOLD_YELLOW "\033[1;33m"
#define BOLD_RED    "\033[1;31m"
#define BOLD_BLUE    "\033[1;34m"
#define BOLD_MAGENTA "\033[1;35m"
#define BOLD_WHITE   "\033[1;37m"

class Display {
public:
    static void clearScreen() {
        cout << "\033[2J\033[1;1H";
    }

    static void printLine(char c = '-', int width = 60) {
        cout << CYAN;
        for (int i = 0; i < width; i++) cout << c;
        cout << RESET << "\n";
    }

    static void printHeader(const string& title) {
        clearScreen();
        printLine('=');
        int padding = (60 - title.size()) / 2;
        cout << BOLD_CYAN;
        for (int i = 0; i < padding; i++) cout << " ";
        cout << "  " << title << "\n" << RESET;
        printLine('=');
    }

    static void printSuccess(const string& msg) {
        cout << BOLD_GREEN << "  [SUCCESS] " << RESET << GREEN << msg << RESET << "\n";
    }

    static void printError(const string& msg) {
        cout << BOLD_RED << "  [ERROR]   " << RESET << RED << msg << RESET << "\n";
    }

    static void printInfo(const string& msg) {
        cout << BOLD_CYAN << "  [INFO]    " << RESET << CYAN << msg << RESET << "\n";
    }

    static void printWarning(const string& msg) {
        cout << BOLD_YELLOW << "  [WARNING] " << RESET << YELLOW << msg << RESET << "\n";
    }

    static void printLabel(const string& label, const string& value) {
        cout << "  " << BOLD_WHITE << label << ": " << RESET << CYAN << value << RESET << "\n";
    }

    static void printMenu(const string& title, const vector<string>& options) {
        printLine();
        cout << BOLD_YELLOW << "  " << title << "\n" << RESET;
        printLine();
        for (int i = 0; i < (int)options.size(); i++) {
            cout << "  " << BOLD_CYAN << "[" << i + 1 << "] " << RESET << WHITE << options[i] << RESET << "\n";
        }
        cout << "  " << BOLD_CYAN << "[0] " << RESET << WHITE << "Exit / Back\n" << RESET;
        printLine();
        cout << BOLD_WHITE << "  Enter choice: " << RESET;
    }

    static void pressEnter() {
        cout << "\n" << YELLOW << "  Press Enter to continue..." << RESET;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    static void printBanner() {
        clearScreen();
        cout << BOLD_CYAN;
        cout << "\n";
        cout << "   +-----------------------------------------------------------------+\n";
        cout << "   |                                                                 |\n";
        cout << "   |        $$$$$$  $$      $$ $$$$$$  $$$$$$ $$$$$$               |\n";
        cout << "   |       $$      $$$$  $$$$ $$   $$ $$   $$   $$                 |\n";
        cout << "   |        $$$$  $$ $$$$ $$ $$$$$$$$ $$$$$$    $$                 |\n";
        cout << "   |           $$ $$  $$  $$ $$   $$ $$  $$    $$                  |\n";
        cout << "   |       $$$$$ $$      $$ $$   $$ $$   $$   $$                   |\n";
        cout << "   |                                                                 |\n";
        cout << "   |        $$$$$   $$$   $$$  $$ $$ $$ /                           |\n";
        cout << "   |        $$  $$ $$$$$ $$$$$  $$$$  //                            |\n";
        cout << "   |        $$$$$  $$ $$$ $$ $$ $$   //                             |\n";
        cout << "   |        $$  $$ $$   $$$   $$ $$  \\\\                            |\n";
        cout << "   |        $$$$$  $$    $$    $$ $$   \\\\                          |\n";
        cout << "   |                                                                 |\n";
        cout << "   +-----------------------------------------------------------------+\n";
        cout << RESET;
        cout << BOLD_YELLOW << "\n              Welcome to Smart Bank -- Secure. Fast. Reliable.\n" << RESET;
        cout << "\n";
        printLine('=');
    }
};
