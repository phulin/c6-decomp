#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class ProposedPromotion {
public:
    // XP2 declaration 0x2ba8730
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::UnitPromotionTypes m_ePromotion;  // 0x0
    GameCore::IDType m_iUnitID;  // 0x4
};

} // namespace GameCore::Player
