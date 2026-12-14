#pragma once

#include <string>

namespace GameEffects {
// Linux XP2 RVA 0x233d560
inline std::string StringOrEmpty(const char* value) { return value ? value : ""; }

// Linux XP2 RVA 0x244c060
inline void MakeHash(unsigned long&) {}
}  // namespace GameEffects
