#include "ScheduleController.h"
#include "../core/Session.h"

int ScheduleController::askChoiceInRange(const std::string& prompt, int low, int high) const {
    while (true) {
        const int value = view.askInt(prompt);
        if (value >= low && value <= high) return value;
        view.showMessage("Please choose " + std::to_string(low) + "-" + std::to_string(high) + ".");
    }
}

void ScheduleController::saveAppointment(int userId, int editId) {
    const std::string title = view.askString("Title: ");
    const std::string location = view.askString("Location: ");
    const std::time_t start = view.askDateTime("Start (YYYY-MM-DD HH:MM): ");
    const std::time_t end = view.askDateTime("End   (YYYY-MM-DD HH:MM): ");

    const auto found = appointments.conflicts(userId, start, end, editId);
    if (end > start && !found.empty()) {
        view.showMessage("Warning: this overlaps with:");
        view.showAppointments(found);
        if (!view.askYesNo("Save anyway? (y/n): ")) { view.showMessage("Not saved."); return; }
    }
    if (editId == 0)
        view.showMessage("Created appointment id=" +
                         std::to_string(appointments.add(userId, title, location, start, end)));
    else
        view.showMessage(appointments.edit(userId, editId, title, location, start, end)
                             ? "Updated." : "Not found / not yours.");
}

void ScheduleController::saveTask(int userId, int editId) {
    const std::string title = view.askString("Title: ");
    const std::time_t due = view.askDateTime("Due (YYYY-MM-DD HH:MM): ");
    const auto priority = static_cast<Priority>(
        askChoiceInRange("Priority 1) Low 2) Medium 3) High : ", 1, 3));

    const auto found = tasks.clashes(userId, due, editId);
    if (!found.empty()) {
        view.showMessage("Warning: deadline clashes with:");
        view.showTasks(found);
        if (!view.askYesNo("Save anyway? (y/n): ")) { view.showMessage("Not saved."); return; }
    }
    if (editId == 0)
        view.showMessage("Created task id=" + std::to_string(tasks.add(userId, title, due, priority)));
    else
        view.showMessage(tasks.edit(userId, editId, title, due, priority)
                             ? "Updated." : "Not found / not yours.");
}

void ScheduleController::appointmentMenu(int userId) {
    int choice;
    do {
        view.showMessage("\n=== Appointments ===\n1. View\n2. Add\n3. Edit\n4. Delete\n0. Back");
        choice = view.askInt("Choice: ");
        try {
            if (choice == 1) {
                view.showAppointments(appointments.list(userId));
            } else if (choice == 2) {
                saveAppointment(userId, 0);
            } else if (choice == 3) {
                const int id = view.askInt("Appointment id: ");
                if (appointments.find(userId, id)) saveAppointment(userId, id);
                else view.showMessage("Not found / not yours.");
            } else if (choice == 4) {
                const int id = view.askInt("Appointment id to delete: ");
                if (view.askYesNo("Are you sure? (y/n): "))
                    view.showMessage(appointments.remove(userId, id) ? "Deleted." : "Not found / not yours.");
            } else if (choice != 0) {
                view.showMessage("Invalid choice.");
            }
        } catch (const std::exception& e) {
            view.showMessage(std::string("Error: ") + e.what());
        }
    } while (choice != 0);
}

void ScheduleController::taskMenu(int userId) {
    int choice;
    do {
        view.showMessage("\n=== Tasks ===\n1. View\n2. Add\n3. Edit\n4. Update status\n5. Delete\n0. Back");
        choice = view.askInt("Choice: ");
        try {
            if (choice == 1) {
                view.showTasks(tasks.list(userId));
            } else if (choice == 2) {
                saveTask(userId, 0);
            } else if (choice == 3) {
                const int id = view.askInt("Task id: ");
                if (tasks.find(userId, id)) saveTask(userId, id);
                else view.showMessage("Not found / not yours.");
            } else if (choice == 4) {
                const int id = view.askInt("Task id: ");
                const auto status = static_cast<TaskStatus>(
                    askChoiceInRange("Status 1) Pending 2) In Progress 3) Done : ", 1, 3));
                view.showMessage(tasks.setStatus(userId, id, status) ? "Updated." : "Not found / not yours.");
            } else if (choice == 5) {
                const int id = view.askInt("Task id to delete: ");
                if (view.askYesNo("Are you sure? (y/n): "))
                    view.showMessage(tasks.remove(userId, id) ? "Deleted." : "Not found / not yours.");
            } else if (choice != 0) {
                view.showMessage("Invalid choice.");
            }
        } catch (const std::exception& e) {
            view.showMessage(std::string("Error: ") + e.what());
        }
    } while (choice != 0);
}

void ScheduleController::run() {
    const int userId = Session::getUserId();
    int choice;
    do {
        view.showMessage("\n=== Appointments & Tasks ===\n1. Appointments\n2. Tasks\n0. Back");
        choice = view.askInt("Choice: ");
        if (choice == 1) appointmentMenu(userId);
        else if (choice == 2) taskMenu(userId);
        else if (choice != 0) view.showMessage("Invalid choice.");
    } while (choice != 0);
}
