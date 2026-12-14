#pragma once

#include <EASTL/string.h>

// XP2 derives from eastl::string. Use the imported EASTL release's storage
// and allocator, without relying on the old library's object layout.
class AutoVariableString : public eastl::string {
public:
    // Linux XP2 RVA 0x1fcc9b0
    AutoVariableString() = default;
    // Linux XP2 RVA 0x1fe2b40
    AutoVariableString(const char* text) : eastl::string(text) {}
    // Linux XP2 RVA 0x1fe8dc0
    AutoVariableString(const AutoVariableString&) = default;
    // Linux XP2 RVA 0x1fe8ae0
    AutoVariableString& operator=(const AutoVariableString&) = default;
};
