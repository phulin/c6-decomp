#include "CivTech/Libs/String/Common/String_PlatformFunctions.h"

namespace String {

std::size_t GetFormatedLength(const char* format, va_list arguments) {
    return static_cast<uint32>(Platform::vscprintf(format, arguments));
}

} // namespace String
