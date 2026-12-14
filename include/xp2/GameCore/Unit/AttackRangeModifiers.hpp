#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class AttackRangeModifiers {
public:
    // XP2 declaration 0x2c2cbc0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int m_iAttackRange;  // 0x0
};

} // namespace xp2::GameCore::Unit
