#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class HeroClaimData {
public:
    // XP2 declaration 0x269df60
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::HeroClassTypes m_eHeroClass;  // 0x0
    GameCore::EraTypes m_eClaimEra;  // 0x4
    int m_iClaimTurn;  // 0x8
    GameCore::EraTypes m_eLastAppearanceEra;  // 0xc
};

} // namespace xp2::GameCore::Player
