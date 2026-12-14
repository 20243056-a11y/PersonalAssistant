#pragma once
#include <string>

class Entity {
protected:
    int id;
    int ownerId;
public:
    Entity(int id, int ownerId) : id(id), ownerId(ownerId) {}
    virtual ~Entity() = default;
    int getId() const { return id; }
    int getOwnerId() const { return ownerId; }
    virtual std::string toJson() const = 0;
};
