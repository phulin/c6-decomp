#include "CivTech/Libs/String/Common/String_Basic.h"

namespace String {

// Linux Civ6 VA 0x3c80cf3; passes signed bytes to Platform::strhash (0x3c426d9)
const uint32 Hash(const char* text, size_t length) {
    if (!text && length) return 0;
    uint32 hash = 0x811c9dc5u;
    for (size_t i = 0; i < length; ++i)
        hash = (hash ^ static_cast<signed char>(text[i])) * 0x1000193u;
    return hash;
}

} // namespace String
