#include "UserView.h"
#include <iostream>

std::string UserView::ask(const std::string& label) const {
    std::cout << label << ": ";
    std::string input;
    std::getline(std::cin, input);
    return input;
}

int UserView::askChoice() const {
    std::string input = ask("Choice");
    try {
        return std::stoi(input);
    } catch (...) {
        return -1;
    }
}

void UserView::showMessage(const std::string& message) const {
    std::cout << message << "\n";
}

void UserView::showProfile(const User& user) const {
    std::cout << "\n--- Profile ---\n";
    std::cout << "Username: " << user.getUsername() << "\n";
    std::cout << "Full name: " << user.getFullName() << "\n";
    std::cout << "Email: " << user.getEmail() << "\n";
}

void UserView::showStartMenu() const {
    std::cout << "\n=== Personal Assistant ===\n";
    std::cout << "1. Register\n";
    std::cout << "2. Login\n";
    std::cout << "0. Exit\n";
}

void UserView::showProfileMenu() const {
    std::cout << "\n=== Profile ===\n";
    std::cout << "1. View profile\n";
    std::cout << "2. Update profile\n";
    std::cout << "3. Change password\n";
    std::cout << "0. Back\n";
}
