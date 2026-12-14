#include "Session.h"

int Session::currentUserId = -1;

void Session::login(int userId) { currentUserId = userId; }
void Session::logout() { currentUserId = -1; }
int Session::getUserId() { return currentUserId; }
bool Session::isLoggedIn() { return currentUserId != -1; }
