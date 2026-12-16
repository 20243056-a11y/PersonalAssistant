#pragma once
#include "../core/ConsoleView.h"
#include "Goal.h"
#include <vector>

class GoalView : public ConsoleView {
public:
    void showGoals(const std::vector<Goal>& goals) const {
        if (goals.empty()) { showMessage("No goals found."); return; }
        for (const Goal& g : goals)
            std::cout << "#" << g.getId() << " | " << g.getTitle() << " | " << g.getProgress() << "%"
                      << (g.isCompleted() ? " Completed" : "")
                      << " | target " << TimeUtil::format(g.getTargetDate())
                      << " | " << g.getDescription() << "\n";
    }
};
