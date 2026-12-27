#pragma once
#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/CityID.hpp"
namespace GameCore::AI {
inline void EspionageCityAnalysis::Initialize(GameCore::Player::CityID cityId, int numCaptures) {
    m_cityId = cityId;
    for (auto& value : m_actionValues) value = ValueManager::INVALID_PV;
    m_numCaptures = numCaptures;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint EspionageCityAnalysis::GetBaseScoreFor(GameCore::AI::EspionageAct action) const {
    return m_actionValues[static_cast<int>(action)];
}
}
namespace GameCore::AI {
inline EspionageCityAnalysis::EspionageCityAnalysis() = default;
}
