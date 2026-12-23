#include "FixedPointT.inl"
#include "ASL/StdLib/Sort.inl"
#include "String/BasicT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/DiplomaticState.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Signals.hpp"

// Linux XP2 RVA 0x206d8d0
bool GameCore::AI::DiplomaticState::IsValid() const {
    return m_isActive;
}

// Linux XP2 RVA 0x206d8f0
void GameCore::AI::DiplomaticState::Activate(bool active) {
    this->m_isActive = active;
}

// Linux XP2 RVA 0x206d940
bool GameCore::AI::DiplomaticState::HasChangedState() const {
    return m_hasChangedState;
}

// Linux XP2 RVA 0x206df70
int GameCore::AI::DiplomaticState::GetStateIndex() const {
    return m_stateIndex;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x206d8e0
GameCore::PlayerTypes DiplomaticState::GetOpponent() const { return m_opponent; }

// Linux XP2 RVA 0x206d950
const GameCore::AI::ActionList & DiplomaticState::GetAllowedActions() const {
    return m_allowedActions;
}

// Linux XP2 RVA 0x206df60
const char * DiplomaticState::GetStateName() const {
    return m_stateName.c_str();
}

// Linux XP2 RVA 0x206e000
GameCore::FixedPoint DiplomaticState::GetDiplomaticBonus() const {
    return m_diplomaticBonus;
}

// Linux XP2 RVA 0x206f940
const GameCore::AI::ActionList & DiplomaticState::GetResponseActions() const {
    return m_responseActions;
}

// Linux XP2 RVA 0x2094e90
void DiplomaticState::ChangeState(int stateIndex, bool fromLoad) {
    const auto* stateDef = Definitions::GetDiplomaticStateDefinitions().At(stateIndex);
    if (!stateDef) return;

    const int oldStateIndex = m_stateIndex;
    m_stateName = stateDef->GetStateType();
    m_stateIndex = stateIndex;
    m_diplomaticBonus = stateDef->GetDiplomaticYieldBonus() * 0.01f;
    m_hasChangedState = true;
    m_allowedActions.clear();
    m_responseActions.clear();
    m_transitions.clear();
    m_transitions.reserve(stateDef->GetTransitionsOut().GetCount());
    m_triggers.clear();
    m_triggers.reserve(Definitions::GetDiplomaticTriggerDefinitions().GetCount());

    for (const auto* const& action : stateDef->GetValidActions()) {
        if (!action || !action->GetDiplomaticActionReference()) continue;
        if (action->IsAiAllowed() && !action->GetTransitionStateReference()) {
            m_allowedActions.push_back(
                DiplomaticActions(action->GetDiplomaticActionReference()->GetCollectionIndex()));
        } else {
            m_responseActions.push_back(
                DiplomaticActions(action->GetDiplomaticActionReference()->GetCollectionIndex()));
        }
    }
    ASL::StdLib::Sort::sort(m_allowedActions.begin(), m_allowedActions.end());
    ASL::StdLib::Sort::sort(m_responseActions.begin(), m_responseActions.end());

    for (const auto* const& transition : stateDef->GetTransitionsOut()) {
        m_transitions.push_back();
        m_transitions.back().Initialize(transition->GetCollectionIndex(), m_allowedActions);
    }

    const GameCore::CivilizationLevelTypes civLevel = Context::Globals::GetConfiguration()
        ->GetPlayerConfiguration(static_cast<unsigned>(m_owner)).GetCivilizationLevelTypeID();
    const GameCore::CivilizationLevelTypes opponentCivLevel = Context::Globals::GetConfiguration()
        ->GetPlayerConfiguration(static_cast<unsigned>(m_opponent)).GetCivilizationLevelTypeID();
    const auto& triggerDefinitions = Definitions::GetDiplomaticTriggeredTransitionDefinitions();
    auto triggerIt = triggerDefinitions.begin();
    const auto triggerEnd = triggerDefinitions.end();
    for (; triggerIt != triggerEnd; ++triggerIt) {
        if ((*triggerIt)->GetCivLevelReference()->GetCivilizationLevelTypeHash() != static_cast<uint32_t>(civLevel) ||
            (*triggerIt)->GetOpponentCivLevelReference()->GetCivilizationLevelTypeHash() != static_cast<uint32_t>(opponentCivLevel))
            continue;
        if ((*triggerIt)->GetTriggerReference()->GetRequiredStateCollection().GetCount() != 0 &&
            !(*triggerIt)->GetTriggerReference()->GetRequiredStateCollection().Contains(stateDef))
            continue;
        m_triggers.push_back();
        m_triggers.back().Initialize(*triggerIt);
    }

    if (m_isActive && !fromLoad) {
        auto& player = Player::Manager::GetInstance().GetPlayer(m_owner);
        player.GetSignals().ChangedDiplomaticState.Dispatch(m_opponent, oldStateIndex, m_stateIndex);
    }
}

// Linux XP2 RVA 0x2096040
void DiplomaticState::Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent,
                                 bool allowSecondStateChange) {
    const bool changeToDefaultState = m_hasChangedState;
    m_isActive = m_isUpdating = false;
    m_hasChangedState = false;
    m_diplomaticBonus = 0;
    m_opponent = opponent;
    m_owner = owner;
    if (changeToDefaultState && !allowSecondStateChange) return;

    const GameCore::CivilizationLevelTypes civLevel = Context::Globals::GetPlayer(owner).GetLevel();
    const auto* civLevelDef = Definitions::GetCivilizationLevelDefinitions().Find(static_cast<unsigned>(civLevel));
    if (!civLevelDef) return;
    const auto opponentCivLevel = Context::Globals::GetConfiguration()
        ->GetPlayerConfiguration(static_cast<unsigned>(opponent)).GetCivilizationLevelTypeID();
    for (const auto* const& diplomaticStart : civLevelDef->GetDiplomaticStartCollection()) {
        if (diplomaticStart->GetOpponentCivLevelReference()->GetTypeHash() != static_cast<uint32_t>(opponentCivLevel)) continue;
        ChangeState(diplomaticStart->GetDiplomaticStateReference()->GetCollectionIndex(), false);
        return;
    }
}

