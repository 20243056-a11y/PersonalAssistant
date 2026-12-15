#include "BudgetRepository.h"
#include <fstream>

namespace {
std::string valueOf(const std::string& line, const std::string& key) {
    const std::string pattern = "\"" + key + "\":";
    const size_t start = line.find(pattern);
    if (start == std::string::npos) return "";
    const size_t valueStart = start + pattern.size();
    if (valueStart >= line.size()) return "";
    if (line[valueStart] == '"') {
        const size_t end = line.find('"', valueStart + 1);
        return end == std::string::npos ? "" : line.substr(valueStart + 1, end - valueStart - 1);
    }
    const size_t end = line.find_first_of(",}", valueStart);
    return line.substr(valueStart, end - valueStart);
}
}

BudgetRepository::BudgetRepository(const std::string& filePath) : filePath(filePath) { load(); }
void BudgetRepository::add(const Budget& item) { budgets.push_back(item); save(); }
bool BudgetRepository::update(const Budget& item) {
    for (Budget& budget : budgets) if (budget.getId() == item.getId()) { budget = item; save(); return true; }
    return false;
}
bool BudgetRepository::remove(int id) {
    for (size_t i = 0; i < budgets.size(); ++i) if (budgets[i].getId() == id) { budgets.erase(budgets.begin() + i); save(); return true; }
    return false;
}
std::vector<Budget> BudgetRepository::getByOwner(int ownerId) const {
    std::vector<Budget> result;
    for (const Budget& budget : budgets) if (budget.getOwnerId() == ownerId) result.push_back(budget);
    return result;
}
bool BudgetRepository::findById(int id, Budget& result) const {
    for (const Budget& budget : budgets) if (budget.getId() == id) { result = budget; return true; }
    return false;
}
int BudgetRepository::generateId() { return nextId++; }
void BudgetRepository::save() { std::ofstream out(filePath); for (const Budget& budget : budgets) out << budget.toJson() << '\n'; }
void BudgetRepository::load() {
    budgets.clear(); nextId = 1; std::ifstream in(filePath); std::string line;
    while (std::getline(in, line)) {
        try {
            const int id = std::stoi(valueOf(line, "id"));
            budgets.emplace_back(id, std::stoi(valueOf(line, "ownerId")), std::stoll(valueOf(line, "amountCents")),
                valueOf(line, "period"), valueOf(line, "category"), std::stoi(valueOf(line, "alertThreshold")));
            if (id >= nextId) nextId = id + 1;
        } catch (...) {}
    }
}
