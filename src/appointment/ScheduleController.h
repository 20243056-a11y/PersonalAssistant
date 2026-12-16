#pragma once
#include "../core/IController.h"
#include "AppointmentService.h"
#include "ScheduleView.h"
#include "TaskService.h"

// Console flow for "Appointments & Tasks".
class ScheduleController : public IController {
    AppointmentService& appointments;
    TaskService& tasks;
    ScheduleView view;

    void saveAppointment(int userId, int editId);   // editId 0 = new
    void saveTask(int userId, int editId);
    int askChoiceInRange(const std::string& prompt, int low, int high) const;
    void appointmentMenu(int userId);
    void taskMenu(int userId);
public:
    ScheduleController(AppointmentService& appointments, TaskService& tasks)
        : appointments(appointments), tasks(tasks) {}
    void run() override;
};
