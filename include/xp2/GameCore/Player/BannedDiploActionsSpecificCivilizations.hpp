#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class BannedDiploActionsSpecificCivilizations {
public:
    // XP2 declaration 0x2ab8f20
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::AI::DiplomaticActions m_eDiploAction;  // 0x0
    GameCore::CivilizationTypes m_eCivilization;  // 0x4
};

} // namespace xp2::GameCore::Player
