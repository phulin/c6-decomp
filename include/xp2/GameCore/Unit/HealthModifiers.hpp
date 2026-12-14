#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class HealthModifiers {
public:
    // XP2 declaration 0x2c2ca00
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int m_iExtraEnemyHeal;  // 0x0
    int m_iExtraNeutralHeal;  // 0x4
    int m_iExtraFriendlyHeal;  // 0x8
    bool m_bCanHealAfterAction;  // 0xc
};

} // namespace xp2::GameCore::Unit
