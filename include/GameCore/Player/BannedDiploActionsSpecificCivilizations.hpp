#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class BannedDiploActionsSpecificCivilizations {
public:
    // XP2 declaration 0x2ab8f20
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::AI::DiplomaticActions m_eDiploAction;  // 0x0
    GameCore::CivilizationTypes m_eCivilization;  // 0x4
};

} // namespace GameCore::Player
