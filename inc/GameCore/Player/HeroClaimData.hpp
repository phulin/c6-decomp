#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/EraTypes.hpp"
#include "GameCore/HeroClassTypes.hpp"

namespace GameCore::Player {

class HeroClaimData {
public:
    GameCore::HeroClassTypes m_eHeroClass;
    GameCore::EraTypes m_eClaimEra;
    int m_iClaimTurn;
    GameCore::EraTypes m_eLastAppearanceEra;
    // XP2 declaration 0x269ee50
    HeroClaimData();
    // XP2 declaration 0x269df60
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
