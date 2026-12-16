#pragma once
#include "../appointment/Appointment.h"
#include "../appointment/Task.h"
#include "../budget/Budget.h"
#include "../budget/Expense.h"
#include "../core/IRepository.h"
#include "../event/Event.h"
#include "../goal/Goal.h"
#include <map>
#include <string>
#include <vector>

enum class GoalFilter { All = 1, Active = 2, Completed = 3 };

struct BudgetStatus {
    Budget budget;
    long long spentCents;
};

// Read-only summaries. Depends only on the IRepository abstraction.
class DashboardService {
    const IRepository<Appointment>& appointments;
    const IRepository<Task>& tasks;
    const IRepository<Event>& events;
    const IRepository<Goal>& goals;
    const IRepository<Budget>& budgets;
    const IRepository<Expense>& expenses;
public:
    static constexpr int UPCOMING_DAYS = 7;

    DashboardService(const IRepository<Appointment>& appointments, const IRepository<Task>& tasks,
                     const IRepository<Event>& events, const IRepository<Goal>& goals,
                     const IRepository<Budget>& budgets, const IRepository<Expense>& expenses)
        : appointments(appointments), tasks(tasks), events(events), goals(goals),
          budgets(budgets), expenses(expenses) {}

    std::vector<Appointment> upcomingAppointments(int ownerId, std::time_t now) const;
    std::vector<Event> upcomingEvents(int ownerId, std::time_t now) const;
    std::vector<Task> pendingTasks(int ownerId) const;
    std::vector<Goal> goalsBy(int ownerId, GoalFilter filter) const;
    static int averageProgress(const std::vector<Goal>& list);
    std::vector<BudgetStatus> budgetStatus(int ownerId, const std::string& period) const;
    // Dates are "YYYY-MM-DD", inclusive; category "All" matches everything.
    std::vector<Expense> expensesBetween(int ownerId, const std::string& from,
                                         const std::string& to, const std::string& category) const;
    static std::map<std::string, long long> totalsByCategory(const std::vector<Expense>& list);
};
