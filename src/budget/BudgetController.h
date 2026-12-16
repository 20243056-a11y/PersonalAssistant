#pragma once

#include "../core/IController.h"
#include "BudgetRepository.h"
#include "BudgetView.h"
#include "ExpenseRepository.h"

class BudgetController : public IController {
    BudgetRepository& budgetRepo;
    ExpenseRepository& expenseRepo;
    BudgetView view;

    static bool isSafeText(const std::string& value, bool allowEmpty = false);
    static bool isPeriod(const std::string& value);
    static bool isDate(const std::string& value);
    static bool parseMoney(const std::string& value, long long& cents);
    static bool parsePercentage(const std::string& value, int& percentage);
    long long totalExpenses(int ownerId, const std::string& period, const std::string& category) const;
    long long matchingBudget(int ownerId, const std::string& period, const std::string& category) const;
    void checkAlerts(int ownerId, const std::string& period, const std::string& category) const;
    void createBudget();
    void recordExpense();
    void editExpense();
    void deleteExpense();
    void viewSummary() const;
public:
    BudgetController(BudgetRepository& budgetRepo, ExpenseRepository& expenseRepo)
        : budgetRepo(budgetRepo), expenseRepo(expenseRepo) {}
    void run() override;
};
