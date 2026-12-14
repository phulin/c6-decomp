#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class DiplomaticYieldModifier {
public:
    // XP2 declaration 0x2ab8da0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::DiplomaticYieldSources m_eSource;  // 0x0
    int m_iTurnsActive;  // 0x4
    GameCore::YieldTypes m_eYieldType;  // 0x8
    int m_iYieldModifier;  // 0xc
    bool m_bStackWithOtherDiploYieldModifiers;  // 0x10
};

} // namespace GameCore::Player
