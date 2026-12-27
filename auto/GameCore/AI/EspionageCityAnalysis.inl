#pragma once
#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "AutoVariable/ToString.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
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
namespace GameCore::AI {
inline AutoVariableString EspionageCityAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("City %d:%d, Actions=", m_cityId.GetOwner(), m_cityId.GetID());
    for (size_t action = 0; action < 11; ++action) {
        if (action != 0) text.append(", ");
        text << m_actionValues[action];
    }
    return text;
}
}
