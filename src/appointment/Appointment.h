#pragma once
#include "../core/Entity.h"
#include "../core/JsonUtil.h"
#include <ctime>
#include <string>

class Appointment : public Entity {
    std::string title, location;
    std::time_t start, end;
public:
    Appointment(int id, int ownerId, const std::string& title, const std::string& location,
                std::time_t start, std::time_t end)
        : Entity(id, ownerId), title(title), location(location), start(start), end(end) {}

    const std::string& getTitle() const { return title; }
    const std::string& getLocation() const { return location; }
    std::time_t getStart() const { return start; }
    std::time_t getEnd() const { return end; }

    // Back-to-back appointments (one ends when the other starts) do not overlap.
    bool overlaps(const Appointment& other) const { return start < other.end && other.start < end; }

    std::string toJson() const override {
        return "{" + JsonUtil::field("id", id) + "," + JsonUtil::field("ownerId", ownerId) + "," +
               JsonUtil::field("title", title) + "," + JsonUtil::field("location", location) + "," +
               JsonUtil::field("start", static_cast<long long>(start)) + "," +
               JsonUtil::field("end", static_cast<long long>(end)) + "}";
    }

    static Appointment fromJson(const std::string& line) {
        using JsonUtil::read;
        return Appointment(std::stoi(read(line, "id")), std::stoi(read(line, "ownerId")),
                           read(line, "title"), read(line, "location"),
                           static_cast<std::time_t>(std::stoll(read(line, "start"))),
                           static_cast<std::time_t>(std::stoll(read(line, "end"))));
    }
};
