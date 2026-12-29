#pragma once
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
inline int GameCore::Pathfinder::ResultNode::GetTurns() const {
    return m_iData2;
}
namespace GameCore::Pathfinder {
inline bool ResultNode::GetFlag(int eFlag) const {
    return (m_iFlags & eFlag) != 0;
}
}
namespace GameCore::Pathfinder {
inline void ResultNode::SetFlag(int eFlag) {
    m_iFlags |= eFlag;
}
}
namespace GameCore::Pathfinder {
inline ResultNode::ResultNode() { Clear(); }
}
namespace GameCore::Pathfinder {
inline ResultNode &ResultNode::operator=(const WorkingNode &rhs) {
    m_iX = rhs.m_iX;
    m_iY = rhs.m_iY;
    m_xData1 = rhs.m_xData1;
    m_iData2 = rhs.m_iData2;
    m_iFlags = 0;
    return *this;
}
}
namespace GameCore::Pathfinder {
inline GameCore::PlotCoord ResultNode::GetLocation() const {
    return {m_iX, m_iY};
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Pathfinder {
inline void ResultNode::Clear() {
    m_iX = m_iY = -1;
    m_xData1 = 0;
    m_iData2 = m_iFlags = 0;
}
}
namespace GameCore::Pathfinder {
inline AutoVariableString ResultNode::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_iX: %i, m_iY: %i, m_iFlags: %i, m_xData1: %.2f, m_iData2: %i",
        m_iX, m_iY, m_iFlags, m_xData1.AsFloat(), m_iData2);
    return text;
}
}
