// Automated tests. No external framework needed: build, then run "unit_tests" or "ctest".
#include "../src/appointment/AppointmentService.h"
#include "../src/appointment/TaskService.h"
#include "../src/budget/BudgetCalculator.h"
#include "../src/core/JsonRepository.h"
#include "../src/core/Session.h"
#include "../src/core/TimeUtil.h"
#include "../src/event/EventController.h"
#include "../src/goal/GoalController.h"
#include "../src/user/UserController.h"
#include <cstdio>
#include <iostream>
#include <sstream>

static int failures = 0;
#define CHECK(condition) \
    do { if (!(condition)) { ++failures; std::cerr << "FAIL line " << __LINE__ << ": " #condition "\n"; } } while (0)

static std::time_t at(const char* text) {
    std::time_t t{};
    TimeUtil::parse(text, true, t);
    return t;
}

// Returns a file name with no leftover data from a previous run.
static const char* fresh(const char* name) { std::remove(name); return name; }

static void testLogin() {
    UserRepository repo(fresh("test_users.json"));
    UserController controller(repo);
    std::istringstream input("sara\nSara Ali\nsara@example.com\nsecret1\n"   // register
                             "sara\nwrong-pass\n"                            // bad login
                             "sara\nsecret1\n");                             // good login
    std::ostringstream output;
    auto* oldIn = std::cin.rdbuf(input.rdbuf());
    auto* oldOut = std::cout.rdbuf(output.rdbuf());
    controller.registerUser();
    const bool bad = controller.login();
    const bool good = controller.login();
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    CHECK(!bad);
    CHECK(good);
    CHECK(Session::isLoggedIn());
    Session::logout();
}

static void testExpenseTotal() {
    const std::vector<Expense> list = {
        Expense(1, 1, 1050, "2026-12-01", "Food", ""), Expense(2, 1, 2000, "2026-12-15", "Transport", ""),
        Expense(3, 1, 9999, "2026-11-30", "Food", "")};
    CHECK(BudgetCalculator::totalSpent(list, "2026-12", "All") == 3050);
    CHECK(BudgetCalculator::totalSpent(list, "2026-12", "Food") == 1050);
    CHECK(BudgetCalculator::totalSpent(list, "2027-01", "All") == 0);
}

static void testConflictDetection() {
    JsonRepository<Appointment> repo(fresh("test_appointments.json"));
    AppointmentService service(repo);
    const int id = service.add(1, "Dentist", "", at("2027-03-01 10:00"), at("2027-03-01 11:00"));
    CHECK(service.conflicts(1, at("2027-03-01 10:30"), at("2027-03-01 11:30")).size() == 1);
    CHECK(service.conflicts(1, at("2027-03-01 11:00"), at("2027-03-01 12:00")).empty()); // back to back
    CHECK(service.conflicts(1, at("2027-03-01 10:00"), at("2027-03-01 11:00"), id).empty()); // editing itself
    CHECK(service.conflicts(2, at("2027-03-01 10:00"), at("2027-03-01 11:00")).empty()); // other user
}

static void testTaskClashAndStatus() {
    JsonRepository<Task> repo(fresh("test_tasks.json"));
    TaskService service(repo);
    const int id = service.add(1, "Report", at("2027-03-01 10:00"), Priority::High);
    CHECK(service.clashes(1, at("2027-03-01 10:30")).size() == 1);
    CHECK(service.clashes(1, at("2027-03-01 11:00")).empty());
    CHECK(!service.setStatus(2, id, TaskStatus::Done));   // not the owner
    CHECK(service.setStatus(1, id, TaskStatus::Done));
    CHECK(service.clashes(1, at("2027-03-01 10:00")).empty());
}

static void testGoalProgressAndPersistence() {
    fresh("test_goals.json");
    {
        JsonRepository<Goal> repo("test_goals.json");
        GoalController controller(repo);
        const int id = controller.createGoal(1, "Read \"Clean Code\"", "a\\b, {c}", at("2027-06-01 00:00"));
        CHECK(controller.updateProgress(1, id, 100));
        bool rejected = false;
        try { controller.updateProgress(1, id, 101); } catch (const std::invalid_argument&) { rejected = true; }
        CHECK(rejected);
    }
    JsonRepository<Goal> reloaded("test_goals.json");
    const auto goals = reloaded.getByOwner(1);
    CHECK(goals.size() == 1);
    CHECK(!goals.empty() && goals[0].isCompleted());
    CHECK(!goals.empty() && goals[0].getTitle() == "Read \"Clean Code\"");
    CHECK(!goals.empty() && goals[0].getDescription() == "a\\b, {c}");
}

static void testEventReminders() {
    JsonRepository<Event> repo(fresh("test_events.json"));
    EventController controller(repo);
    const std::time_t now = std::time(nullptr);
    const std::time_t when = now + 3 * 86400;
    controller.createEvent(1, "Birthday", "", when);
    CHECK(controller.getAlerts(1, now).empty());
    CHECK(controller.getAlerts(1, when - 30 * 60).size() == 1);   // both due, one message
    CHECK(controller.getAlerts(1, when - 30 * 60).empty());       // shown only once
}

int main() {
    testLogin();
    testExpenseTotal();
    testConflictDetection();
    testTaskClashAndStatus();
    testGoalProgressAndPersistence();
    testEventReminders();
    for (const char* f : {"test_users.json", "test_appointments.json", "test_tasks.json",
                          "test_goals.json", "test_events.json"})
        std::remove(f);
    if (failures == 0) std::cout << "All tests passed.\n";
    return failures == 0 ? 0 : 1;
}
