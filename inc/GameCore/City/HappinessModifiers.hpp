#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/HappinessTypes.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::City {

struct HappinessModifiers {
    GameCore::HappinessTypes m_eHappinessType;
    GameCore::GreatPersonClassTypes m_eGreatPersonClassType;
    GameCore::YieldTypes m_eYieldType;
    int iYieldAmount;
    int iGreatPersonAmount;
    // XP2 declaration 0x289cdc0
    AutoVariableString toString() const;
};

} // namespace GameCore::City
