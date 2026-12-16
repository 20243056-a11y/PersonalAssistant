#include "EventController.h"
#include "../core/Session.h"
#include "../core/Validation.h"
#include <algorithm>

std::optional<Event> EventController::findOwned(int ownerId, int eventId) const {
    std::optional<Event> event = repo.findById(eventId);
    if (event && event->getOwnerId() != ownerId) return std::nullopt;
    return event;
}

std::vector<Event::Reminder> EventController::buildReminders(
    std::time_t eventTime, std::time_t now,
    const std::optional<std::vector<int>>& customMinutes) {
    const std::vector<int> minutes = customMinutes ? *customMinutes : std::vector<int>{24 * 60, 60};
    if (minutes.size() > MAX_REMINDERS)
        throw std::invalid_argument("At most 3 reminders allowed");

    std::vector<Event::Reminder> out;
    for (int m : minutes) {
        if (m < MIN_BEFORE || m > MAX_BEFORE)
            throw std::invalid_argument("Reminder must be between 5 minutes and 7 days");
        Event::Reminder r;
        r.minutesBefore = m;
        r.shown = eventTime - m * 60 <= now;
        out.push_back(r);
    }
    return out;
}

int EventController::createEvent(int ownerId, const std::string& title,
                                 const std::string& description, std::time_t eventTime,
                                 const std::optional<std::vector<int>>& minutesBefore) {
    Validation::requireTitle(title);
    const auto reminders = buildReminders(eventTime, std::time(nullptr), minutesBefore);
    const int id = repo.generateId();
    repo.add(Event(id, ownerId, title, description, eventTime, reminders));
    return id;
}

std::vector<Event> EventController::listEvents(int ownerId) const {
    std::vector<Event> events = repo.getByOwner(ownerId);
    std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
        return a.getDateTime() < b.getDateTime();
    });
    return events;
}

bool EventController::updateEvent(int ownerId, int eventId, const std::string& title,
                                  const std::string& description, std::time_t eventTime) {
    Validation::requireTitle(title);
    auto event = findOwned(ownerId, eventId);
    if (!event) return false;
    event->setTitle(title);
    event->setDescription(description);
    if (eventTime != event->getDateTime()) {   // rescheduled: re-arm the reminders
        std::vector<int> minutes;
        for (const auto& r : event->getReminders()) minutes.push_back(r.minutesBefore);
        event->setDateTime(eventTime);
        event->setReminders(buildReminders(eventTime, std::time(nullptr), minutes));
    }
    return repo.update(*event);
}

bool EventController::setEventReminders(int ownerId, int eventId,
                                        const std::optional<std::vector<int>>& minutesBefore) {
    auto event = findOwned(ownerId, eventId);
    if (!event) return false;
    event->setReminders(buildReminders(event->getDateTime(), std::time(nullptr), minutesBefore));
    return repo.update(*event);
}

bool EventController::deleteEvent(int ownerId, int eventId) {
    return findOwned(ownerId, eventId) && repo.remove(eventId);
}

std::vector<std::string> EventController::getAlerts(int ownerId, std::time_t now) {
    std::vector<std::string> out;
    for (Event& event : repo.getByOwner(ownerId)) {
        bool due = false;
        for (auto& r : event.getReminders()) {
            if (r.shown) continue;
            if (now >= event.getDateTime() - r.minutesBefore * 60 && now < event.getDateTime()) {
                r.shown = true;
                due = true;
            }
        }
        if (!due) continue;
        // One message per event, showing the real time left.
        const long long left = (static_cast<long long>(event.getDateTime() - now) + 59) / 60;
        out.push_back("Reminder: " + event.getTitle() + " in " + std::to_string(left) +
                      " min (" + TimeUtil::format(event.getDateTime()) + ")");
        repo.update(event);
    }
    return out;
}

void EventController::run() {
    const int userId = Session::getUserId();
    int choice;
    do {
        view.showMessage("\n=== Events ===\n1. List\n2. Create\n3. Edit\n4. Delete\n"
                         "5. Check alerts now\n6. Set reminders\n0. Back");
        choice = view.askInt("Choice: ");
        try {
            if (choice == 1) {
                view.showEvents(listEvents(userId));
            } else if (choice == 2) {
                const std::string t = view.askString("Title: ");
                const std::string d = view.askString("Description: ");
                const std::time_t when = view.askDateTime("Event date (YYYY-MM-DD HH:MM): ");
                view.showMessage("Created event id=" + std::to_string(createEvent(userId, t, d, when)));
            } else if (choice == 3) {
                const int id = view.askInt("Event id: ");
                const std::string t = view.askString("New title: ");
                const std::string d = view.askString("New description: ");
                const std::time_t when = view.askDateTime("New date (YYYY-MM-DD HH:MM): ");
                view.showMessage(updateEvent(userId, id, t, d, when) ? "Updated." : "Not found / not yours.");
            } else if (choice == 4) {
                const int id = view.askInt("Event id to delete: ");
                if (view.askYesNo("Are you sure? (y/n): "))
                    view.showMessage(deleteEvent(userId, id) ? "Deleted." : "Not found / not yours.");
            } else if (choice == 5) {
                const auto alerts = getAlerts(userId, std::time(nullptr));
                if (alerts.empty()) view.showMessage("No alerts.");
                for (const auto& a : alerts) view.showMessage(a);
            } else if (choice == 6) {
                const int id = view.askInt("Event id: ");
                const int mode = view.askInt("Mode: 1) default  2) disable  3) custom : ");
                std::optional<std::vector<int>> minutes;
                if (mode == 2) {
                    minutes = std::vector<int>{};
                } else if (mode == 3) {
                    const int n = view.askInt("How many (1-3)? ");
                    if (n < 1 || n > static_cast<int>(MAX_REMINDERS))
                        throw std::invalid_argument("Choose between 1 and 3 reminders");
                    minutes = std::vector<int>{};
                    for (int i = 0; i < n; ++i) minutes->push_back(view.askInt("Minutes before: "));
                } else if (mode != 1) {
                    throw std::invalid_argument("Invalid mode");
                }
                view.showMessage(setEventReminders(userId, id, minutes) ? "Reminders saved." : "Not found / not yours.");
            } else if (choice != 0) {
                view.showMessage("Invalid choice.");
            }
        } catch (const std::exception& e) {
            view.showMessage(std::string("Error: ") + e.what());
        }
    } while (choice != 0);
}
