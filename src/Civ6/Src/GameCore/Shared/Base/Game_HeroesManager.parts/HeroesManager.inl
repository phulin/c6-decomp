#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x269edc0
inline bool HeroesManager::IsHeroClassValid(const HeroClassTypes eHeroClassType) const {
    bool bIsHeroClassValid = false;
    if (eHeroClassType != HeroClassTypes(-1))
        bIsHeroClassValid = m_abValidHeroClasses.get()[static_cast<uint>(eHeroClassType)];
    return bIsHeroClassValid;
}

} // namespace GameCore::Game
