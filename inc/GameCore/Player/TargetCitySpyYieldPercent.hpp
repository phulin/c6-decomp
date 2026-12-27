#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/YieldTypes.hpp"

namespace GameCore::Player {

struct TargetCitySpyYieldPercent {
    GameCore::YieldTypes m_eYieldType;
    int m_iPercent;
    // XP2 declaration 0x2af5550
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
