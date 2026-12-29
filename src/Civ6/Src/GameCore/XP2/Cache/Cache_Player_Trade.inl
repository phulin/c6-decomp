#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#ifndef _MSC_VER
namespace GameCore::Cache::Player {
inline int Trade::GetNumOutgoingRoutes() const {
    return m_Variants.m_iNumOutgoingRoutes;
}
}
namespace GameCore::Cache::Player {
inline int Trade::GetOutgoingRouteCapacity() const {
    return m_Variants.m_iOutgoingRouteCapacity;
}
}
#endif
namespace GameCore::Cache::Player {
inline GameCore::FixedPoint Trade::GetInternationalYieldModifier(GameCore::YieldTypes eYield) const {
    const auto index = static_cast<unsigned int>(eYield);
    const auto& modifiers = m_Variants.m_axInternationalYieldMultipliers;
    return index < modifiers.size() ? modifiers[index] : FixedPointT<8>{1};
}
}
