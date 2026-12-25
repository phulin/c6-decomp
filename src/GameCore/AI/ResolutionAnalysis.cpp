#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"

#include <algorithm>

// Linux XP2 RVA 0x2037ad0
int GameCore::AI::ResolutionAnalysis::BestOption() const {
    return m_bestOption;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x202b270
ResolutionAnalysis::ResolutionAnalysis()
    : m_resolution{-1}, m_player(nullptr), m_value(-1), m_bestOption(-1),
      m_optionOneValue(0), m_optionTwoValue(0) {}

// Linux XP2 RVA 0x202b2c0
void ResolutionAnalysis::Execute() {
    const auto discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    m_optionOneValue = ValueManager::Value(m_resolution, 1, discount, 0, 30, *m_player);
    m_optionTwoValue = ValueManager::Value(m_resolution, 2, discount, 0, 30, *m_player);
    if (m_player->GetCultureAI().IsResolutionFavored(m_resolution)) {
        m_bestOption = 1;
        m_value = m_optionOneValue;
    } else if (m_player->GetCultureAI().IsResolutionDisfavored(m_resolution)) {
        m_bestOption = 2;
        m_value = m_optionTwoValue;
    } else {
        m_bestOption = m_optionOneValue >= m_optionTwoValue ? 1 : 2;
        m_value = std::max(m_optionOneValue, m_optionTwoValue);
    }
}

// Linux XP2 RVA 0x2037ab0
GameCore::FixedPoint ResolutionAnalysis::Value() const {
    return m_value;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2028af0
void ResolutionAnalysis::Initialize(GameCore::ResolutionTypes resolution, const GameCore::Player::Instance * player) {
    if (resolution != ResolutionTypes{-1})
        (void)Definitions::GetResolutionDefinitions().At(unsigned(resolution));
    m_resolution = resolution;
    m_player = player;
    m_value = 0;
    m_bestOption = -1;
    m_optionOneValue = 0;
    m_optionTwoValue = 0;
}

// Linux XP2 RVA 0x202a6a0
AutoVariableString ResolutionAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Resolution %d, %3.1f value", m_resolution, m_value.AsFloat());
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x202a650
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ResolutionAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
