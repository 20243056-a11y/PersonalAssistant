#pragma once
#include "Expense.h"
#include <string>
#include <vector>

namespace BudgetCalculator {
// Total in cents for a period (YYYY-MM); category "All" matches every expense.
inline long long totalSpent(const std::vector<Expense>& expenses, const std::string& period,
                            const std::string& category) {
    long long total = 0;
    for (const Expense& e : expenses)
        if (e.getDate().substr(0, 7) == period && (category == "All" || e.getCategory() == category))
            total += e.getAmountCents();
    return total;
}
}
