#pragma once
#include "GameCore/Cache/Player/Trade.hpp"
#include "GameCore/Player/Trade.hpp"
#include "FixedPointT.inl"
inline void GameCore::Cache::Player::Trade::Uninitialize() {
}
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
namespace GameCore::Cache::Player {
inline GameCore::FixedPoint Trade::GetInternationalYieldModifier(GameCore::YieldTypes eYield) const {
    const auto index = static_cast<unsigned int>(eYield);
    const auto& modifiers = m_Variants.m_axInternationalYieldMultipliers;
    return index < modifiers.size() ? modifiers[index] : FixedPointT<8>{1};
}
}
namespace GameCore::Cache::Player {
inline Trade::~Trade() = default;
}
