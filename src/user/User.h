#pragma once
#include "../core/Entity.h"
#include <string>

class User : public Entity {
    std::string username;
    std::string email;
    std::string fullName;
    std::string passwordHash;
public:
    User(int id, const std::string& username, const std::string& email,
         const std::string& fullName, const std::string& passwordHash)
        : Entity(id, id), username(username), email(email),
          fullName(fullName), passwordHash(passwordHash) {}

    std::string getUsername() const { return username; }
    std::string getEmail() const { return email; }
    std::string getFullName() const { return fullName; }
    std::string getPasswordHash() const { return passwordHash; }

    void setEmail(const std::string& value) { email = value; }
    void setFullName(const std::string& value) { fullName = value; }
    void setPasswordHash(const std::string& value) { passwordHash = value; }

    std::string toJson() const override {
        return "{\"id\":" + std::to_string(id) +
               ",\"username\":\"" + username +
               "\",\"email\":\"" + email +
               "\",\"fullName\":\"" + fullName +
               "\",\"passwordHash\":\"" + passwordHash + "\"}";
    }
};