// Linux XP2 RVA 0x2095d70
DiplomaticState::~DiplomaticState() {
    m_transitions.clear();
    m_triggers.clear();
}

// Linux XP2 RVA 0x2095de0
DiplomaticState::DiplomaticState(GameCore::AI::DiplomaticState && rhs)
    : m_opponent(PlayerTypes{-1}), m_stateName(), m_stateIndex(-1), m_diplomaticBonus(0),
      m_isActive(false), m_isUpdating(false), m_hasChangedState(false), m_allowedActions(),
      m_responseActions(), m_desiredActions(), m_transitions(), m_triggers(), m_owner(PlayerTypes{-1}) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x2096140
void DiplomaticState::Uninitialize(GameCore::AI::Diplomatic * ownerDiplomacy) {
    m_opponent = PlayerTypes{-1};
    (void)Context::Globals::GetPlayer(ownerDiplomacy->GetPlayerId());
    m_owner = PlayerTypes{-1};
    // XP2 leaves m_isActive intact.
    m_isUpdating = m_hasChangedState = false;
    m_diplomaticBonus = 0;
    m_stateName.Empty();
    m_stateIndex = -1;
    m_allowedActions.clear();
    m_responseActions.clear();
    m_desiredActions.clear();
    m_transitions.clear();
    m_triggers.clear();
}

// Linux XP2 RVA 0x20961c0
void DiplomaticState::InitializeSignals(GameCore::AI::Diplomatic *) {}

