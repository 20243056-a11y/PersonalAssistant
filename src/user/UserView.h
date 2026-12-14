#pragma once
#include "User.h"
#include <string>

class UserView {
public:
    std::string ask(const std::string& label) const;
    int askChoice() const;
    void showMessage(const std::string& message) const;
    void showProfile(const User& user) const;
    void showStartMenu() const;
    void showProfileMenu() const;
};
