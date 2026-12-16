#include "TaskService.h"
#include "../core/Validation.h"
#include <algorithm>
#include <cstdlib>

std::optional<Task> TaskService::find(int ownerId, int id) const {
    auto item = repo.findById(id);
    if (item && item->getOwnerId() != ownerId) return std::nullopt;
    return item;
}

std::vector<Task> TaskService::list(int ownerId) const {
    auto items = repo.getByOwner(ownerId);
    std::sort(items.begin(), items.end(), [](const Task& a, const Task& b) {
        if (a.getDueDate() != b.getDueDate()) return a.getDueDate() < b.getDueDate();
        return a.getPriority() > b.getPriority();
    });
    return items;
}

std::vector<Task> TaskService::clashes(int ownerId, std::time_t dueDate, int ignoreId) const {
    std::vector<Task> out;
    for (const auto& t : list(ownerId))
        if (t.getId() != ignoreId && !t.isDone() &&
            std::llabs(static_cast<long long>(t.getDueDate() - dueDate)) < CLASH_WINDOW_SECONDS)
            out.push_back(t);
    return out;
}

int TaskService::add(int ownerId, const std::string& title, std::time_t dueDate, Priority priority) {
    Validation::requireTitle(title);
    const int id = repo.generateId();
    repo.add(Task(id, ownerId, title, dueDate, priority));
    return id;
}

bool TaskService::edit(int ownerId, int id, const std::string& title, std::time_t dueDate,
                       Priority priority) {
    Validation::requireTitle(title);
    auto task = find(ownerId, id);
    if (!task) return false;
    task->setTitle(title);
    task->setDueDate(dueDate);
    task->setPriority(priority);
    return repo.update(*task);
}

bool TaskService::setStatus(int ownerId, int id, TaskStatus status) {
    auto task = find(ownerId, id);
    if (!task) return false;
    task->setStatus(status);
    return repo.update(*task);
}

bool TaskService::remove(int ownerId, int id) {
    return find(ownerId, id) && repo.remove(id);
}
