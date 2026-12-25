#include "AutoVariable/ToString.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/GovernorAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21162c0
void GovernorAnalysis::Initialize(GameCore::GovernorTypes governor, const GameCore::Player::Instance * player) {
    m_player = player;
    m_governor = governor;
    m_cityIds.clear();
    m_values.clear();
}

// Linux XP2 RVA 0x21167b0
GameCore::FixedPoint GovernorAnalysis::Value() const {
    const auto bestValue = std::max_element(m_values.begin(), m_values.end());
    return bestValue ? *bestValue : FixedPoint{-1};
}

// Linux XP2 RVA 0x2116850
GameCore::FixedPoint GovernorAnalysis::Value(GameCore::Player::CityID cityId) const {
    if (m_cityIds.size() != m_values.size()) return FixedPoint{-1};
    for (std::size_t i = 0; i < m_cityIds.size(); ++i) {
        if (m_cityIds[i] == cityId) return m_values[i];
    }
    return FixedPoint{-1};
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2116270
GovernorAnalysis::GovernorAnalysis()
    : m_player(nullptr), m_governor(static_cast<GameCore::GovernorTypes>(-1)) {}

// Linux XP2 RVA 0x2116130
AutoVariableString GovernorAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Gov Analysis governorType=%d,", m_governor);
    text += " m_cityIDs=";
    text << m_cityIds;
    text += ", m_values=";
    text << m_values;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21160e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GovernorAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
