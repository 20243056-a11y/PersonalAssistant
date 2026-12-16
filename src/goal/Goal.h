#pragma once
#include "../core/Entity.h"
#include "../core/JsonUtil.h"
#include <ctime>
#include <string>

class Goal : public Entity {
    std::string title, description;
    std::time_t targetDate;
    int progress;
public:
    Goal(int id, int ownerId, const std::string& title, const std::string& description,
         std::time_t targetDate, int progress = 0)
        : Entity(id, ownerId), title(title), description(description),
          targetDate(targetDate), progress(progress) {}

    const std::string& getTitle() const { return title; }
    const std::string& getDescription() const { return description; }
    std::time_t getTargetDate() const { return targetDate; }
    int getProgress() const { return progress; }
    bool isCompleted() const { return progress >= 100; }

    void setTitle(const std::string& value) { title = value; }
    void setDescription(const std::string& value) { description = value; }
    void setTargetDate(std::time_t value) { targetDate = value; }
    void setProgress(int value) { progress = value; }

    std::string toJson() const override {
        return "{" + JsonUtil::field("id", id) + "," + JsonUtil::field("ownerId", ownerId) + "," +
               JsonUtil::field("title", title) + "," + JsonUtil::field("description", description) + "," +
               JsonUtil::field("targetDate", static_cast<long long>(targetDate)) + "," +
               JsonUtil::field("progress", progress) + "}";
    }

    static Goal fromJson(const std::string& line) {
        using JsonUtil::read;
        return Goal(std::stoi(read(line, "id")), std::stoi(read(line, "ownerId")),
                    read(line, "title"), read(line, "description"),
                    static_cast<std::time_t>(std::stoll(read(line, "targetDate"))),
                    std::stoi(read(line, "progress")));
    }
};
