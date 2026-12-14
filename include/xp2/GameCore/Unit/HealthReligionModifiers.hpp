#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class HealthReligionModifiers {
public:
    // XP2 declaration 0x2c2ca60
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int m_iExtraEnemyHealReligion;  // 0x0
    int m_iExtraNeutralHealReligion;  // 0x4
    int m_iExtraFriendlyHealReligion;  // 0x8
    bool m_bCanHealAfterActionReligion;  // 0xc
};

} // namespace xp2::GameCore::Unit
