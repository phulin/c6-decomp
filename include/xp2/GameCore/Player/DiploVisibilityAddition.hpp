#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class DiploVisibilityAddition {
public:
    // XP2 declaration 0x2ab8c60
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int m_iAmount;  // 0x0
    GameCore::DiplomaticVisibilitySources m_eSource;  // 0x4
    GameCore::DiplomaticSourceTypes m_eSourceType;  // 0x8
};

} // namespace xp2::GameCore::Player
