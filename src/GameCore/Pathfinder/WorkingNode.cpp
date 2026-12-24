#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/Pathfinder/NodeVector.inl"
#include "FixedPointT.inl"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a520d0
WorkingNode::WorkingNode() {
    m_pParent = m_pNext = m_pPrev = nullptr;
    m_iX = m_iY = -1;
    m_xTotalCost = 0;
    m_xKnownCost = 0;
    m_xExitCost = 0;
    m_iHeuristicCost = 0;
    m_xData1 = 0;
    m_iData2 = 0;
    m_eListType = ListType::NO_CVASTARLIST;
    m_kCostCacheData.bInitialized = false;
}

// Linux XP2 RVA 0x2a52210
void WorkingNode::Clear() {
    m_pParent = m_pNext = m_pPrev = nullptr;
    m_xTotalCost = 0;
    m_xKnownCost = 0;
    m_xExitCost = 0;
    m_iHeuristicCost = 0;
    m_xData1 = 0;
    m_iData2 = 0;
    m_eListType = ListType::NO_CVASTARLIST;
    m_apChildren.clear();
    m_kCostCacheData.bInitialized = false;
}

} // namespace GameCore::Pathfinder
