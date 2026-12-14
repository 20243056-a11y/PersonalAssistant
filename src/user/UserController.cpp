#include "UserController.h"
#include "../core/Session.h"
#include <functional>

static const size_t MIN_PASSWORD_LENGTH = 6;

UserController::UserController(UserRepository& repo) : repo(repo) {}

std::string UserController::hashPassword(const std::string& password) const {
    return std::to_string(std::hash<std::string>{}(password));
}

bool UserController::isValidText(const std::string& text) const {
    if (text.empty()) return false;
    return text.find('"') == std::string::npos && text.find('\\') == std::string::npos;
}

void UserController::registerUser() {
    std::string username = view.ask("Username");
    std::string fullName = view.ask("Full name");
    std::string email = view.ask("Email");
    std::string password = view.ask("Password");

    if (!isValidText(username) || !isValidText(fullName) ||
        !isValidText(email) || !isValidText(password)) {
        view.showMessage("Invalid input. Fields cannot be empty or contain quotes or backslashes.");
        return;
    }
    if (password.size() < MIN_PASSWORD_LENGTH) {
        view.showMessage("Password must be at least 6 characters.");
        return;
    }
    User existing(0, "", "", "", "");
    if (repo.findByUsername(username, existing)) {
        view.showMessage("Username is already taken.");
        return;
    }
    repo.add(User(repo.generateId(), username, email, fullName, hashPassword(password)));
    view.showMessage("Account created. You can login now.");
}

bool UserController::login() {
    std::string username = view.ask("Username");
    std::string password = view.ask("Password");
    User user(0, "", "", "", "");
    if (!repo.findByUsername(username, user) || user.getPasswordHash() != hashPassword(password)) {
        view.showMessage("Wrong username or password.");
        return false;
    }
    Session::login(user.getId());
    view.showMessage("Welcome, " + user.getFullName() + "!");
    return true;
}

void UserController::logout() {
    Session::logout();
    view.showMessage("Logged out.");
}

void UserController::viewProfile() {
    User user(0, "", "", "", "");
    if (repo.findById(Session::getUserId(), user)) {
        view.showProfile(user);
    }
}

void UserController::updateProfile() {
    User user(0, "", "", "", "");
    if (!repo.findById(Session::getUserId(), user)) return;

    std::string fullName = view.ask("New full name (leave empty to keep)");
    std::string email = view.ask("New email (leave empty to keep)");

    if (!fullName.empty()) {
        if (!isValidText(fullName)) {
            view.showMessage("Invalid full name.");
            return;
        }
        user.setFullName(fullName);
    }
    if (!email.empty()) {
        if (!isValidText(email)) {
            view.showMessage("Invalid email.");
            return;
        }
        user.setEmail(email);
    }
    repo.update(user);
    view.showMessage("Profile updated.");
}

void UserController::changePassword() {
    User user(0, "", "", "", "");
    if (!repo.findById(Session::getUserId(), user)) return;

    std::string oldPassword = view.ask("Old password");
    if (user.getPasswordHash() != hashPassword(oldPassword)) {
        view.showMessage("Old password is wrong.");
        return;
    }
    std::string newPassword = view.ask("New password");
    if (!isValidText(newPassword) || newPassword.size() < MIN_PASSWORD_LENGTH) {
        view.showMessage("New password must be at least 6 characters.");
        return;
    }
    user.setPasswordHash(hashPassword(newPassword));
    repo.update(user);
    view.showMessage("Password changed.");
}

void UserController::run() {
    bool running = true;
    while (running) {
        view.showProfileMenu();
        int choice = view.askChoice();
        if (choice == 1) viewProfile();
        else if (choice == 2) updateProfile();
        else if (choice == 3) changePassword();
        else if (choice == 0) running = false;
        else view.showMessage("Invalid choice.");
    }
}
