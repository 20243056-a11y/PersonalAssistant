#pragma once
#include "../core/IController.h"
#include "../core/IEntityRepository.h"
#include "Event.h"
#include "EventView.h"
#include <optional>

class EventController : public IController {
    IEntityRepository<Event>& repo;
    EventView view;
    static constexpr int MIN_BEFORE = 5;
    static constexpr int MAX_BEFORE = 7 * 24 * 60;
    static constexpr size_t MAX_REMINDERS = 3;

    std::optional<Event> findOwned(int ownerId, int eventId) const;
    // nullopt -> default (24h, 1h); empty -> disabled; otherwise the validated list.
    // Reminders whose time already passed are kept but marked as shown.
    static std::vector<Event::Reminder> buildReminders(
        std::time_t eventTime, std::time_t now,
        const std::optional<std::vector<int>>& customMinutes);
public:
    explicit EventController(IEntityRepository<Event>& repo) : repo(repo) {}

    int createEvent(int ownerId, const std::string& title, const std::string& description,
                    std::time_t eventTime,
                    const std::optional<std::vector<int>>& minutesBefore = std::nullopt);
    std::vector<Event> listEvents(int ownerId) const;
    bool updateEvent(int ownerId, int eventId, const std::string& title,
                     const std::string& description, std::time_t eventTime);
    bool setEventReminders(int ownerId, int eventId,
                           const std::optional<std::vector<int>>& minutesBefore);
    bool deleteEvent(int ownerId, int eventId);
    std::vector<std::string> getAlerts(int ownerId, std::time_t now);
    void run() override;
};
