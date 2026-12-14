#pragma once
#include "../core/IRepository.h"
#include "User.h"
#include <string>
#include <vector>

class UserRepository : public IRepository<User> {
    std::vector<User> users;
    std::string filePath;
    int nextId;
public:
    explicit UserRepository(const std::string& filePath);
    void add(const User& item) override;
    bool update(const User& item) override;
    bool remove(int id) override;
    std::vector<User> getByOwner(int ownerId) const override;
    void save() override;
    void load() override;
    bool findByUsername(const std::string& username, User& result) const;
    bool findById(int id, User& result) const;
    int generateId();
};
