#pragma once
#include <vector>

template <typename T>
class IRepository {
public:
    virtual ~IRepository() = default;
    virtual void add(const T& item) = 0;
    virtual bool update(const T& item) = 0;
    virtual bool remove(int id) = 0;
    virtual std::vector<T> getByOwner(int ownerId) const = 0;
    virtual void save() = 0;
    virtual void load() = 0;
};
