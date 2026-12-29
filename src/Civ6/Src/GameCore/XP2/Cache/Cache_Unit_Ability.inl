#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27afa10
inline const ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0> > & Ability::GetAbilities() const {
    return m_kVariants.m_aAbilities;
}

} // namespace GameCore::Cache::Unit
