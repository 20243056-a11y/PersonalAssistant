#include "AppointmentService.h"
#include "../core/Validation.h"
#include <algorithm>

static void validate(const std::string& title, std::time_t start, std::time_t end) {
    Validation::requireTitle(title);
    if (end <= start) throw std::invalid_argument("End time must be after start time");
}

std::optional<Appointment> AppointmentService::find(int ownerId, int id) const {
    auto item = repo.findById(id);
    if (item && item->getOwnerId() != ownerId) return std::nullopt;
    return item;
}

std::vector<Appointment> AppointmentService::list(int ownerId) const {
    auto items = repo.getByOwner(ownerId);
    std::sort(items.begin(), items.end(), [](const Appointment& a, const Appointment& b) {
        return a.getStart() < b.getStart();
    });
    return items;
}

std::vector<Appointment> AppointmentService::conflicts(int ownerId, std::time_t start,
                                                       std::time_t end, int ignoreId) const {
    const Appointment candidate(0, ownerId, "", "", start, end);
    std::vector<Appointment> out;
    for (const auto& a : list(ownerId))
        if (a.getId() != ignoreId && a.overlaps(candidate)) out.push_back(a);
    return out;
}

int AppointmentService::add(int ownerId, const std::string& title, const std::string& location,
                            std::time_t start, std::time_t end) {
    validate(title, start, end);
    const int id = repo.generateId();
    repo.add(Appointment(id, ownerId, title, location, start, end));
    return id;
}

bool AppointmentService::edit(int ownerId, int id, const std::string& title,
                              const std::string& location, std::time_t start, std::time_t end) {
    validate(title, start, end);
    if (!find(ownerId, id)) return false;
    return repo.update(Appointment(id, ownerId, title, location, start, end));
}

bool AppointmentService::remove(int ownerId, int id) {
    return find(ownerId, id) && repo.remove(id);
}
