#pragma once

#include "GameCore/AI/GrandStrategic.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe3fc0
inline GameCore::AI::CityPlanner & GrandStrategic::GetCityPlanner() {
    return m_cityPlanner.edit();
}

} // namespace GameCore::AI
