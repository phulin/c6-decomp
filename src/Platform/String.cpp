#include "Platform/String.hpp"

#include <cctype>
#include <cstdarg>
#include <cstdio>

// Linux Civ6 VA 0x3c43867
int Platform::sprintf(char* destination, const char* format, ...) {
    std::va_list args;
    va_start(args, format);
    const int length = std::vsprintf(destination, format, args);
    va_end(args);
    return length;
}

// Linux Civ6 VA 0x2d754f7

// Linux Civ6 VA 0x3c437c7
int Platform::_strnicmp(const char* left, const char* right, std::size_t count) {
    return ::_strnicmp(left, right, static_cast<int>(count));
}
