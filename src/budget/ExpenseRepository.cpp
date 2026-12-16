#include "ExpenseRepository.h"
#include <fstream>

namespace {
std::string valueOf(const std::string& line, const std::string& key) {
    const std::string pattern = "\"" + key + "\":";
    const size_t start = line.find(pattern);
    if (start == std::string::npos) return "";
    const size_t valueStart = start + pattern.size();
    if (valueStart >= line.size()) return "";
    if (line[valueStart] == '"') { const size_t end = line.find('"', valueStart + 1); return end == std::string::npos ? "" : line.substr(valueStart + 1, end - valueStart - 1); }
    const size_t end = line.find_first_of(",}", valueStart);
    return line.substr(valueStart, end - valueStart);
}
}

ExpenseRepository::ExpenseRepository(const std::string& filePath) : filePath(filePath) { load(); }
void ExpenseRepository::add(const Expense& item) { expenses.push_back(item); save(); }
bool ExpenseRepository::update(const Expense& item) {
    for (Expense& expense : expenses) if (expense.getId() == item.getId()) { expense = item; save(); return true; }
    return false;
}
bool ExpenseRepository::remove(int id) {
    for (size_t i = 0; i < expenses.size(); ++i) if (expenses[i].getId() == id) { expenses.erase(expenses.begin() + i); save(); return true; }
    return false;
}
std::vector<Expense> ExpenseRepository::getByOwner(int ownerId) const {
    std::vector<Expense> result;
    for (const Expense& expense : expenses) if (expense.getOwnerId() == ownerId) result.push_back(expense);
    return result;
}
bool ExpenseRepository::findById(int id, Expense& result) const {
    for (const Expense& expense : expenses) if (expense.getId() == id) { result = expense; return true; }
    return false;
}
int ExpenseRepository::generateId() { return nextId++; }
void ExpenseRepository::save() { std::ofstream out(filePath); for (const Expense& expense : expenses) out << expense.toJson() << '\n'; }
void ExpenseRepository::load() {
    expenses.clear(); nextId = 1; std::ifstream in(filePath); std::string line;
    while (std::getline(in, line)) {
        try {
            const int id = std::stoi(valueOf(line, "id"));
            expenses.emplace_back(id, std::stoi(valueOf(line, "ownerId")), std::stoll(valueOf(line, "amountCents")),
                valueOf(line, "date"), valueOf(line, "category"), valueOf(line, "description"));
            if (id >= nextId) nextId = id + 1;
        } catch (...) {}
    }
}
