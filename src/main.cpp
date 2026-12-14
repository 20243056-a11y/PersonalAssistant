#include "core/Session.h"
#include "user/UserRepository.h"
#include "user/UserController.h"
#include "user/UserView.h"

int main() {
    UserRepository userRepo("data/users.json");
    UserController userController(userRepo);
    UserView view;

    bool running = true;
    while (running) {
        view.showStartMenu();
        int choice = view.askChoice();
        if (choice == 1) {
            userController.registerUser();
        } else if (choice == 2) {
            if (userController.login()) {
                userController.run();
                userController.logout();
            }
        } else if (choice == 0) {
            running = false;
        } else {
            view.showMessage("Invalid choice.");
        }
    }
    return 0;
}
