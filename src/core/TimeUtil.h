#pragma once
#include <cstdio>
#include <ctime>
#include <string>

namespace TimeUtil {

// Parses "YYYY-MM-DD HH:MM" (withTime) or "YYYY-MM-DD" as local time.
inline bool parse(const std::string& s, bool withTime, std::time_t& out) {
    const std::string shape = withTime ? "dddd-dd-dd dd:dd" : "dddd-dd-dd";
    if (s.size() != shape.size()) return false;
    for (size_t i = 0; i < s.size(); ++i) {
        if (shape[i] == 'd') { if (s[i] < '0' || s[i] > '9') return false; }
        else if (s[i] != shape[i]) return false;
    }
    int y = 0, mo = 0, d = 0, h = 0, mi = 0;
    std::sscanf(s.c_str(), "%d-%d-%d %d:%d", &y, &mo, &d, &h, &mi);
    if (y < 1971 || mo < 1 || mo > 12 || d < 1 || d > 31 || h > 23 || mi > 59) return false;

    std::tm tm{};
    tm.tm_year = y - 1900; tm.tm_mon = mo - 1; tm.tm_mday = d;
    tm.tm_hour = h; tm.tm_min = mi; tm.tm_isdst = -1;
    const std::time_t t = std::mktime(&tm);
    if (t == -1 || tm.tm_mday != d || tm.tm_mon != mo - 1) return false; // e.g. Feb 30
    out = t;
    return true;
}

inline std::string format(std::time_t t, const char* pattern = "%Y-%m-%d %H:%M") {
    char buffer[32] = "";
    if (const std::tm* tm = std::localtime(&t))
        std::strftime(buffer, sizeof buffer, pattern, tm);
    return buffer;
}

}
