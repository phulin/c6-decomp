#pragma once

#include "GameCore/AI/GrandStrategic.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/IndexList.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe4760
inline GameCore::AI::UnitProduction & GrandStrategic::GetUnitProduction() {
    return m_unitProduction;
}

// Linux XP2 RVA 0x1fe3fc0
inline GameCore::AI::CityPlanner & GrandStrategic::GetCityPlanner() {
    return m_cityPlanner.edit();
}

// Linux XP2 RVA 0x210f2a0
inline ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetPseudoyieldPriorityBoosts() {
    return m_pseudoYieldPriorityBoost.edit();
}

// Linux XP2 RVA 0x2110eb0
inline ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetYieldSensitivities() {
    return m_yieldSensitivity.edit();
}

} // namespace GameCore::AI
