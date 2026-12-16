#pragma once
#include "../core/Entity.h"
#include "../core/JsonUtil.h"
#include <ctime>
#include <string>

enum class Priority { Low = 1, Medium = 2, High = 3 };
enum class TaskStatus { Pending = 1, InProgress = 2, Done = 3 };

inline std::string toString(Priority p) {
    return p == Priority::High ? "High" : p == Priority::Medium ? "Medium" : "Low";
}
inline std::string toString(TaskStatus s) {
    return s == TaskStatus::Done ? "Done" : s == TaskStatus::InProgress ? "In Progress" : "Pending";
}

class Task : public Entity {
    std::string title;
    std::time_t dueDate;
    Priority priority;
    TaskStatus status;
public:
    Task(int id, int ownerId, const std::string& title, std::time_t dueDate,
         Priority priority, TaskStatus status = TaskStatus::Pending)
        : Entity(id, ownerId), title(title), dueDate(dueDate), priority(priority), status(status) {}

    const std::string& getTitle() const { return title; }
    std::time_t getDueDate() const { return dueDate; }
    Priority getPriority() const { return priority; }
    TaskStatus getStatus() const { return status; }
    bool isDone() const { return status == TaskStatus::Done; }
    bool isOverdue(std::time_t now) const { return !isDone() && dueDate < now; }

    void setTitle(const std::string& value) { title = value; }
    void setDueDate(std::time_t value) { dueDate = value; }
    void setPriority(Priority value) { priority = value; }
    void setStatus(TaskStatus value) { status = value; }

    std::string toJson() const override {
        return "{" + JsonUtil::field("id", id) + "," + JsonUtil::field("ownerId", ownerId) + "," +
               JsonUtil::field("title", title) + "," +
               JsonUtil::field("dueDate", static_cast<long long>(dueDate)) + "," +
               JsonUtil::field("priority", static_cast<int>(priority)) + "," +
               JsonUtil::field("status", static_cast<int>(status)) + "}";
    }

    static Task fromJson(const std::string& line) {
        using JsonUtil::read;
        return Task(std::stoi(read(line, "id")), std::stoi(read(line, "ownerId")), read(line, "title"),
                    static_cast<std::time_t>(std::stoll(read(line, "dueDate"))),
                    static_cast<Priority>(std::stoi(read(line, "priority"))),
                    static_cast<TaskStatus>(std::stoi(read(line, "status"))));
    }
};
