#pragma once

#include "String/Details/BasicStringHeader.hpp"

namespace String::Details {

inline BasicStringHeader::BasicStringHeader() : uiAllocSize(0), uiLength(0) {}

// Linux Civ6 VA 0x3c78930
inline const char* GetUniversalEmptyBasicString() {
    static const struct {
        BasicStringHeader header;
        char text[8];
    } empty{};
    return empty.text;
}

} // namespace String::Details
