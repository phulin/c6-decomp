#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class DiploActionPrereqOverride {
public:
    // XP2 declaration 0x2ab8ec0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::AI::DiplomaticActions m_eDiploAction;  // 0x0
    GameCore::CivicTypes m_eCivicType;  // 0x4
    GameCore::TechTypes m_eTechType;  // 0x8
};

} // namespace xp2::GameCore::Player
