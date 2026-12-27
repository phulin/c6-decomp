#pragma once
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/PlotCoord.hpp"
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
