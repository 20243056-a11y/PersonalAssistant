#pragma once

#include "Budget.h"
#include "Expense.h"
#include <string>
#include <vector>

class BudgetView {
public:
    std::string ask(const std::string& label) const;
    int askChoice() const;
    void showMessage(const std::string& message) const;
    void showMenu() const;
    void showBudgets(const std::vector<Budget>& budgets) const;
    void showExpenses(const std::vector<Expense>& expenses) const;
    void showSummary(const std::string& period, const std::string& category,
                     long long totalCents, long long budgetCents) const;
};
