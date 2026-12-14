#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class DiplomaticModifierTracker {
public:
    // XP2 declaration 0x2ac9cd0
    ~DiplomaticModifierTracker();
    // XP2 declaration 0x2adae60
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    bool m_isActive;  // 0x0
    GameCore::FixedPoint m_currentValue;  // 0x4
    int m_accumulationTurnCount;  // 0x8
    String::Basic m_modifierName;  // 0x10
    GameCore::DiplomaticVisibilityTypes m_visibility;  // 0x18
    GameCore::FixedPoint m_initialValue;  // 0x1c
    GameCore::FixedPoint m_maxValue;  // 0x20
    GameCore::FixedPoint m_increment;  // 0x24
    int m_incrementTurns;  // 0x28
    GameCore::FixedPoint m_reduction;  // 0x2c
    int m_cooldownTurns;  // 0x30
};

} // namespace xp2::GameCore::Player
