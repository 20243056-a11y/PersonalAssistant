#include "BudgetController.h"
#include "../core/Session.h"
#include <cctype>
#include <cmath>

bool BudgetController::isSafeText(const std::string& value, bool allowEmpty) {
    return (allowEmpty || !value.empty()) && value.find('"') == std::string::npos && value.find('\\') == std::string::npos;
}
bool BudgetController::isPeriod(const std::string& value) {
    return value.size() == 7 && value[4] == '-' && std::isdigit(static_cast<unsigned char>(value[0])) &&
           std::isdigit(static_cast<unsigned char>(value[1])) && std::isdigit(static_cast<unsigned char>(value[2])) &&
           std::isdigit(static_cast<unsigned char>(value[3])) && value.substr(5, 2) >= "01" && value.substr(5, 2) <= "12";
}
bool BudgetController::isDate(const std::string& value) {
    return value.size() == 10 && value[4] == '-' && value[7] == '-' && isPeriod(value.substr(0, 7)) &&
           std::isdigit(static_cast<unsigned char>(value[8])) && std::isdigit(static_cast<unsigned char>(value[9])) &&
           value.substr(8, 2) >= "01" && value.substr(8, 2) <= "31";
}
bool BudgetController::parseMoney(const std::string& value, long long& cents) {
    try {
        size_t used = 0; const double amount = std::stod(value, &used);
        if (used != value.size() || !std::isfinite(amount) || amount <= 0 || amount > 90000000000000.0) return false;
        cents = static_cast<long long>(std::llround(amount * 100)); return true;
    } catch (...) { return false; }
}
bool BudgetController::parsePercentage(const std::string& value, int& percentage) {
    try { size_t used = 0; percentage = std::stoi(value, &used); return used == value.size() && percentage >= 1 && percentage <= 100; }
    catch (...) { return false; }
}
long long BudgetController::totalExpenses(int ownerId, const std::string& period, const std::string& category) const {
    long long total = 0;
    for (const Expense& expense : expenseRepo.getByOwner(ownerId))
        if (expense.getDate().substr(0, 7) == period && (category == "All" || expense.getCategory() == category)) total += expense.getAmountCents();
    return total;
}
long long BudgetController::matchingBudget(int ownerId, const std::string& period, const std::string& category) const {
    long long total = 0;
    for (const Budget& budget : budgetRepo.getByOwner(ownerId))
        if (budget.getPeriod() == period && (budget.getCategory() == category || budget.getCategory() == "All")) total += budget.getAmountCents();
    return total == 0 ? -1 : total;
}
void BudgetController::checkAlerts(int ownerId, const std::string& period, const std::string& category) const {
    for (const Budget& budget : budgetRepo.getByOwner(ownerId)) {
        if (budget.getPeriod() != period || (budget.getCategory() != "All" && budget.getCategory() != category)) continue;
        const long long spent = totalExpenses(ownerId, period, budget.getCategory());
        if (spent > budget.getAmountCents()) view.showMessage("Alert: budget #" + std::to_string(budget.getId()) + " has been exceeded.");
        else if (spent * 100 >= budget.getAmountCents() * budget.getAlertThreshold()) view.showMessage("Alert: budget #" + std::to_string(budget.getId()) + " reached its " + std::to_string(budget.getAlertThreshold()) + "% threshold.");
    }
}
void BudgetController::createBudget() {
    const int ownerId = Session::getUserId(); const std::string period = view.ask("Period (YYYY-MM)");
    const std::string category = view.ask("Category (use All for an overall budget)"); const std::string amount = view.ask("Budget amount"); const std::string threshold = view.ask("Alert threshold percent (1-100)");
    long long cents; int percentage;
    if (!isPeriod(period) || !isSafeText(category) || !parseMoney(amount, cents) || !parsePercentage(threshold, percentage)) { view.showMessage("Invalid budget details."); return; }
    budgetRepo.add(Budget(budgetRepo.generateId(), ownerId, cents, period, category, percentage)); view.showMessage("Budget created."); checkAlerts(ownerId, period, category);
}
void BudgetController::recordExpense() {
    const int ownerId = Session::getUserId(); const std::string date = view.ask("Date (YYYY-MM-DD)"); const std::string category = view.ask("Category");
    const std::string amount = view.ask("Expense amount"); const std::string description = view.ask("Description (optional)"); long long cents;
    if (!isDate(date) || !isSafeText(category) || !isSafeText(description, true) || !parseMoney(amount, cents)) { view.showMessage("Invalid expense details."); return; }
    expenseRepo.add(Expense(expenseRepo.generateId(), ownerId, cents, date, category, description)); view.showMessage("Expense recorded."); checkAlerts(ownerId, date.substr(0, 7), category);
}
void BudgetController::editExpense() {
    const int ownerId = Session::getUserId(); const int id = view.askChoice(); Expense expense(0, 0, 0, "", "", "");
    if (!expenseRepo.findById(id, expense) || expense.getOwnerId() != ownerId) { view.showMessage("Expense not found."); return; }
    const std::string date = view.ask("New date (YYYY-MM-DD)"); const std::string category = view.ask("New category"); const std::string amount = view.ask("New amount"); const std::string description = view.ask("New description (optional)"); long long cents;
    if (!isDate(date) || !isSafeText(category) || !isSafeText(description, true) || !parseMoney(amount, cents)) { view.showMessage("Invalid expense details."); return; }
    expense.setDate(date); expense.setCategory(category); expense.setAmountCents(cents); expense.setDescription(description); expenseRepo.update(expense); view.showMessage("Expense updated."); checkAlerts(ownerId, date.substr(0, 7), category);
}
void BudgetController::deleteExpense() {
    const int ownerId = Session::getUserId(); const int id = view.askChoice(); Expense expense(0, 0, 0, "", "", "");
    if (!expenseRepo.findById(id, expense) || expense.getOwnerId() != ownerId) { view.showMessage("Expense not found."); return; }
    expenseRepo.remove(id); view.showMessage("Expense deleted.");
}
void BudgetController::viewSummary() const {
    const int ownerId = Session::getUserId(); const std::string period = view.ask("Period (YYYY-MM)"); const std::string category = view.ask("Category (use All for all categories)");
    if (!isPeriod(period) || !isSafeText(category)) { view.showMessage("Invalid filter."); return; }
    view.showSummary(period, category, totalExpenses(ownerId, period, category), matchingBudget(ownerId, period, category));
}
void BudgetController::run() {
    bool running = true;
    while (running) { view.showMenu(); const int choice = view.askChoice(); const int ownerId = Session::getUserId();
        if (choice == 1) createBudget(); else if (choice == 2) view.showBudgets(budgetRepo.getByOwner(ownerId)); else if (choice == 3) recordExpense(); else if (choice == 4) view.showExpenses(expenseRepo.getByOwner(ownerId)); else if (choice == 5) { view.showMessage("Expense ID to edit:"); editExpense(); } else if (choice == 6) { view.showMessage("Expense ID to delete:"); deleteExpense(); } else if (choice == 7) viewSummary(); else if (choice == 0) running = false; else view.showMessage("Invalid choice."); }
}
