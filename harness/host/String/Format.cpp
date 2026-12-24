#include "String/TempT.inl"

#include <cstdarg>
#include <cstddef>

namespace Platform {
int vscprintf(const char* format, va_list arguments);
int vsnprintf(char* buffer, std::size_t size, const char* format, va_list arguments);
unsigned strhash(const char* text, std::size_t length, bool ignoreCase);
} // namespace Platform

namespace String {

// Linux Civ6 VA 0x3c84df2
std::size_t GetFormatedLength(const char* format, va_list arguments) {
    return static_cast<uint32>(Platform::vscprintf(format, arguments));
}

// Linux Civ6 VA 0x3c84eff
int FormatBufferV(char* buffer, std::size_t size, const char* format, va_list arguments) {
    return Platform::vsnprintf(buffer, size, format, arguments);
}

// Linux Civ6 VA 0x3c80cf3
uint32 Hash(const char* text, std::size_t length) {
    return text || !length ? Platform::strhash(text, length, false) : 0;
}

// Emitted by String/Temp.cpp.
extern template class BasicT<Platform::StaticTempAllocator<5, 0>, ASCII>;

// Linux Civ6 VA 0x3c84bf0
Temp Format(const char* format, ...) {
    Temp result;
    va_list arguments;
    va_start(arguments, format);
    result.FormatV(format, arguments);
    va_end(arguments);
    return result;
}

} // namespace String
