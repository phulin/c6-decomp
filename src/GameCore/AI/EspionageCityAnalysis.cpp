#include "GameCore/Player/ComponentIDAccess.inl"
#include "AutoVariable/ToString.inl"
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

// Linux XP2 RVA 0x20b42a0
GameCore::FixedPoint EspionageCityAnalysis::GetBaseScoreFor(GameCore::AI::EspionageAct action) const {
    return m_actionValues[static_cast<int>(action)];
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20b00a0
EspionageCityAnalysis::EspionageCityAnalysis() = default;

// Linux XP2 RVA 0x20afff0
AutoVariableString EspionageCityAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("City %d:%d, Actions=", m_cityId.GetOwner(), m_cityId.GetID());
    for (size_t action = 0; action < 11; ++action) {
        if (action != 0) text.append(", ");
        text << m_actionValues[action];
    }
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x20affa0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::EspionageCityAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
