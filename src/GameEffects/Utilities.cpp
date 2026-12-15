#include "GameEffects/Utilities.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x233d560
std::string StringOrEmpty(const char* value) { return value ? value : ""; }

// Linux XP2 RVA 0x244c060
void MakeHash(unsigned long&) {}

} // namespace GameEffects
