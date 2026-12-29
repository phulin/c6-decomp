#pragma once
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
namespace GameEffects::Modifiers {
inline bool DynamicModifierComparator::operator()(const GameEffects::ModifierObjectReference& a,
                                           const GameEffects::ModifierObjectReference& b) const {
    if (!a || !b) return !a && b;
    return *a < *b;
}
}
