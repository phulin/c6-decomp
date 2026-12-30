#include "CivTech/Libs/Platform/Common/Platform_String.h"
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

#ifndef _WIN32
// Linux Civ6 VA 0x2d754f7
extern "C" int _strnicmp(const char*, const char*, int);
#endif

// Linux Civ6 VA 0x3c437c7
int Platform::_strnicmp(const char* left, const char* right, std::size_t count) {
    return ::_strnicmp(left, right, static_cast<int>(count));
}

#ifdef _MSC_VER
#include <cstring>
#include <cstdlib>
#include <cwchar>

namespace Platform {

int strcmp(const char* a, const char* b) { return std::strcmp(a, b); }

int strcpy_s(char* dest, std::size_t size, const char* source) { return ::strcpy_s(dest, size, source); }

char* strcpy(char* dest, const char* source) { return std::strcpy(dest, source); }

int _stricmp(const char* a, const char* b) { return ::_stricmp(a, b); }

int stricmp(const char* a, const char* b) { return ::_stricmp(a, b); }

int strnicmp(const char* a, const char* b, std::size_t n) { return ::_strnicmp(a, b, n); }
char* strncat(char* dest, const char* source, std::size_t n) { return std::strncat(dest, source, n); }
int strncmp(const char* a, const char* b, std::size_t n) { return std::strncmp(a, b, n); }
char* strncpy(char* dest, const char* source, std::size_t n) { return std::strncpy(dest, source, n); }
int strncpy_s(char* dest, std::size_t size, const char* source, std::size_t n) {
    return ::strncpy_s(dest, size, source, n);
}
const char* strstr(const char* text, const char* pattern) { return std::strstr(text, pattern); }
double strtod(const char* text, char** end) { return std::strtod(text, end); }
long strtol(const char* text, char** end, int base) { return std::strtol(text, end, base); }
int wcscmp(const wchar_t* a, const wchar_t* b) { return std::wcscmp(a, b); }
int _wcsicmp(const wchar_t* a, const wchar_t* b) { return ::_wcsicmp(a, b); }
int wcscpy_s(wchar_t* dest, std::size_t size, const wchar_t* source) {
    return ::wcscpy_s(dest, size, source);
}

int vscprintf(const char* format, std::va_list args) {
    return ::_vscprintf(format, args);
}

int vscprintf_dargs(const char* format, ...) {
    std::va_list args;
    va_start(args, format);
    const int length = Platform::vscprintf(format, args);
    va_end(args);
    return length;
}

int vsnprintf(char* dest, std::size_t size, const char* format, std::va_list args) {
    if (!size) return -1;
    const int length = std::vsnprintf(dest, size, format, args);
    return length < 0 || length >= static_cast<int>(size) ? -1 : length;
}

int snprintf(char* dest, std::size_t size, const char* format, ...) {
    std::va_list args;
    va_start(args, format);
    const int length = Platform::vsnprintf(dest, size, format, args);
    va_end(args);
    return length;
}

} // namespace Platform

#include <cerrno>

namespace Platform::Details {

template<class T>
std::size_t impl_strlen(const T* s) {
    std::size_t length = 0;
    while (*s) {
        ++length;
        ++s;
    }
    return length;
}

template<class T>
int impl_strcmp(const T* a, const T* b) {
    do {
        if (*a != *b) return *a > *b ? 1 : -1;
        ++a;
    } while (*b++);
    return 0;
}

template<class T>
T* impl_strcpy(T* dest, const T* source) {
    std::size_t count = impl_strlen(source) + 1;
    if (source < dest && dest < source + count) {
        T* out = dest + count;
        source += count;
        while (count--) *--out = *--source;
    } else {
        T* out = dest;
        while (count--) *out++ = *source++;
    }
    return dest;
}

template<class T>
int impl_strcpy_s(T* dest, std::size_t size, const T* source) {
    if (!dest || !source || !size) return errno = EINVAL;
    T* out = dest;
    while (*source && --size) *out++ = *source++;
    if (!size) {
        *dest = 0;
        return errno = ERANGE;
    }
    *out = 0;
    return 0;
}

template<class T>
int impl_strncpy_s(T* dest, std::size_t size, const T* source, std::size_t count) {
    if (!count) {
        if (!dest && !size) return 0;
        if (!dest || !size) return errno = EINVAL;
        *dest = 0;
        return 0;
    }
    if (!dest || !source || !size) return errno = EINVAL;
    T* out = dest;
    int result = 0;
    if (count == _TRUNCATE) {
        while (*source && --size) *out++ = *source++;
        if (!size) result = STRUNCATE;
    } else {
        while (*source && count-- && --size) *out++ = *source++;
        if (!size) {
            *dest = 0;
            return errno = ERANGE;
        }
    }
    *out = 0;
    return result;
}

template<class T>
const T* impl_strrchr(const T* s, T value) {
    const T* last = nullptr;
    while (*s) {
        if (*s == value) last = s;
        ++s;
    }
    return last;
}

template std::size_t impl_strlen(const char16_t*);
template int impl_strcmp(const char16_t*, const char16_t*);
template char16_t* impl_strcpy(char16_t*, const char16_t*);
template int impl_strcpy_s(char16_t*, std::size_t, const char16_t*);
template int impl_strncpy_s(char16_t*, std::size_t, const char16_t*, std::size_t);
template const char16_t* impl_strrchr(const char16_t*, char16_t);

} // namespace Platform::Details
#endif

#ifdef _MSC_VER
// The Windows EASTL formatting hook delegates to Platform at XP2 0x9949a0.
namespace EA::StdC {
int Vsnprintf(char* __restrict dest, std::size_t size,
              const char* __restrict format, std::va_list args) {
    return Platform::vsnprintf(dest, size, format, args);
}
} // namespace EA::StdC
#endif
