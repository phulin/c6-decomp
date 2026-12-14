#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::District {

class AdjacencyBonusMirror {
public:
    // XP2 declaration 0x291d3f0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::YieldTypes m_eYieldToMirror;  // 0x0
    GameCore::YieldTypes m_eYieldToGrant;  // 0x4
    int m_iMirrorCount;  // 0x8
};

} // namespace xp2::GameCore::District
