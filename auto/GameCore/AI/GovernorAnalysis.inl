#pragma once
#include "GameCore/AI/GovernorAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "Types/Vector.inl"
namespace GameCore::AI {
inline void GovernorAnalysis::Initialize(GameCore::GovernorTypes governor, const GameCore::Player::Instance * player) {
    m_player = player;
    m_governor = governor;
    m_cityIds.clear();
    m_values.clear();
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint GovernorAnalysis::Value() const {
    const auto bestValue = std::max_element(m_values.begin(), m_values.end());
    return bestValue ? *bestValue : FixedPoint{-1};
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint GovernorAnalysis::Value(GameCore::Player::CityID cityId) const {
    if (m_cityIds.size() != m_values.size()) return FixedPoint{-1};
    for (std::size_t i = 0; i < m_cityIds.size(); ++i) {
        if (m_cityIds[i] == cityId) return m_values[i];
    }
    return FixedPoint{-1};
}
}
namespace GameCore::AI {
inline GovernorAnalysis::GovernorAnalysis()
    : m_player(nullptr), m_governor(static_cast<GameCore::GovernorTypes>(-1)) {}
}
namespace GameCore::AI {
inline AutoVariableString GovernorAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Gov Analysis governorType=%d,", m_governor);
    text += " m_cityIDs=";
    text << m_cityIds;
    text += ", m_values=";
    text << m_values;
    return text;
}
}
