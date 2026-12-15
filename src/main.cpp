#include "core/Session.h"
#include "core/PlaceholderController.h"
#include "user/UserRepository.h"
#include "user/UserController.h"
#include "user/UserView.h"
#include "budget/BudgetRepository.h"
#include "budget/ExpenseRepository.h"
#include "budget/BudgetController.h"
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
    UserRepository userRepo("data/users.json");
    UserController userController(userRepo);
    UserView view;
    BudgetRepository budgetRepo("data/budgets.json");
    ExpenseRepository expenseRepo("data/expenses.json");
    BudgetController budgetController(budgetRepo, expenseRepo);

    PlaceholderController appointments("Appointments & Tasks");
    PlaceholderController goals("Goals");
    PlaceholderController events("Events");
    PlaceholderController dashboard("Dashboard");

    std::vector<IController*> modules = {
        &appointments, &goals, &events, &budgetController, &dashboard, &userController
    };

    bool running = true;
    while (running) {
        view.showStartMenu();
        int choice = view.askChoice();
        if (choice == 1) {
            userController.registerUser();
        } else if (choice == 2) {
            if (!userController.login()) continue;
            bool loggedIn = true;
            while (loggedIn) {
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
