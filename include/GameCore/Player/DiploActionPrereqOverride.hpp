#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class DiploActionPrereqOverride {
public:
    // XP2 declaration 0x2ab8ec0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    bool operator==(const DiploActionPrereqOverride&) const = default;
    GameCore::AI::DiplomaticActions m_eDiploAction;  // 0x0
    GameCore::CivicTypes m_eCivicType;  // 0x4
    GameCore::TechTypes m_eTechType;  // 0x8
};

} // namespace GameCore::Player
