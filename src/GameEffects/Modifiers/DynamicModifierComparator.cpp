#include "GameEffects/Modifiers/DynamicModifierComparator.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "au/GameEffects/Modifiers/DynamicModifierComparator.cpp.h"

namespace GameEffects::Modifiers {

// Linux XP2 RVA 0x2331890
bool DynamicModifierComparator::operator()(const GameEffects::ModifierObjectReference& a,
                                           const GameEffects::ModifierObjectReference& b) const {
    if (!a || !b) return !a && b;
    return *a < *b;
}

} // namespace GameEffects::Modifiers
