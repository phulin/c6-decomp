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
