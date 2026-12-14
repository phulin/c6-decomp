#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class SightModifiers {
public:
    // XP2 declaration 0x2c2cb60
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int m_iSightRange;  // 0x0
    GameCore::HiddenVisibilityTypes m_eCanSeeHiddenType;  // 0x4
};

} // namespace xp2::GameCore::Unit
