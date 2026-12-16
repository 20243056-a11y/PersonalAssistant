#pragma once
#include "../core/IController.h"
#include "../core/IEntityRepository.h"
#include "Goal.h"
#include "GoalView.h"

class GoalController : public IController {
    IEntityRepository<Goal>& repo;
    GoalView view;
    std::optional<Goal> findOwned(int ownerId, int goalId) const;
public:
    explicit GoalController(IEntityRepository<Goal>& repo) : repo(repo) {}

    int createGoal(int ownerId, const std::string& title,
                   const std::string& description, std::time_t targetDate);
    std::vector<Goal> listGoals(int ownerId) const { return repo.getByOwner(ownerId); }
    bool updateGoal(int ownerId, int goalId, const std::string& title,
                    const std::string& description, std::time_t targetDate);
    bool updateProgress(int ownerId, int goalId, int progress);
    bool deleteGoal(int ownerId, int goalId);
    void run() override;
};
