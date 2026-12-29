#pragma once

#include <cstring>

// Linux XP2 RVA 0x276db10
inline std::size_t hkss_stringLength(const char* text) {
    return std::strlen(text);
}
