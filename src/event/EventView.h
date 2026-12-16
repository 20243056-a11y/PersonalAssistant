#pragma once
#include "../core/ConsoleView.h"
#include "Event.h"
#include <vector>

class EventView : public ConsoleView {
public:
    void showEvents(const std::vector<Event>& events) const {
        if (events.empty()) { showMessage("No events found."); return; }
        for (const Event& e : events)
            std::cout << "#" << e.getId() << " | " << TimeUtil::format(e.getDateTime()) << " | "
                      << e.getTitle() << " | " << e.getDescription() << "\n";
    }
};
