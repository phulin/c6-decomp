#include <cctype>
#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>

int strcpy_s(char* destination, std::size_t size, const char* source);
int strncpy_s(char* destination, std::size_t size, const char* source, std::size_t count);
int wcscpy_s(wchar_t* destination, std::size_t size, const wchar_t* source);
int wcsncpy_s(wchar_t* destination, std::size_t size, const wchar_t* source, std::size_t count);
extern "C" int _stricmp(const char* left, const char* right);
extern "C" int _wcsicmp(const wchar_t* left, const wchar_t* right);
extern "C" int _vscprintf(const char* format, va_list arguments);

namespace Platform {

// Linux Civ6 VA 0x3c42640
void* memcpy(void* destination, const void* source, std::size_t bytes) { return ::memcpy(destination, source, bytes); }

// Linux Civ6 VA 0x3c437a9
int strcmp(const char* left, const char* right) { return ::strcmp(left, right); }

// Linux Civ6 VA 0x3c437b3
int _stricmp(const char* left, const char* right) { return ::_stricmp(left, right); }

// Linux Civ6 VA 0x3c437d6
wchar_t* wcscpy(wchar_t* destination, const wchar_t* source) { return ::wcscpy(destination, source); }

// Linux Civ6 VA 0x3c437db
int strcpy_s(char* destination, std::size_t size, const char* source) { return ::strcpy_s(destination, size, source); }

// Linux Civ6 VA 0x3c437ef
int strncpy_s(char* destination, std::size_t size, const char* source, std::size_t count) {
    return ::strncpy_s(destination, size, source, count);
}

// Linux Civ6 VA 0x3c437f4
int wcsncpy_s(wchar_t* destination, std::size_t size, const wchar_t* source, std::size_t count) {
    return ::wcsncpy_s(destination, size, source, count);
}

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

// Linux Civ6 VA 0x3c4265e
void* memmove(void* destination, const void* source, std::size_t bytes) { return ::memmove(destination, source, bytes); }

// Linux Civ6 VA 0x3c437d1
char* strcpy(char* destination, const char* source) { return ::strcpy(destination, source); }

// Linux Civ6 VA 0x3c43821
const char* strstr(const char* text, const char* pattern) { return ::strstr(text, pattern); }

// Linux Civ6 VA 0x3c4384e
const wchar_t* wcsrchr(const wchar_t* text, wchar_t character) { return ::wcsrchr(text, character); }

// Linux Civ6 VA 0x3c43aa7
int vscprintf(const char* format, va_list arguments) { return _vscprintf(format, arguments); }

// Linux Civ6 VA 0x3c43995
int vsnprintf(char* destination, std::size_t size, const char* format, va_list arguments) {
    if (!size) return -1;
    const int length = ::vsnprintf(destination, size, format, arguments);
    return length < 0 || length >= static_cast<int>(size) ? -1 : length;
}

// Linux Civ6 VA 0x3c43b36
long strtol(const char* text, char** end, int base) { return ::strtol(text, end, base); }

// Linux Civ6 VA 0x3c43b72
double strtod(const char* text, char** end) { return ::strtod(text, end); }

// Linux Civ6 VA 0x3c4266d
int memcmp(const void* left, const void* right, std::size_t bytes) { return ::memcmp(left, right, bytes); }

// Linux Civ6 VA 0x3c437b8
int _wcsicmp(const wchar_t* left, const wchar_t* right) { return ::_wcsicmp(left, right); }

namespace Details {

// Linux Civ6 VA 0x3c3d974
template<class Character>
std::size_t impl_strlen(const Character* text) {
    std::size_t length = 0;
    while (*text++) ++length;
    return length;
}

template std::size_t impl_strlen(const char16_t*);

} // namespace Details

// Linux Civ6 VA 0x3c426d9
unsigned strhash(const char* text, std::size_t length, bool ignoreCase) {
    unsigned hash = 0x811c9dc5u;
    for (std::size_t i = 0; i < length; ++i) {
        char character = text[i];
        if (ignoreCase && character >= 'A' && character <= 'Z') character = _tolower(character);
        hash ^= character;
        hash *= 0x1000193u;
    }
    return hash;
}

} // namespace Platform
