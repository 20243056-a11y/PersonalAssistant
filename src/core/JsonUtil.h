#pragma once
#include <string>

// Small helpers for the one-object-per-line JSON files used by the project.
namespace JsonUtil {

inline std::string escape(const std::string& s) {
    std::string out;
    for (char c : s) {
        if (c == '"' || c == '\\') { out += '\\'; out += c; }
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else out += c;
    }
    return out;
}

inline std::string field(const std::string& key, const std::string& value) {
    return "\"" + key + "\":\"" + escape(value) + "\"";
}

inline std::string field(const std::string& key, long long value) {
    return "\"" + key + "\":" + std::to_string(value);
}

// Returns the (unescaped) value of a key, or "" when the key is missing.
inline std::string read(const std::string& line, const std::string& key) {
    const std::string pattern = "\"" + key + "\":";
    size_t pos = line.find(pattern);
    if (pos == std::string::npos) return "";
    pos += pattern.size();
    if (pos >= line.size()) return "";
    if (line[pos] != '"')
        return line.substr(pos, line.find_first_of(",}", pos) - pos);

    std::string out;
    for (++pos; pos < line.size() && line[pos] != '"'; ++pos) {
        char c = line[pos];
        if (c == '\\' && pos + 1 < line.size()) {
            c = line[++pos];
            if (c == 'n') c = '\n';
            else if (c == 'r') c = '\r';
            else if (c == 't') c = '\t';
        }
        out += c;
    }
    return out;
}

}
