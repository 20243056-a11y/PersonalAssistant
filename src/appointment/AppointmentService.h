#pragma once
#include "../core/IEntityRepository.h"
#include "Appointment.h"

// Business rules for appointments (no console input/output).
class AppointmentService {
    IEntityRepository<Appointment>& repo;
public:
    explicit AppointmentService(IEntityRepository<Appointment>& repo) : repo(repo) {}

    std::optional<Appointment> find(int ownerId, int id) const;
    std::vector<Appointment> list(int ownerId) const;   // sorted by start time
    // Appointments overlapping [start, end); ignoreId skips the one being edited.
    std::vector<Appointment> conflicts(int ownerId, std::time_t start, std::time_t end,
                                       int ignoreId = 0) const;
    int add(int ownerId, const std::string& title, const std::string& location,
            std::time_t start, std::time_t end);
    bool edit(int ownerId, int id, const std::string& title, const std::string& location,
              std::time_t start, std::time_t end);
    bool remove(int ownerId, int id);
};
