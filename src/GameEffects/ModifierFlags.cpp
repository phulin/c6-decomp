#include "GameEffects/ModifierFlags.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x233b150
ModifierFlags::ModifierFlags()
    : Permanent(false), RunOnce(false), NewOnly(false), Repeatable(false) {}

} // namespace GameEffects
