#pragma once
#include "../core/ConsoleView.h"
#include "Appointment.h"
#include "Task.h"
#include <vector>

class ScheduleView : public ConsoleView {
public:
    void showAppointment(const Appointment& a) const {
        std::cout << "#" << a.getId() << " | " << TimeUtil::format(a.getStart()) << " -> "
                  << TimeUtil::format(a.getEnd()) << " | " << a.getTitle() << " | " << a.getLocation() << "\n";
    }
    void showTask(const Task& t) const {
        std::cout << "#" << t.getId() << " | due " << TimeUtil::format(t.getDueDate()) << " | "
                  << toString(t.getPriority()) << " | [" << toString(t.getStatus()) << "]"
                  << (t.isOverdue(std::time(nullptr)) ? " OVERDUE" : "") << " | " << t.getTitle() << "\n";
    }
    void showAppointments(const std::vector<Appointment>& list) const {
        if (list.empty()) { showMessage("No appointments found."); return; }
        for (const auto& a : list) showAppointment(a);
    }
    void showTasks(const std::vector<Task>& list) const {
        if (list.empty()) { showMessage("No tasks found."); return; }
        for (const auto& t : list) showTask(t);
    }
};
