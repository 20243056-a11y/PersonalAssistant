#pragma once

#include "../core/IRepository.h"
#include "Expense.h"
#include <string>
#include <vector>

class ExpenseRepository : public IRepository<Expense> {
    std::vector<Expense> expenses;
    std::string filePath;
    int nextId = 1;
public:
    explicit ExpenseRepository(const std::string& filePath);
    void add(const Expense& item) override;
    bool update(const Expense& item) override;
    bool remove(int id) override;
    std::vector<Expense> getByOwner(int ownerId) const override;
    bool findById(int id, Expense& result) const;
    int generateId();
    void save() override;
    void load() override;
};
