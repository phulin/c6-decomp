#include "AutoVariableString.hpp"
#include "GameCore/District/AdjacencyBonusMirror.hpp"
#include "au/GameCore/District/AdjacencyBonusMirror.cpp.h"

namespace GameCore::District {

// Linux XP2 RVA 0x291d3f0
AutoVariableString AdjacencyBonusMirror::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYieldToMirror=%i, m_eYieldToGrant=%i, m_iMirrorCount=%i",
        m_eYieldToMirror, m_eYieldToGrant, m_iMirrorCount);
    return text;
}

} // namespace GameCore::District

// Linux XP2 RVA 0x2920b00
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::District::AdjacencyBonusMirror & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
