#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
namespace GameCore::Player {
inline HeroClaimData::HeroClaimData()
    : m_eHeroClass(HeroClassTypes::NO_HERO_CLASS), m_eClaimEra(EraTypes::NO_ERA),
      m_iClaimTurn(-1), m_eLastAppearanceEra(EraTypes::NO_ERA) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString HeroClaimData::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eHeroClass = %i, m_eClaimEra = %i, m_iClaimTurn = %i",
        m_eHeroClass, m_eClaimEra, m_iClaimTurn);
    return text;
}
}
