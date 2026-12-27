#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "au/GameCore/Pathfinder/ResultNodeText.cpp.h"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a539b0
AutoVariableString ResultNode::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iX: %i, m_iY: %i, m_iFlags: %i, m_xData1: %.2f, m_iData2: %i",
        m_iX, m_iY, m_iFlags, m_xData1.AsFloat(), m_iData2);
    return text;
}

} // namespace GameCore::Pathfinder

// Linux XP2 RVA 0x2a53910
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Pathfinder::ResultNode & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
