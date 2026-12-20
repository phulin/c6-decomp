#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x2037ad0
int GameCore::AI::ResolutionAnalysis::BestOption() const {
    return m_bestOption;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x202b270
ResolutionAnalysis::ResolutionAnalysis()
    : m_resolution{-1}, m_player(nullptr), m_value(-1), m_bestOption(-1),
      m_optionOneValue{}, m_optionTwoValue{} {}

// Linux XP2 RVA 0x202b2c0
void ResolutionAnalysis::Execute() {
    const auto discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    m_optionOneValue = ValueManager::Value(m_resolution, 1, discount, 0, 30, *m_player);
    m_optionTwoValue = ValueManager::Value(m_resolution, 2, discount, 0, 30, *m_player);
    const auto& culture = m_player->GetCultureAI();
    if (culture.IsResolutionFavored(m_resolution)) m_bestOption = 1;
    else if (culture.IsResolutionDisfavored(m_resolution)) m_bestOption = 2;
    else m_bestOption = m_optionOneValue >= m_optionTwoValue ? 1 : 2;
    m_value = m_bestOption == 1 ? m_optionOneValue : m_optionTwoValue;
}

// Linux XP2 RVA 0x2037ab0
GameCore::FixedPoint ResolutionAnalysis::Value() const {
    return m_value;
}

} // namespace GameCore::AI
