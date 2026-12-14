#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Pathfinder {

class WorkingNode {
public:
    // XP2 declaration 0x2a545d0
    ~WorkingNode();
private:
    GameCore::Pathfinder::WorkingNode * m_pParent;  // 0x0
    GameCore::Pathfinder::WorkingNode * m_pNext;  // 0x8
    GameCore::Pathfinder::WorkingNode * m_pPrev;  // 0x10
    GameCore::FixedPoint m_xTotalCost;  // 0x18
    GameCore::FixedPoint m_xKnownCost;  // 0x1c
    GameCore::FixedPoint m_xExitCost;  // 0x20
    int m_iHeuristicCost;  // 0x24
    GameCore::FixedPoint m_xData1;  // 0x28
    int m_iData2;  // 0x2c
    short m_iX;  // 0x30
    short m_iY;  // 0x32
    GameCore::Pathfinder::ListType m_eListType;  // 0x34
    xp2::Type<"GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >"> m_apChildren;  // 0x38
    GameCore::Pathfinder::WorkingNodeCacheData m_kCostCacheData;  // 0x50
};

} // namespace xp2::GameCore::Pathfinder
