#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "FixedPointT.inl"
#include "ASL/StdLib/Sort.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/DiplomaticTransition.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DiplomaticAction.inl"
#include "GameCore/Definition/DiplomaticState.inl"
#include "GameCore/Definition/DiplomaticStateAction.inl"
#include "GameCore/Definition/DiplomaticStateTransition.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

#include <algorithm>
#include <iterator>

// Linux XP2 RVA 0x2096ee0
bool GameCore::AI::DiplomaticTransition::MustTransition() const {
    return m_mustTransition;
}

// Linux XP2 RVA 0x2096ef0
int GameCore::AI::DiplomaticTransition::GetStateIndex() const {
    return m_nextStateIndex;
}

// Linux XP2 RVA 0x2096f60
int GameCore::AI::DiplomaticTransition::GetTransitionIndex() const {
    return m_transitionIndex;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2095530
void DiplomaticTransition::Initialize(int transitionIndex, const GameCore::AI::ActionList & actions) {
    const auto & transitionDef = Definitions::GetDiplomaticStateTransitionDefinitions().At(transitionIndex);
    m_transitionIndex = transitionIndex;
    m_nextState = transitionDef->GetTransitionState();
    m_nextStateIndex = transitionDef->GetTransitionStateReference()->GetCollectionIndex();

    m_hasRequiredMax = transitionDef->GetRequireTransitionMax().IsValid();
    if (m_hasRequiredMax) m_requiredMax = transitionDef->GetRequireTransitionMax().Get();
    m_hasRequiredMin = transitionDef->GetRequireTransitionMin().IsValid();
    if (m_hasRequiredMin) m_requiredMin = transitionDef->GetRequireTransitionMin().Get();
    m_hasAllowedMax = transitionDef->GetAllowTransitionMax().IsValid();
    if (m_hasAllowedMax) m_allowedMax = transitionDef->GetAllowTransitionMax().Get();
    m_hasAllowedMin = transitionDef->GetAllowTransitionMin().IsValid();
    if (m_hasAllowedMin) m_allowedMin = transitionDef->GetAllowTransitionMin().Get();

    m_throttleTurns = transitionDef->GetThrottleTurns();
    m_conditionHash = UINT32_MAX;
    if (transitionDef->GetAllowTransitionCheck())
        m_conditionHash = transitionDef->GetAllowTransitionCheckHash();
    m_transitionHash = UINT32_MAX;
    if (transitionDef->GetOnTransitionAction())
        m_transitionHash = transitionDef->GetOnTransitionActionHash();
    Context::Globals::GetGame()->GetGlobalAi().GetDiplomaticSupport().SetupFunctions(*this);

    GameCore::AI::ActionList possibleActions;
    for (const auto & actionRef : transitionDef->GetTransitionStateReference()->GetValidActions()) {
        if (actionRef->GetDiplomaticActionReference() && actionRef->IsAiAllowed() && !actionRef->GetTransitionStateReference())
            possibleActions.push_back(static_cast<DiplomaticActions>(actionRef->GetDiplomaticActionReference()->GetCollectionIndex()));
    }
    ASL::StdLib::Sort::sort(possibleActions.begin(), possibleActions.end());

    m_transitionActions.clear();
    for (const auto & transitionAction : transitionDef->GetTransitionStateReference()->GetTransitionActionCollection()) {
        if (transitionAction)
            m_transitionActions.push_back(static_cast<DiplomaticActions>(transitionAction->GetDiplomaticActionReference()->GetCollectionIndex()));
    }

    m_actionsGained.clear();
    std::set_difference(possibleActions.begin(), possibleActions.end(), actions.begin(), actions.end(),
                        std::back_inserter(m_actionsGained));
    m_actionsLost.clear();
    std::set_difference(actions.begin(), actions.end(), possibleActions.begin(), possibleActions.end(),
                        std::back_inserter(m_actionsLost));
}

// Linux XP2 RVA 0x2095910
void DiplomaticTransition::Setup(const GameCore::AI::Diplomatic * ownerDiplomacy, GameCore::PlayerTypes opponent, GameCore::FixedPoint diploScore) {
    m_playerDiplomacy = ownerDiplomacy;
    m_opponentPlayer = opponent;
    m_currentScore = diploScore;
}

// Linux XP2 RVA 0x2095930
void DiplomaticTransition::EvaluateTransition() {
    m_transitionScore = 0;
    if (m_opponentPlayer == static_cast<GameCore::PlayerTypes>(-1)) return;

    bool hasRequireTransitionCondition = m_hasRequiredMax || m_hasRequiredMin || m_condition != nullptr;
    m_mustTransition = hasRequireTransitionCondition;
    if (m_hasRequiredMax) {
        m_mustTransition &= m_currentScore.AsInt() >= m_requiredMax;
    } else if (m_hasRequiredMin) {
        m_mustTransition &= m_currentScore.AsInt() <= m_requiredMin;
    }

    bool conditionMet = true;
    if (m_condition) {
        const auto & player = Context::Globals::GetPlayer(m_playerDiplomacy->GetPlayerId());
        const auto & opponent = Context::Globals::GetPlayer(m_opponentPlayer);
        conditionMet = (*m_condition)(player, opponent);
        m_mustTransition &= conditionMet;
    }

    if (m_mustTransition || !conditionMet) return;
    if ((m_hasAllowedMax && m_currentScore.AsInt() > m_allowedMax) ||
        (m_hasAllowedMin && m_currentScore.AsInt() < m_allowedMin)) return;

    for (auto & action : m_actionsGained) {
        FixedPoint dealValue = m_playerDiplomacy->DealValue(action, m_opponentPlayer);
        if (dealValue > FixedPoint{0}) m_transitionScore += dealValue;
    }
    for (auto & action : m_actionsLost) {
        FixedPoint dealValue = m_playerDiplomacy->DealValue(action, m_opponentPlayer);
        if (dealValue > FixedPoint{0}) m_transitionScore -= dealValue;

        FixedPoint transitionActionScore{0};
        for (auto & transitionAction : m_transitionActions) {
            transitionActionScore = std::max(transitionActionScore, m_playerDiplomacy->DealValue(transitionAction, m_opponentPlayer));
        }
        m_transitionScore += transitionActionScore;
    }
}

// Linux XP2 RVA 0x2095bc0
bool DiplomaticTransition::RunTransitionScript() {
    if (!m_playerDiplomacy) return false;
    auto & owner = Context::Globals::GetPlayer(m_playerDiplomacy->GetPlayerId());
    const auto & opponent = Context::Globals::GetPlayer(m_opponentPlayer);
    if (!m_transition) return true;
    if (owner.IsHuman()) return false;
    return (*m_transition)(owner, opponent);
}

// Linux XP2 RVA 0x2096f00
bool DiplomaticTransition::WantsTransition() const {
    return m_transitionScore > FixedPoint{0};
}

// Linux XP2 RVA 0x2096f70
GameCore::FixedPoint DiplomaticTransition::TransitionScore() const {
    return m_transitionScore;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2095400
DiplomaticTransition::DiplomaticTransition()
    : m_playerDiplomacy(nullptr),
      m_opponentPlayer(static_cast<decltype(m_opponentPlayer)>(-1)),
      m_currentScore(static_cast<decltype(m_currentScore)>(0)),
      m_transitionIndex(static_cast<decltype(m_transitionIndex)>(-1)),
      m_nextState(),
      m_nextStateIndex(static_cast<decltype(m_nextStateIndex)>(-1)),
      m_hasRequiredMin(false),
      m_requiredMin(static_cast<decltype(m_requiredMin)>(-1)),
      m_hasRequiredMax(false),
      m_requiredMax(static_cast<decltype(m_requiredMax)>(-1)),
      m_hasAllowedMin(false),
      m_allowedMin(static_cast<decltype(m_allowedMin)>(-1)),
      m_hasAllowedMax(false),
      m_allowedMax(static_cast<decltype(m_allowedMax)>(-1)),
      m_mustTransition(false),
      m_transitionScore(static_cast<decltype(m_transitionScore)>(0)),
      m_throttleTurns(static_cast<decltype(m_throttleTurns)>(-1)),
      m_condition(nullptr),
      m_transition(nullptr),
      m_transitionActions(),
      m_actionsGained(),
      m_actionsLost() {}

// Linux XP2 RVA 0x20954f0
DiplomaticTransition::~DiplomaticTransition() = default;

} // namespace GameCore::AI
