#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/GreatWorkObjectTypes.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::City {

struct GreatWorkYieldModifier {
    GameCore::GreatWorkObjectTypes m_eGreatWorkObject;
    GameCore::YieldTypes m_eYield;
    int m_iYieldChange;
    int m_iScalingFactor;
    AutoVariableString toString() const;
};

} // namespace GameCore::City
