#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/YieldTypes.hpp"

namespace GameCore::District {

class AppealYieldChange {
public:
    GameCore::YieldTypes m_eYield;
    int m_iRequiredAppeal;
    int m_iYieldChange;
    // XP2 declaration 0x291d450
    AutoVariableString toString() const;
};

} // namespace GameCore::District
