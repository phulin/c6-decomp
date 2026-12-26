#pragma once

#include "GameCore/Cache/Unit/Ability.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27afa10
inline const ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0> > & Ability::GetAbilities() const {
    return m_kVariants.m_aAbilities;
}

} // namespace GameCore::Cache::Unit
