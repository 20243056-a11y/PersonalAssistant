#include "DashboardController.h"
#include "../core/Session.h"

void DashboardController::showOverview(int userId) const {
    const std::time_t now = std::time(nullptr);
    view.showMessage("\n===== Dashboard (" + TimeUtil::format(now) + ") =====");

    view.heading("Appointments in the next 7 days");
    const auto appointments = service.upcomingAppointments(userId, now);
    if (appointments.empty()) view.showMessage("None.");
    for (const auto& a : appointments)
        view.showMessage(TimeUtil::format(a.getStart()) + "  " + a.getTitle());

    view.heading("Events in the next 7 days");
    const auto events = service.upcomingEvents(userId, now);
    if (events.empty()) view.showMessage("None.");
    for (const auto& e : events)
        view.showMessage(TimeUtil::format(e.getDateTime()) + "  " + e.getTitle());

    view.heading("Pending tasks");
    const auto tasks = service.pendingTasks(userId);
    if (tasks.empty()) view.showMessage("None.");
    for (const auto& t : tasks)
        view.showMessage(TimeUtil::format(t.getDueDate()) + "  " + t.getTitle() + " (" +
                         toString(t.getPriority()) + ", " + toString(t.getStatus()) + ")" +
                         (t.isOverdue(now) ? " OVERDUE" : ""));

    view.heading("Active goals");
    const auto goals = service.goalsBy(userId, GoalFilter::Active);
    if (goals.empty()) view.showMessage("None.");
    for (const auto& g : goals)
        view.showMessage(g.getTitle() + ": " + std::to_string(g.getProgress()) + "%");

    const std::string month = TimeUtil::format(now, "%Y-%m");
    view.heading("Budget status for " + month);
    const auto budgets = service.budgetStatus(userId, month);
    if (budgets.empty()) view.showMessage("No budget defined for this month.");
    for (const auto& s : budgets) {
        const long long limit = s.budget.getAmountCents();
        std::string flag;
        if (s.spentCents > limit) flag = "  EXCEEDED";
        else if (s.spentCents * 100 >= limit * s.budget.getAlertThreshold()) flag = "  near limit";
        view.showMessage(s.budget.getCategory() + ": spent " + DashboardView::money(s.spentCents) +
                         " of " + DashboardView::money(limit) + ", remaining " +
                         DashboardView::money(limit - s.spentCents) + flag);
    }
}

void DashboardController::goalSummary(int userId) const {
    const int choice = view.askInt("Show 1) all 2) active 3) completed : ");
    if (choice < 1 || choice > 3) { view.showMessage("Invalid filter."); return; }
    const auto goals = service.goalsBy(userId, static_cast<GoalFilter>(choice));
    view.heading("Goal progress summary");
    for (const auto& g : goals)
        view.showMessage(g.getTitle() + ": " + std::to_string(g.getProgress()) + "%" +
                         (g.isCompleted() ? " (completed)" : ""));
    view.showMessage("Goals: " + std::to_string(goals.size()) + ", average progress: " +
                     std::to_string(DashboardService::averageProgress(goals)) + "%");
}

void DashboardController::financialSummary(int userId) const {
    const std::string from = view.askDate("From (YYYY-MM-DD): ");
    const std::string to = view.askDate("To   (YYYY-MM-DD): ");
    if (to < from) { view.showMessage("'To' date is before 'From' date."); return; }
    std::string category = view.askString("Category (empty for all): ");
    if (category.empty()) category = "All";

    const auto list = service.expensesBetween(userId, from, to, category);
    view.heading("Financial activity");
    long long total = 0;
    for (const auto& e : list) {
        view.showMessage(e.getDate() + "  " + e.getCategory() + "  " +
                         DashboardView::money(e.getAmountCents()) + "  " + e.getDescription());
        total += e.getAmountCents();
    }
    view.heading("Totals by category");
    for (const auto& entry : DashboardService::totalsByCategory(list))
        view.showMessage(entry.first + ": " + DashboardView::money(entry.second));
    view.showMessage("Total: " + DashboardView::money(total));
}

void DashboardController::run() {
    const int userId = Session::getUserId();
    int choice;
    do {
        view.showMessage("\n=== Dashboard ===\n1. Overview\n2. Goal progress summary\n"
                         "3. Financial activity summary\n0. Back");
        choice = view.askInt("Choice: ");
        if (choice == 1) showOverview(userId);
        else if (choice == 2) goalSummary(userId);
        else if (choice == 3) financialSummary(userId);
        else if (choice != 0) view.showMessage("Invalid choice.");
    } while (choice != 0);
}
