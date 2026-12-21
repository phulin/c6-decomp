#include "AutoVariableString.hpp"

// Linux XP2 RVA 0x1fcc9b0
AutoVariableString::AutoVariableString() = default;

// Linux XP2 RVA 0x1fe2b40
AutoVariableString::AutoVariableString(const char* s) : eastl::string(s) {}

// Linux XP2 RVA 0x1fe8dc0
AutoVariableString::AutoVariableString(const AutoVariableString&) = default;
