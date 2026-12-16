#include "DashboardService.h"
#include "../budget/BudgetCalculator.h"
#include <algorithm>

std::vector<Appointment> DashboardService::upcomingAppointments(int ownerId, std::time_t now) const {
    std::vector<Appointment> out;
    for (const auto& a : appointments.getByOwner(ownerId))
        if (a.getEnd() > now && a.getStart() <= now + UPCOMING_DAYS * 86400) out.push_back(a);
    std::sort(out.begin(), out.end(), [](const Appointment& x, const Appointment& y) {
        return x.getStart() < y.getStart();
    });
    return out;
}

std::vector<Event> DashboardService::upcomingEvents(int ownerId, std::time_t now) const {
    std::vector<Event> out;
    for (const auto& e : events.getByOwner(ownerId))
        if (e.getDateTime() >= now && e.getDateTime() <= now + UPCOMING_DAYS * 86400) out.push_back(e);
    std::sort(out.begin(), out.end(), [](const Event& x, const Event& y) {
        return x.getDateTime() < y.getDateTime();
    });
    return out;
}

std::vector<Task> DashboardService::pendingTasks(int ownerId) const {
    std::vector<Task> out;
    for (const auto& t : tasks.getByOwner(ownerId))
        if (!t.isDone()) out.push_back(t);
    std::sort(out.begin(), out.end(), [](const Task& x, const Task& y) {
        return x.getDueDate() < y.getDueDate();
    });
    return out;
}

std::vector<Goal> DashboardService::goalsBy(int ownerId, GoalFilter filter) const {
    std::vector<Goal> out;
    for (const auto& g : goals.getByOwner(ownerId))
        if (filter == GoalFilter::All || (filter == GoalFilter::Completed) == g.isCompleted())
            out.push_back(g);
    return out;
}

int DashboardService::averageProgress(const std::vector<Goal>& list) {
    if (list.empty()) return 0;
    int total = 0;
    for (const auto& g : list) total += g.getProgress();
    return total / static_cast<int>(list.size());
}

std::vector<BudgetStatus> DashboardService::budgetStatus(int ownerId, const std::string& period) const {
    const auto spending = expenses.getByOwner(ownerId);
    std::vector<BudgetStatus> out;
    for (const auto& b : budgets.getByOwner(ownerId))
        if (b.getPeriod() == period)
            out.push_back({b, BudgetCalculator::totalSpent(spending, period, b.getCategory())});
    return out;
}

std::vector<Expense> DashboardService::expensesBetween(int ownerId, const std::string& from,
                                                       const std::string& to,
                                                       const std::string& category) const {
    std::vector<Expense> out;
    for (const auto& e : expenses.getByOwner(ownerId))
        if (e.getDate() >= from && e.getDate() <= to && (category == "All" || e.getCategory() == category))
            out.push_back(e);
    std::sort(out.begin(), out.end(), [](const Expense& x, const Expense& y) {
        return x.getDate() < y.getDate();
    });
    return out;
}

std::map<std::string, long long> DashboardService::totalsByCategory(const std::vector<Expense>& list) {
    std::map<std::string, long long> totals;
    for (const auto& e : list) totals[e.getCategory()] += e.getAmountCents();
    return totals;
}
