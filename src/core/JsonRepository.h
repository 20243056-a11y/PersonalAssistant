#pragma once
#include "IEntityRepository.h"
#include <fstream>
#include <string>
#include <vector>

// Generic JSON file persistence. T must derive from Entity and provide
// static T fromJson(const std::string& line).
template <typename T>
class JsonRepository : public IEntityRepository<T> {
    std::vector<T> items;
    std::string filePath;
    int nextId = 1;
public:
    explicit JsonRepository(const std::string& filePath) : filePath(filePath) { load(); }

    void add(const T& item) override {
        items.push_back(item);
        if (item.getId() >= nextId) nextId = item.getId() + 1;
        save();
    }

    bool update(const T& item) override {
        for (T& current : items)
            if (current.getId() == item.getId()) { current = item; save(); return true; }
        return false;
    }

    bool remove(int id) override {
        for (size_t i = 0; i < items.size(); ++i)
            if (items[i].getId() == id) { items.erase(items.begin() + i); save(); return true; }
        return false;
    }

    std::vector<T> getByOwner(int ownerId) const override {
        std::vector<T> result;
        for (const T& item : items)
            if (item.getOwnerId() == ownerId) result.push_back(item);
        return result;
    }

    std::optional<T> findById(int id) const override {
        for (const T& item : items)
            if (item.getId() == id) return item;
        return std::nullopt;
    }

    int generateId() override { return nextId++; }

    void save() override {
        std::ofstream out(filePath);
        for (const T& item : items) out << item.toJson() << '\n';
    }

    void load() override {
        items.clear();
        nextId = 1;
        std::ifstream in(filePath);
        std::string line;
        while (std::getline(in, line)) {
            try {
                T item = T::fromJson(line);
                if (item.getId() >= nextId) nextId = item.getId() + 1;
                items.push_back(item);
            } catch (...) {}   // skip damaged lines
        }
    }
};
