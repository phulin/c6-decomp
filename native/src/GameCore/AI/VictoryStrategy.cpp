#include "FixedPointT.inl"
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

// Linux XP2 RVA 0x2127c80
FixedPointT<8> VictoryStrategy::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    return m_pseudoYieldPriorities[static_cast<long>(yield)];
}

// Linux XP2 RVA 0x2127f40
FixedPointT<8> VictoryStrategy::YieldBonus(GameCore::YieldTypes yield) const {
    return m_yieldPriorities[static_cast<long>(yield)];
}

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
    const auto& strategies = Definitions::GetStrategyDefinitions();
    for (unsigned i = 0; i < strategies.GetCount(); ++i)
        if (m_pursuingStrategies[i]) StartStrategy(*strategies.At(i), false);
}

// Linux XP2 RVA 0x21d8fd0
void VictoryStrategy::DoTurnActivate() {
    const auto& strategies = Definitions::GetStrategyDefinitions();
    bool hasExclusiveVictoryStrategy = false;
    unsigned exclusiveStrategy = 0;
    bool startedExclusive = false;
    for (unsigned i = 0; i < strategies.GetCount(); ++i) {
        if (!strategies.At(i)->GetVictoryReference() || !m_meetsExclusiveCondition[i] ||
            (!m_pursuingStrategies[i] && !m_mustChangeState[i])) continue;
        exclusiveStrategy = i;
        hasExclusiveVictoryStrategy = true;
        break;
    }
    if (hasExclusiveVictoryStrategy) {
        for (unsigned j = 0; j < strategies.GetCount(); ++j) {
            if (!strategies.At(j)->GetVictoryReference() || j == exclusiveStrategy) continue;
            const bool pursuing = m_pursuingStrategies[j];
            bool& mustChange = m_mustChangeState[j];
            if (pursuing) startedExclusive = true;
            mustChange = pursuing;
        }
    }
    for (unsigned i = 0; i < strategies.GetCount(); ++i) {
        if (!m_mustChangeState[i]) continue;
        if (m_pursuingStrategies[i]) {
            if (strategies.At(i)) EndStrategy(*strategies.At(i), true);
            m_pursuingStrategies[i] = false;
        } else if (!m_forbiddenStrategies[i]) {
            if (strategies.At(i)) StartStrategy(*strategies.At(i), true);
            m_pursuingStrategies[i] = true;
        }
    }
    LogVictories(startedExclusive);
}

// Linux XP2 RVA 0x21d9ea0
bool VictoryStrategy::IsPursuingStrategy(int iStrategyIndex) const {
    const auto& strategies = Definitions::GetStrategyDefinitions();
    return iStrategyIndex >= 0 && iStrategyIndex < static_cast<int>(strategies.GetCount()) &&
           m_pursuingStrategies[iStrategyIndex];
}

// Linux XP2 RVA 0x21d9e40
void VictoryStrategy::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetVictoryStrategyHandler();
    handler.ExecuteAgendaQuery(m_extraStrategyConditions, agenda, m_player->GetHandicap());
}

} // namespace GameCore::AI
