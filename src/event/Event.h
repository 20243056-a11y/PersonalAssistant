#pragma once
#include "../core/Entity.h"
#include "../core/JsonUtil.h"
#include <ctime>
#include <sstream>
#include <string>
#include <vector>

class Event : public Entity {
public:
    struct Reminder {
        int minutesBefore = 0;
        bool shown = false;
    };
private:
    std::string title, description;
    std::time_t dateTime;
    std::vector<Reminder> reminders;
public:
    Event(int id, int ownerId, const std::string& title, const std::string& description,
          std::time_t dateTime, const std::vector<Reminder>& reminders)
        : Entity(id, ownerId), title(title), description(description),
          dateTime(dateTime), reminders(reminders) {}

    const std::string& getTitle() const { return title; }
    const std::string& getDescription() const { return description; }
    std::time_t getDateTime() const { return dateTime; }
    std::vector<Reminder>& getReminders() { return reminders; }
    const std::vector<Reminder>& getReminders() const { return reminders; }

    void setTitle(const std::string& value) { title = value; }
    void setDescription(const std::string& value) { description = value; }
    void setDateTime(std::time_t value) { dateTime = value; }
    void setReminders(const std::vector<Reminder>& value) { reminders = value; }

    // Reminders are stored as "minutes:shown;minutes:shown".
    std::string toJson() const override {
        std::string list;
        for (const Reminder& r : reminders)
            list += std::to_string(r.minutesBefore) + ":" + (r.shown ? "1" : "0") + ";";
        return "{" + JsonUtil::field("id", id) + "," + JsonUtil::field("ownerId", ownerId) + "," +
               JsonUtil::field("title", title) + "," + JsonUtil::field("description", description) + "," +
               JsonUtil::field("dateTime", static_cast<long long>(dateTime)) + "," +
               JsonUtil::field("reminders", list) + "}";
    }

    static Event fromJson(const std::string& line) {
        using JsonUtil::read;
        std::vector<Reminder> list;
        std::istringstream in(read(line, "reminders"));
        std::string part;
        while (std::getline(in, part, ';')) {
            Reminder r;
            r.minutesBefore = std::stoi(part);
            r.shown = part.back() == '1';
            list.push_back(r);
        }
        return Event(std::stoi(read(line, "id")), std::stoi(read(line, "ownerId")),
                     read(line, "title"), read(line, "description"),
                     static_cast<std::time_t>(std::stoll(read(line, "dateTime"))), list);
    }
};
