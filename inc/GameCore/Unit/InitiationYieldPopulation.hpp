#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/YieldTypes.hpp"

namespace GameCore::Unit {

struct InitiationYieldPopulation {
    GameCore::YieldTypes m_eYieldType;
    int m_iPopulationAmount;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
