#pragma once

#include "GameCore/AI/EspionageCityAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20b3da0
inline const GameCore::Player::CityID & EspionageCityAnalysis::GetCity() const {
    return m_cityId;
}

// Linux XP2 RVA 0x20b42d0
inline GameCore::AI::EspionageCityAnalysis::const_iterator EspionageCityAnalysis::begin() const {
    return m_actionValues;
}

// Linux XP2 RVA 0x20b42e0
inline GameCore::AI::EspionageCityAnalysis::const_iterator EspionageCityAnalysis::end() const {
    return m_actionValues + 11;
}

} // namespace GameCore::AI
