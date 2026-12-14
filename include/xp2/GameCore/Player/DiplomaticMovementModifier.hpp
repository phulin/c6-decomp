#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class DiplomaticMovementModifier {
public:
    // XP2 declaration 0x2ab8e00
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::DiplomaticYieldSources m_eSource;  // 0x0
    int m_iTurnsActive;  // 0x4
    int m_iExtraMoves;  // 0x8
};

} // namespace xp2::GameCore::Player
