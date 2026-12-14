#pragma once

class Session {
    static int currentUserId;
public:
    static void login(int userId);
    static void logout();
    static int getUserId();
    static bool isLoggedIn();
};
