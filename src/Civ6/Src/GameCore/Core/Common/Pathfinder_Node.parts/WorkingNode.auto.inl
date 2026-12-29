#pragma once
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
namespace GameCore::Pathfinder {
inline WorkingNode::WorkingNode() {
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
}
namespace GameCore::Pathfinder {
inline void WorkingNode::Clear() {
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
}
