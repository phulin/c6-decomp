#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit {

struct EspionageBonus {
    GameCore::UnitOperationTypes m_eOperationType;
    bool m_bOffensive;
    int m_iAmount;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
