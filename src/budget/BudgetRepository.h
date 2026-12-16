#pragma once

#include "../core/IRepository.h"
#include "Budget.h"
#include <string>
#include <vector>

class BudgetRepository : public IRepository<Budget> {
    std::vector<Budget> budgets;
    std::string filePath;
    int nextId = 1;
public:
    explicit BudgetRepository(const std::string& filePath);
    void add(const Budget& item) override;
    bool update(const Budget& item) override;
    bool remove(int id) override;
    std::vector<Budget> getByOwner(int ownerId) const override;
    bool findById(int id, Budget& result) const;
    int generateId();
    void save() override;
    void load() override;
};
