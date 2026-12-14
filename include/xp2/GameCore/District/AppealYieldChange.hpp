#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::District {

class AppealYieldChange {
public:
    // XP2 declaration 0x291d450
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::YieldTypes m_eYield;  // 0x0
    int m_iRequiredAppeal;  // 0x4
    int m_iYieldChange;  // 0x8
};

} // namespace xp2::GameCore::District
