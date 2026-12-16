#include "BudgetView.h"
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
std::string money(long long cents) {
    std::ostringstream output;
    output << std::fixed << std::setprecision(2) << cents / 100.0;
    return output.str();
}
}

std::string BudgetView::ask(const std::string& label) const {
    std::cout << label << ": "; std::string input; std::getline(std::cin, input); return input;
}
int BudgetView::askChoice() const { try { return std::stoi(ask("Choice")); } catch (...) { return -1; } }
void BudgetView::showMessage(const std::string& message) const { std::cout << message << "\n"; }
void BudgetView::showMenu() const {
    std::cout << "\n=== Budget & Expenses ===\n"
              << "1. Create budget\n2. List budgets\n3. Record expense\n4. List expenses\n"
              << "5. Edit expense\n6. Delete expense\n7. View spending summary\n0. Back\n";
}
void BudgetView::showBudgets(const std::vector<Budget>& budgets) const {
    if (budgets.empty()) { showMessage("No budgets found."); return; }
    std::cout << "\n--- Budgets ---\n";
    for (const Budget& budget : budgets)
        std::cout << "#" << budget.getId() << " | " << budget.getPeriod() << " | " << budget.getCategory()
                  << " | " << money(budget.getAmountCents()) << " | alert at " << budget.getAlertThreshold() << "%\n";
}
void BudgetView::showExpenses(const std::vector<Expense>& expenses) const {
    if (expenses.empty()) { showMessage("No expenses found."); return; }
    std::cout << "\n--- Expenses ---\n";
    for (const Expense& expense : expenses)
        std::cout << "#" << expense.getId() << " | " << expense.getDate() << " | " << expense.getCategory()
                  << " | " << money(expense.getAmountCents()) << " | " << expense.getDescription() << "\n";
}
void BudgetView::showSummary(const std::string& period, const std::string& category,
                             long long totalCents, long long budgetCents) const {
    std::cout << "\n--- Spending Summary ---\nPeriod: " << period << " | Category: " << category
              << "\nExpenses: " << money(totalCents);
    if (budgetCents >= 0) std::cout << "\nBudget: " << money(budgetCents) << "\nRemaining: " << money(budgetCents - totalCents);
    else std::cout << "\nBudget: none defined";
    std::cout << "\n";
}
