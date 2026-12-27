#pragma once
#include "GameEffects/Modifiers/DynamicModifierComparator.hpp"
#include "GameEffects/IModifierObject.hpp"
namespace GameEffects::Modifiers {
inline bool DynamicModifierComparator::operator()(const GameEffects::ModifierObjectReference& a,
                                           const GameEffects::ModifierObjectReference& b) const {
    if (!a || !b) return !a && b;
    return *a < *b;
}
}
