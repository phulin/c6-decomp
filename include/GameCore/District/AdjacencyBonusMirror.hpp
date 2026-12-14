#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::District {

class AdjacencyBonusMirror {
public:
    // XP2 declaration 0x291d3f0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::YieldTypes m_eYieldToMirror;  // 0x0
    GameCore::YieldTypes m_eYieldToGrant;  // 0x4
    int m_iMirrorCount;  // 0x8
};

} // namespace GameCore::District
