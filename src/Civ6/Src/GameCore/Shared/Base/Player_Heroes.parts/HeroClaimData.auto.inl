#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
namespace GameCore::Player {
inline HeroClaimData::HeroClaimData()
    : m_eHeroClass(HeroClassTypes::NO_HERO_CLASS), m_eClaimEra(EraTypes::NO_ERA),
      m_iClaimTurn(-1), m_eLastAppearanceEra(EraTypes::NO_ERA) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
