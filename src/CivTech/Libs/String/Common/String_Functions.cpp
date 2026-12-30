#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace String {

const uint32 Hash(const char* text) {
    if (!text) return 0;
    return Platform::strhash(text, Platform::strlen(text), false);
}

// Linux Civ6 VA 0x3c80cf3
const uint32 Hash(const char* text, size_t length) {
    if (!text && length) return 0;
    return Platform::strhash(text, length, false);
}

} // namespace String
