#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class DiploVisibilityAddition {
public:
    // XP2 declaration 0x2ab8c60
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    bool operator==(const DiploVisibilityAddition&) const = default;
    int m_iAmount;  // 0x0
    GameCore::DiplomaticVisibilitySources m_eSource;  // 0x4
    GameCore::DiplomaticSourceTypes m_eSourceType;  // 0x8
};

} // namespace GameCore::Player
