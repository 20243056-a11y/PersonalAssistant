#pragma once
#include "../core/ConsoleView.h"
#include <iomanip>
#include <sstream>

class DashboardView : public ConsoleView {
public:
    static std::string money(long long cents) {
        std::ostringstream out;
        out << std::fixed << std::setprecision(2) << cents / 100.0;
        return out.str();
    }
    void heading(const std::string& text) const { showMessage("\n--- " + text + " ---"); }
    std::string askDate(const std::string& prompt) const {
        while (true) {
            const std::string text = askString(prompt);
            std::time_t unused{};
            if (TimeUtil::parse(text, false, unused)) return text;
            showMessage("Invalid date (expected YYYY-MM-DD), try again.");
        }
    }
};
