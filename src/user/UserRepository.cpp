#include "UserRepository.h"
#include <fstream>

static std::string readValue(const std::string& line, const std::string& key) {
    std::string pattern = "\"" + key + "\":";
    size_t pos = line.find(pattern);
    if (pos == std::string::npos) return "";
    pos += pattern.size();
    if (line[pos] == '"') {
        size_t end = line.find('"', pos + 1);
        return line.substr(pos + 1, end - pos - 1);
    }
    size_t end = line.find_first_of(",}", pos);
    return line.substr(pos, end - pos);
}

UserRepository::UserRepository(const std::string& filePath)
    : filePath(filePath), nextId(1) {
    load();
}

void UserRepository::add(const User& item) {
    users.push_back(item);
    save();
}

bool UserRepository::update(const User& item) {
    for (size_t i = 0; i < users.size(); i++) {
        if (users[i].getId() == item.getId()) {
            users[i] = item;
            save();
            return true;
        }
    }
    return false;
}

bool UserRepository::remove(int id) {
    for (size_t i = 0; i < users.size(); i++) {
        if (users[i].getId() == id) {
            users.erase(users.begin() + i);
            save();
            return true;
        }
    }
    return false;
}

std::vector<User> UserRepository::getByOwner(int ownerId) const {
    std::vector<User> result;
    for (const User& user : users) {
        if (user.getOwnerId() == ownerId) result.push_back(user);
    }
    return result;
}

void UserRepository::save() {
    std::ofstream out(filePath);
    for (const User& user : users) {
        out << user.toJson() << "\n";
    }
}

void UserRepository::load() {
    users.clear();
    nextId = 1;
    std::ifstream in(filePath);
    if (!in) return;
    std::string line;
    while (std::getline(in, line)) {
        if (line.find("\"id\"") == std::string::npos) continue;
        int id = std::stoi(readValue(line, "id"));
        users.push_back(User(id,
                             readValue(line, "username"),
                             readValue(line, "email"),
                             readValue(line, "fullName"),
                             readValue(line, "passwordHash")));
        if (id >= nextId) nextId = id + 1;
    }
}

bool UserRepository::findByUsername(const std::string& username, User& result) const {
    for (const User& user : users) {
        if (user.getUsername() == username) {
            result = user;
            return true;
        }
    }
    return false;
}

bool UserRepository::findById(int id, User& result) const {
    for (const User& user : users) {
        if (user.getId() == id) {
            result = user;
            return true;
        }
    }
    return false;
}

int UserRepository::generateId() {
    return nextId++;
}
