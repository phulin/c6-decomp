#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit {

struct EspionageTimeReduction {
    GameCore::UnitOperationTypes m_eOperationType;
    int m_iReductionPercent;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
