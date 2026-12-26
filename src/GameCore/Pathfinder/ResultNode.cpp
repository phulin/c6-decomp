#include "FixedPointT.inl"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Lua/Args/Handle.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/PlotCoordXY.inl"

// Linux XP2 RVA 0x27b3af0
int GameCore::Pathfinder::ResultNode::GetTurns() const {
    return m_iData2;
}

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x294ac10
bool ResultNode::GetFlag(int eFlag) const {
    return (m_iFlags & eFlag) != 0;
}

// Linux XP2 RVA 0x294af90
void ResultNode::SetFlag(int eFlag) {
    m_iFlags |= eFlag;
}

// Linux XP2 RVA 0x26b17d0
ResultNode::ResultNode() { Clear(); }

// Linux XP2 RVA 0x26b17f0
void ResultNode::Clear() {
    m_iX = m_iY = -1;
    m_xData1 = 0;
    m_iData2 = m_iFlags = 0;
}

// Linux XP2 RVA 0x2a52740
ResultNode &ResultNode::operator=(const WorkingNode &rhs) {
    m_iX = rhs.m_iX;
    m_iY = rhs.m_iY;
    m_xData1 = rhs.m_xData1;
    m_iData2 = rhs.m_iData2;
    m_iFlags = 0;
    return *this;
}

} // namespace GameCore::Pathfinder

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x26b1010
GameCore::PlotCoord ResultNode::GetLocation() const {
    return {m_iX, m_iY};
}

} // namespace GameCore::Pathfinder
