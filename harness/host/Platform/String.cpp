#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstring>

int wcscpy_s(wchar_t* destination, std::size_t size, const wchar_t* source);
extern "C" int _vscprintf(const char* format, va_list arguments);

namespace Platform {

// Linux Civ6 VA 0x3c42640
void* memcpy(void* destination, const void* source, std::size_t bytes) { return ::memcpy(destination, source, bytes); }

// Linux Civ6 VA 0x3c437a9
int strcmp(const char* left, const char* right) { return ::strcmp(left, right); }

// Linux Civ6 VA 0x3c437e0
int wcscpy_s(wchar_t* destination, std::size_t size, const wchar_t* source) { return ::wcscpy_s(destination, size, source); }

// Linux Civ6 VA 0x3c437e5
char* strncpy(char* destination, const char* source, std::size_t count) { return ::strncpy(destination, source, count); }

// Linux Civ6 VA 0x3c4380d
char* strncat(char* destination, const char* source, std::size_t count) { return ::strncat(destination, source, count); }

// Linux Civ6 VA 0x3c438e8
int snprintf(char* destination, std::size_t size, const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    int written = -1;
    if (size) {
        const int length = ::vsnprintf(destination, size, format, arguments);
        written = length < 0 || length >= static_cast<int>(size) ? -1 : length;
    }
    va_end(arguments);
    return written;
}

// Linux Civ6 VA 0x3c43aac
int vscprintf_dargs(const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    const int length = _vscprintf(format, arguments);
    va_end(arguments);
    return length;
}

} // namespace Platform
