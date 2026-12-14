#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::District {

class AppealYieldChange {
public:
    // XP2 declaration 0x291d450
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::YieldTypes m_eYield;  // 0x0
    int m_iRequiredAppeal;  // 0x4
    int m_iYieldChange;  // 0x8
};

} // namespace GameCore::District
