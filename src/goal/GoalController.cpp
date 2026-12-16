#include "GoalController.h"
#include "../core/Session.h"
#include "../core/Validation.h"

std::optional<Goal> GoalController::findOwned(int ownerId, int goalId) const {
    std::optional<Goal> goal = repo.findById(goalId);
    if (goal && goal->getOwnerId() != ownerId) return std::nullopt;
    return goal;
}

int GoalController::createGoal(int ownerId, const std::string& title,
                               const std::string& description, std::time_t targetDate) {
    Validation::requireTitle(title);
    const int id = repo.generateId();
    repo.add(Goal(id, ownerId, title, description, targetDate));
    return id;
}

bool GoalController::updateGoal(int ownerId, int goalId, const std::string& title,
                                const std::string& description, std::time_t targetDate) {
    Validation::requireTitle(title);
    auto goal = findOwned(ownerId, goalId);
    if (!goal) return false;
    goal->setTitle(title);
    goal->setDescription(description);
    goal->setTargetDate(targetDate);
    return repo.update(*goal);
}

bool GoalController::updateProgress(int ownerId, int goalId, int progress) {
    if (progress < 0 || progress > 100)
        throw std::invalid_argument("Progress must be 0..100");
    auto goal = findOwned(ownerId, goalId);
    if (!goal) return false;
    goal->setProgress(progress);
    return repo.update(*goal);
}

bool GoalController::deleteGoal(int ownerId, int goalId) {
    return findOwned(ownerId, goalId) && repo.remove(goalId);
}

void GoalController::run() {
    const int userId = Session::getUserId();
    int choice;
    do {
        view.showMessage("\n=== Goals ===\n1. List\n2. Create\n3. Update progress\n4. Edit\n5. Delete\n0. Back");
        choice = view.askInt("Choice: ");
        try {
            if (choice == 1) {
                view.showGoals(listGoals(userId));
            } else if (choice == 2) {
                const std::string t = view.askString("Title: ");
                const std::string d = view.askString("Description: ");
                const std::time_t date = view.askDateTime("Target date (YYYY-MM-DD HH:MM): ");
                view.showMessage("Created goal id=" + std::to_string(createGoal(userId, t, d, date)));
            } else if (choice == 3) {
                const int id = view.askInt("Goal id: ");
                const int progress = view.askInt("Progress 0-100: ");
                view.showMessage(updateProgress(userId, id, progress) ? "Updated." : "Not found / not yours.");
            } else if (choice == 4) {
                const int id = view.askInt("Goal id: ");
                const std::string t = view.askString("New title: ");
                const std::string d = view.askString("New description: ");
                const std::time_t date = view.askDateTime("New target date (YYYY-MM-DD HH:MM): ");
                view.showMessage(updateGoal(userId, id, t, d, date) ? "Updated." : "Not found / not yours.");
            } else if (choice == 5) {
                const int id = view.askInt("Goal id to delete: ");
                if (view.askYesNo("Are you sure? (y/n): "))
                    view.showMessage(deleteGoal(userId, id) ? "Deleted." : "Not found / not yours.");
            } else if (choice != 0) {
                view.showMessage("Invalid choice.");
            }
        } catch (const std::exception& e) {
            view.showMessage(std::string("Error: ") + e.what());
        }
    } while (choice != 0);
}
