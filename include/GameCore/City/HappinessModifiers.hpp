#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::City {

class HappinessModifiers {
public:
    // XP2 declaration 0x289cdc0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::HappinessTypes m_eHappinessType;  // 0x0
    GameCore::GreatPersonClassTypes m_eGreatPersonClassType;  // 0x4
    GameCore::YieldTypes m_eYieldType;  // 0x8
    int iYieldAmount;  // 0xc
    int iGreatPersonAmount;  // 0x10
};

} // namespace GameCore::City
