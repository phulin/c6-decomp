#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.parts/NodeVector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"

#include <cassert>

using namespace GameCore::Pathfinder;

int main() {
    PackedCoord packed(0x1ab, 0x2cd);
    const auto point = packed.GetCoord();
    assert(point.x == 0xab && point.y == 0xcd);

    WorkingNode node;
    assert(node.m_iX == -1 && node.m_iY == -1);
    assert(node.m_eListType == ListType::NO_CVASTARLIST);
    assert(node.m_apChildren.size() == 0 && !node.m_kCostCacheData.bInitialized);

    // Cross both the six-child inline limit and the first heap allocation.
    for (unsigned i = 0; i != 16; ++i) {
        const auto count = node.m_apChildren.push_back(PackedCoord(i, i + 20));
        assert(count == i + 1);
    }
    for (unsigned i = 0; i != 16; ++i) {
        assert(node.m_apChildren[i].GetX() == i);
        assert(node.m_apChildren[i].GetY() == i + 20);
    }

    node.m_iX = 7;
    node.m_iY = 8;
    node.m_pParent = node.m_pNext = node.m_pPrev = &node;
    node.m_xExitCost = 9;
    node.m_eListType = ListType::CVASTARLIST_OPEN;
    node.m_kCostCacheData.bInitialized = true;
    node.Clear();
    assert(node.m_iX == 7 && node.m_iY == 8);
    assert(!node.m_pParent && !node.m_pNext && !node.m_pPrev);
    assert(node.m_xExitCost.IsZero() && node.m_eListType == ListType::NO_CVASTARLIST);
    assert(!node.m_kCostCacheData.bInitialized && node.m_apChildren.size() == 0);
    node.m_apChildren.push_back(PackedCoord(12, 40));
    assert(node.m_apChildren[0].GetY() == 40);
}
