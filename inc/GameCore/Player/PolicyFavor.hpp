#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/PolicyTypes.hpp"

namespace GameCore::Player {

class PolicyFavor {
public:
    GameCore::PolicyTypes m_ePolicy;
    int m_iFavorPerTurn;
    // XP2 declaration 0x2a81880
    PolicyFavor();
    // XP2 declaration 0x2a81d00
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
