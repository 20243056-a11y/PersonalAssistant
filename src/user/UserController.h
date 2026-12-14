#pragma once
#include "UserRepository.h"
#include "UserView.h"
#include <string>

class UserController {
    UserRepository& repo;
    UserView view;
    std::string hashPassword(const std::string& password) const;
    bool isValidText(const std::string& text) const;
public:
    explicit UserController(UserRepository& repo);
    void registerUser();
    bool login();
    void logout();
    void viewProfile();
    void updateProfile();
    void changePassword();
    void run();
};
