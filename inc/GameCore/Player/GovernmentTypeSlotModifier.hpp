#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/GovernmentSlotTypes.hpp"
#include "GameCore/GovernmentTypes.hpp"

namespace GameCore::Player {

class GovernmentTypeSlotModifier {
public:
    GameCore::GovernmentTypes m_eGovernmentType;
    GameCore::GovernmentSlotTypes m_eSlotType;
    int m_iDelta;
    // XP2 declaration 0x2a81a60
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
