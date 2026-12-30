#include "CivTech/Libs/String/Common/String_PlatformFunctions.h"

namespace String {

std::size_t GetFormatedLength(const char* format, va_list arguments) {
    return static_cast<uint32>(Platform::vscprintf(format, arguments));
}

// Linux Civ6 VA 0x3c84eff, Windows XP2 RVA 0x9949a0
void FormatBufferV(char* buffer, std::size_t size, const char* format, va_list arguments) {
    Platform::vsnprintf(buffer, size, format, arguments);
}

} // namespace String
