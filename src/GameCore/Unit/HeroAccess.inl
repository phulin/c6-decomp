#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Hero.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x265ae30
inline const Hero& Instance::GetHero() const {
    return m_kHero.get();
}

// Linux XP2 RVA 0x265af30
inline bool Instance::IsHero() const {
    return m_kHero.get().IsHero();
}

// Linux XP2 RVA 0x265afc0
inline HeroClassTypes Hero::GetClass() const { return m_eClass; }

} // namespace GameCore::Unit
