#include "core/Session.h"
#include "core/JsonRepository.h"
#include "appointment/ScheduleController.h"
#include "goal/GoalController.h"
#include "event/EventController.h"
#include "dashboard/DashboardController.h"
#include "user/UserRepository.h"
#include "user/UserController.h"
#include "user/UserView.h"
#include "budget/BudgetRepository.h"
#include "budget/ExpenseRepository.h"
#include "budget/BudgetController.h"
#include <filesystem>
#include <iostream>
#include <vector>

void showMainMenu() {
    std::cout << "\n=== Main Menu ===\n";
    std::cout << "1. Appointments & Tasks\n";
    std::cout << "2. Goals\n";
    std::cout << "3. Events\n";
    std::cout << "4. Budget & Expenses\n";
    std::cout << "5. Dashboard\n";
    std::cout << "6. Profile\n";
    std::cout << "7. Logout\n";
}

int main() {
    std::filesystem::create_directories("data");

    UserRepository userRepo("data/users.json");
    UserController userController(userRepo);
    UserView view;
    BudgetRepository budgetRepo("data/budgets.json");
    ExpenseRepository expenseRepo("data/expenses.json");
    BudgetController budgetController(budgetRepo, expenseRepo);

    JsonRepository<Appointment> appointmentRepo("data/appointments.json");
    JsonRepository<Task> taskRepo("data/tasks.json");
    JsonRepository<Goal> goalRepo("data/goals.json");
    JsonRepository<Event> eventRepo("data/events.json");

    AppointmentService appointmentService(appointmentRepo);
    TaskService taskService(taskRepo);
    DashboardService dashboardService(appointmentRepo, taskRepo, eventRepo, goalRepo,
                                      budgetRepo, expenseRepo);

    ScheduleController schedule(appointmentService, taskService);
    GoalController goals(goalRepo);
    EventController events(eventRepo);
    DashboardController dashboard(dashboardService);

    std::vector<IController*> modules = {
        &schedule, &goals, &events, &budgetController, &dashboard, &userController
    };

    bool running = true;
    while (running) {
        view.showStartMenu();
        int choice = view.askChoice();
        if (choice == 1) {
            userController.registerUser();
        } else if (choice == 2) {
            if (!userController.login()) continue;
            dashboard.showOverview(Session::getUserId());
            bool loggedIn = true;
            while (loggedIn) {
                for (const auto& alert : events.getAlerts(Session::getUserId(), std::time(nullptr)))
                    view.showMessage(alert);
                showMainMenu();
                int option = view.askChoice();
                if (option >= 1 && option <= 6) {
                    modules[option - 1]->run();
                } else if (option == 7) {
                    userController.logout();
                    loggedIn = false;
                } else {
                    view.showMessage("Invalid choice.");
                }
            }
        } else if (choice == 0) {
            running = false;
        } else {
            view.showMessage("Invalid choice.");
        }
    }
    return 0;
}
