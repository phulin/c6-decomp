// Small replacements for third-party layers inside Civ6. Not decompiled.
#include <cstdarg>
#include <cstdio>
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <ctime>
#include <strings.h>

#include "Localization/String.hpp"

// SDL's Linux counter reads the monotonic clock in nanoseconds.
extern "C" std::uint64_t SDL_GetPerformanceCounter() {
    timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return static_cast<std::uint64_t>(now.tv_sec) * 1000000000 + now.tv_nsec;
}
extern "C" std::uint64_t SDL_GetPerformanceFrequency() { return 1000000000; }

namespace ASL {
// Civ6 looks up a Windows style handle. Locks only store it for debugging.
void* GetCurrentThreadHANDLE() {
    static thread_local char handle;
    return &handle;
}
} // namespace ASL

// The porting layer also logs these errors.
int wcscpy_s(wchar_t* destination, std::size_t size, const wchar_t* source) {
    if (!destination || !source) return errno = EINVAL;
    const std::size_t length = std::wcslen(source);
    if (length < size) {
        std::wmemcpy(destination, source, length + 1);
        return 0;
    }
    if (size) {
        std::wmemcpy(destination, source, size - 1);
        destination[size - 1] = 0;
    }
    return errno = ERANGE;
}

int strcpy_s(char* destination, std::size_t size, const char* source) {
    if (!destination || !source) return errno = EINVAL;
    const std::size_t length = std::strlen(source);
    if (length < size) {
        std::memcpy(destination, source, length + 1);
        return 0;
    }
    if (size) {
        std::memcpy(destination, source, size - 1);
        destination[size - 1] = 0;
    }
    return errno = EINVAL;
}

int strncpy_s(char* destination, std::size_t size, const char* source, std::size_t count) {
    if (!destination || !size || !source) return errno = EINVAL;
    const std::size_t length = strnlen(source, count);
    if (length < size) {
        std::memcpy(destination, source, length);
        destination[length] = 0;
        return 0;
    }
    destination[0] = 0;
    return errno = ERANGE;
}

int wcsncpy_s(wchar_t* destination, std::size_t size, const wchar_t* source, std::size_t count) {
    if (!destination || !size || !source) return errno = EINVAL;
    const std::size_t length = wcsnlen(source, count);
    if (length < size) {
        std::wmemcpy(destination, source, length);
        destination[length] = 0;
        return 0;
    }
    destination[0] = 0;
    return errno = ERANGE;
}

extern "C" int _stricmp(const char* left, const char* right) {
    if (!left || !right) return errno = EINVAL;
    const int order = strcasecmp(left, right);
    return (order > 0) - (order < 0);
}

namespace Platform {
// Civ6 appends each message to a file named after its channel.
void LogToFile(const wchar_t*, const char*, unsigned int) {}
} // namespace Platform

// Civ6 looks up a text's translation, plural forms and gender, then formats its
// arguments with ICU. Only the screen needs that. Here a text shows as its key.
namespace Localization {
bool String::ParseBaseString() {
    forms.clear();
    composed = SharedString();
    return true;
}
const char* String::toUTF8(unsigned int& length, int) { return base.GetString(length); }
} // namespace Localization

// Civ6 wraps the thread in a Windows style handle. The two calls that use it do nothing.
extern "C" void* GetCurrentThread_Win32() { return ASL::GetCurrentThreadHANDLE(); }
extern "C" void ASL_OnCreateThread(const char*) {}

// Civ6 makes SQLite's file names ignore case. The harness passes exact names.
struct sqlite3_vfs;
extern "C" void ASL_PatchSQLite3VFS(sqlite3_vfs*) {}

// A fixed value, so that every run is the same. Only WorldBuilder names its map with it.
struct GUID;
extern "C" int CoCreateGuid(GUID* guid) {
    std::memset(static_cast<void*>(guid), 0x11, 16);
    return 0;
}

// EASTL's formatter. Only log text uses it.
namespace EA { namespace StdC {
int Vsnprintf(char* text, std::size_t size, const char* format, va_list values) {
    return std::vsnprintf(text, size, format, values);
}
}} // namespace EA::StdC
