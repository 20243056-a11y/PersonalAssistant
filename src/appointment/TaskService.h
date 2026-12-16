#pragma once
#include "../core/IEntityRepository.h"
#include "Task.h"

// Business rules for tasks (no console input/output).
class TaskService {
    IEntityRepository<Task>& repo;
public:
    // Two unfinished tasks clash when their deadlines are less than this far apart.
    static constexpr int CLASH_WINDOW_SECONDS = 60 * 60;

    explicit TaskService(IEntityRepository<Task>& repo) : repo(repo) {}

    std::optional<Task> find(int ownerId, int id) const;
    std::vector<Task> list(int ownerId) const;   // by due date, then priority
    std::vector<Task> clashes(int ownerId, std::time_t dueDate, int ignoreId = 0) const;
    int add(int ownerId, const std::string& title, std::time_t dueDate, Priority priority);
    bool edit(int ownerId, int id, const std::string& title, std::time_t dueDate, Priority priority);
    bool setStatus(int ownerId, int id, TaskStatus status);
    bool remove(int ownerId, int id);
};
