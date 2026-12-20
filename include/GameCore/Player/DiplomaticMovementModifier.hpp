#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class DiplomaticMovementModifier {
public:
    // XP2 declaration 0x2ab8e00
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    bool operator==(const DiplomaticMovementModifier&) const = default;
    GameCore::DiplomaticYieldSources m_eSource;  // 0x0
    int m_iTurnsActive;  // 0x4
    int m_iExtraMoves;  // 0x8
};

} // namespace GameCore::Player
