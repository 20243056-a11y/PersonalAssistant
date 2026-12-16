#pragma once
#include "TimeUtil.h"
#include <cstdlib>
#include <iostream>
#include <string>

// Shared console input/output for the module views.
class ConsoleView {
public:
    virtual ~ConsoleView() = default;

    std::string askString(const std::string& prompt) const {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            std::cout << "\nInput closed.\n";
            std::exit(0);
        }
        return line;
    }

    int askInt(const std::string& prompt) const {
        while (true) {
            const std::string line = askString(prompt);
            try {
                size_t pos = 0;
                const int value = std::stoi(line, &pos);
                if (pos == line.size()) return value;
            } catch (...) {}
            showMessage("Invalid number, try again.");
        }
    }

    bool askYesNo(const std::string& prompt) const {
        while (true) {
            const std::string line = askString(prompt);
            if (line == "y" || line == "Y" || line == "yes") return true;
            if (line == "n" || line == "N" || line == "no") return false;
            showMessage("Please answer y/n.");
        }
    }

    std::time_t askDateTime(const std::string& prompt) const {
        while (true) {
            std::time_t t{};
            if (TimeUtil::parse(askString(prompt), true, t)) return t;
            showMessage("Invalid date (expected YYYY-MM-DD HH:MM), try again.");
        }
    }

    void showMessage(const std::string& message) const { std::cout << message << "\n"; }
};
