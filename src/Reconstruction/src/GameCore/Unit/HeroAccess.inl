#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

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