// Linux XP2 RVA 0x20961d0
void DiplomaticState::UpdateState(GameCore::AI::Diplomatic * ownerDiplomacy) {
    if (!m_isActive || m_isUpdating || m_opponent == PlayerTypes{-1}) return;
    m_isUpdating = true;
    m_hasChangedState = false;
    m_desiredActions.clear();
    for (auto action : m_allowedActions)
        if (ownerDiplomacy->DealValue(action, m_opponent) > FixedPoint{0})
            m_desiredActions.push_back(action);

    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    (void)gameTurn;

    for (auto& transition : m_transitions) {
        if (!transition.MustTransition()) continue;
        const bool change = transition.RunTransitionScript();
        if (change) {
            if (!m_hasChangedState) ChangeState(transition.GetStateIndex(), false);
            m_isUpdating = false;
            return;
        }
        if (m_hasChangedState) {
            m_isUpdating = false;
            return;
        }
    }

    FixedPoint bestTransitionScore{0};
    DiplomaticTransition* bestTransition = nullptr;
    for (auto& transition : m_transitions) {
        if (!transition.WantsTransition()) continue;
        bool willLoseDesiredAction = false;
        for (const auto& desiredAction : m_desiredActions) {
            const auto* actionDef = Definitions::GetDiplomaticActionDefinitions().At(unsigned(desiredAction));
            willLoseDesiredAction = true;
            for (const auto* actionState : actionDef->GetValidStates()) {
                if (actionState && int(actionState->GetCollectionIndex()) == transition.GetTransitionIndex()) {
                    willLoseDesiredAction = false;
                    break;
                }
            }
            if (willLoseDesiredAction) break;
        }
        if (willLoseDesiredAction) continue;
        if (!bestTransition || transition.TransitionScore() > bestTransitionScore) {
            bestTransitionScore = transition.TransitionScore();
            bestTransition = &transition;
        }
    }
    if (bestTransition && bestTransition->RunTransitionScript() && !m_hasChangedState)
        ChangeState(bestTransition->GetStateIndex(), false);
    m_isUpdating = false;
}

// Linux XP2 RVA 0x20964f0
void DiplomaticState::UpdateScore(const GameCore::AI::Diplomatic * ownerDiplomacy) {
    if (!m_isActive || m_opponent == PlayerTypes{-1}) return;
    const FixedPoint score{ownerDiplomacy->GetDiplomaticScore(m_opponent)};
    for (auto& transition : m_transitions) transition.Setup(ownerDiplomacy, m_opponent, score);
}

// Linux XP2 RVA 0x20965d0
void DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers trigger) {
    for (const auto& entry : m_triggers) {
        if (entry.Trigger() != trigger) continue;
        const int next = entry.Next();
        if (next < 0) return;
        if (next != m_stateIndex) ChangeState(next, false);
        m_hasChangedState = true;
        return;
    }
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2095c90
DiplomaticState::DiplomaticState()
    : m_opponent(PlayerTypes{-1}), m_stateName(), m_stateIndex(-1), m_diplomaticBonus(0),
      m_isActive(false), m_isUpdating(false), m_hasChangedState(false), m_allowedActions(),
      m_responseActions(), m_desiredActions(), m_transitions(), m_triggers(), m_owner(PlayerTypes{-1}) {}

// Linux XP2 RVA 0x2095ef0
GameCore::AI::DiplomaticState & DiplomaticState::operator=(GameCore::AI::DiplomaticState && rhs) {
    std::swap(m_owner, rhs.m_owner);
    std::swap(m_opponent, rhs.m_opponent);
    std::swap(m_stateName, rhs.m_stateName);
    std::swap(m_stateIndex, rhs.m_stateIndex);
    std::swap(m_diplomaticBonus, rhs.m_diplomaticBonus);
    std::swap(m_isActive, rhs.m_isActive);
    std::swap(m_isUpdating, rhs.m_isUpdating);
    std::swap(m_hasChangedState, rhs.m_hasChangedState);
    eastl::swap(m_allowedActions, rhs.m_allowedActions);
    eastl::swap(m_responseActions, rhs.m_responseActions);
    eastl::swap(m_desiredActions, rhs.m_desiredActions);
    eastl::swap(m_transitions, rhs.m_transitions);
    eastl::swap(m_triggers, rhs.m_triggers);
    return *this;
}

} // namespace GameCore::AI
