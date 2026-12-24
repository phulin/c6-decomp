#pragma once

#include "GameCore/AI/GrandStrategic.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20def80
inline const GameCore::AI::UnitProduction & GrandStrategic::GetUnitProduction() const {
    return m_unitProduction;
}

} // namespace GameCore::AI
