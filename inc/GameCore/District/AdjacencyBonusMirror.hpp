#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/YieldTypes.hpp"

namespace GameCore::District {

class AdjacencyBonusMirror {
public:
    GameCore::YieldTypes m_eYieldToMirror;
    GameCore::YieldTypes m_eYieldToGrant;
    int m_iMirrorCount;
    // XP2 declaration 0x291d3f0
    AutoVariableString toString() const;
};

} // namespace GameCore::District
