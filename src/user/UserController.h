#pragma once
#include "../core/IController.h"
#include "UserRepository.h"
#include "UserView.h"
#include <string>

class UserController : public IController {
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
    void run() override;
};
