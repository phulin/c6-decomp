// Small replacements for third-party layers inside Civ6. Not decompiled.
#include <cerrno>
#include <cstdint>
#include <cwchar>
#include <ctime>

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

namespace Platform {
// Civ6 appends each message to a file named after its channel.
void LogToFile(const wchar_t*, const char*, unsigned int) {}
} // namespace Platform
