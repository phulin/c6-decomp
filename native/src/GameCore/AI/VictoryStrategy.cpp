#include "Types/VectorLifetime.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/VictoryStrategy.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/AiList.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x21279a0
void GameCore::AI::VictoryStrategy::BeginTurn() {
    this->m_isDone = false;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21d87b0
VictoryStrategy::VictoryStrategy()
    : m_player(nullptr) {
    // XP2 leaves m_isDone for BeginTurn.
}

// Linux XP2 RVA 0x21d89a0
void VictoryStrategy::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
    InitializeLists(m_player.edit());
}

// Linux XP2 RVA 0x21d8f90
void VictoryStrategy::Uninitialize() {
    m_pursuingStrategies.clear();
    m_forbiddenStrategies.clear();
    m_nextTurnChangeAllowed.clear();
    m_pseudoYieldPriorities.clear();
    m_yieldPriorities.clear();
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21d89f0
void VictoryStrategy::InitializePostLoad() {
    if (m_pursuingStrategies.empty()) return;
    const auto& strategies = Definitions::GetStrategyDefinitions();
    for (unsigned i = 0; i < strategies.GetCount(); ++i)
        if (m_pursuingStrategies.at(i)) StartStrategy(*strategies.At(i), false);
}

// Linux XP2 RVA 0x21d8fd0
void VictoryStrategy::DoTurnActivate() {
    const auto& strategies = Definitions::GetStrategyDefinitions();
    for (unsigned i = 0; i < strategies.GetCount(); ++i) {
        if (!strategies.At(i)->GetVictoryReference() || !m_meetsExclusiveCondition[i] ||
            (!m_pursuingStrategies[i] && !m_mustChangeState[i])) continue;
        for (unsigned j = 0; j < strategies.GetCount(); ++j)
            if (i != j && strategies.At(j)->GetVictoryReference())
                m_mustChangeState[j] = m_pursuingStrategies[j];
        break;
    }
    for (unsigned i = 0; i < strategies.GetCount(); ++i) {
        if (!m_mustChangeState[i]) continue;
        if (m_pursuingStrategies[i]) {
            EndStrategy(*strategies.At(i), true);
            m_pursuingStrategies[i] = false;
        } else if (!m_forbiddenStrategies[i]) {
            StartStrategy(*strategies.At(i), true);
            m_pursuingStrategies[i] = true;
        }
    }
}

// Linux XP2 RVA 0x21d9ea0
bool VictoryStrategy::IsPursuingStrategy(int iStrategyIndex) const {
    const auto& strategies = Definitions::GetStrategyDefinitions();
    return iStrategyIndex >= 0 && unsigned(iStrategyIndex) < strategies.GetCount() &&
           unsigned(iStrategyIndex) < m_pursuingStrategies.size() && m_pursuingStrategies[iStrategyIndex];
}

// Linux XP2 RVA 0x21d9e40
void VictoryStrategy::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetVictoryStrategyHandler();
    handler.ExecuteAgendaQuery(m_extraStrategyConditions, agenda, m_player->GetHandicap());
}

} // namespace GameCore::AI
