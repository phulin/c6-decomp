#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Types/Types_ptr64.h"
#include "au/String/Functions.cpp.h"

namespace Platform { int strcmp(const char*, const char*); }

namespace String {

// Linux XP2 RVA 0x20f2e80
static bool Equals(const char* left, const char* right) { return Platform::strcmp(left, right) == 0; }

// Linux XP2 RVA 0x20f3400
const bool operator==(const Base<ASCII>::CharType* szLhs, const Base<ASCII>& sRhs) {
    // The string's only member is this pointer.
    return szLhs && Equals(szLhs, reinterpret_cast<const Types::ptr64<const char>&>(sRhs));
}

} // namespace String
