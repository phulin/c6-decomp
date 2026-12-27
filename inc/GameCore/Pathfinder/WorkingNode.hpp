#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Pathfinder/ListType.hpp"
#include "GameCore/Pathfinder/NodeVector.hpp"
#include "GameCore/Pathfinder/PackedCoord.hpp"
#include "GameCore/Pathfinder/WorkingNodeCacheData.hpp"
#include "Types/LinearAlloc/Default.hpp"

namespace GameCore::Pathfinder {

class WorkingNode {
public:
    GameCore::Pathfinder::WorkingNode * m_pParent;
    GameCore::Pathfinder::WorkingNode * m_pNext;
    GameCore::Pathfinder::WorkingNode * m_pPrev;
    GameCore::FixedPoint m_xTotalCost;
    GameCore::FixedPoint m_xKnownCost;
    GameCore::FixedPoint m_xExitCost;
    int m_iHeuristicCost;
    GameCore::FixedPoint m_xData1;
    int m_iData2;
    short m_iX;
    short m_iY;
    GameCore::Pathfinder::ListType m_eListType;
    GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, ::Types::LinearAlloc::Default<1, 0> > m_apChildren;
    GameCore::Pathfinder::WorkingNodeCacheData m_kCostCacheData;
    // XP2 declaration 0x2a520d0
    WorkingNode();
    // XP2 declaration 0x2a52210
    void Clear();
};

} // namespace GameCore::Pathfinder
