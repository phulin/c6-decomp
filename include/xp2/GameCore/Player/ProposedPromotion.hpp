#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class ProposedPromotion {
public:
    // XP2 declaration 0x2ba8730
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::UnitPromotionTypes m_ePromotion;  // 0x0
    GameCore::IDType m_iUnitID;  // 0x4
};

} // namespace xp2::GameCore::Player
