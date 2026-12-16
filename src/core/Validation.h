#pragma once
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string>

namespace Validation {
inline void requireTitle(const std::string& title) {
    if (std::all_of(title.begin(), title.end(),
                    [](unsigned char c) { return std::isspace(c); }))
        throw std::invalid_argument("Title must not be empty");
}
}
