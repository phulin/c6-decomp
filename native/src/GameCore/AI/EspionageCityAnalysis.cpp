#include "FixedPointT.inl"
#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20b00e0
void EspionageCityAnalysis::Initialize(GameCore::Player::CityID cityId, int numCaptures) {
    m_cityId = cityId;
    for (auto& value : m_actionValues) value = ValueManager::INVALID_PV;
    m_numCaptures = numCaptures;
}

// Linux XP2 RVA 0x20b3da0
const GameCore::Player::CityID & EspionageCityAnalysis::GetCity() const {
    return m_cityId;
}

// Linux XP2 RVA 0x20b42a0
GameCore::FixedPoint EspionageCityAnalysis::GetBaseScoreFor(GameCore::AI::EspionageAct action) const {
    return m_actionValues[static_cast<int>(action)];
}

// Linux XP2 RVA 0x20b42d0
GameCore::AI::EspionageCityAnalysis::const_iterator EspionageCityAnalysis::begin() const {
    return std::begin(m_actionValues);
}

// Linux XP2 RVA 0x20b42e0
GameCore::AI::EspionageCityAnalysis::const_iterator EspionageCityAnalysis::end() const {
    return std::end(m_actionValues);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20b00a0
EspionageCityAnalysis::EspionageCityAnalysis() = default;

} // namespace GameCore::AI
