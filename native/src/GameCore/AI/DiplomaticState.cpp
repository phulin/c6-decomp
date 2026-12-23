#include "FixedPointT.inl"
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

// Linux XP2 RVA 0x2095d70
DiplomaticState::~DiplomaticState() {
    m_transitions.clear();
    m_triggers.clear();
}

// Linux XP2 RVA 0x2095de0
DiplomaticState::DiplomaticState(GameCore::AI::DiplomaticState && rhs) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x2096140
void DiplomaticState::Uninitialize(GameCore::AI::Diplomatic * ownerDiplomacy) {
    m_opponent = PlayerTypes{-1};
    if (ownerDiplomacy && ownerDiplomacy->GetPlayer() && Context::Globals::GetContext())
        (void)Context::Globals::GetPlayer(ownerDiplomacy->GetPlayerId());
    m_owner = PlayerTypes{-1};
    // XP2 leaves m_isActive intact.
    m_isUpdating = m_hasChangedState = false;
    m_diplomaticBonus = 0;
    m_stateName = "";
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
        if (FixedPoint{} < ownerDiplomacy->DealValue(action, m_opponent)) m_desiredActions.push_back(action);

    for (auto& transition : m_transitions) {
        if (!transition.MustTransition()) continue;
        const bool change = transition.RunTransitionScript();
        if (!change && !m_hasChangedState) continue;
        if (!m_hasChangedState) ChangeState(transition.GetStateIndex(), false);
        m_isUpdating = false;
        return;
    }

    DiplomaticTransition* best = nullptr;
    for (auto& transition : m_transitions) {
        if (!transition.WantsTransition()) continue;
        const auto compatible = [&](DiplomaticActions action) {
            const auto& valid = Definitions::GetDiplomaticActionDefinitions().At(unsigned(action))->GetValidStates();
            // XP2 compares to the transition row index here, not its destination.
            return std::any_of(valid.begin(), valid.end(), [&](const auto* row) {
                return row && int(row->GetCollectionIndex()) == transition.GetTransitionIndex();
            });
        };
        if (!std::all_of(m_desiredActions.begin(), m_desiredActions.end(), compatible)) continue;
        if (!best || best->TransitionScore() < transition.TransitionScore()) best = &transition;
    }
    if (best && best->RunTransitionScript() && !m_hasChangedState)
        ChangeState(best->GetStateIndex(), false);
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
DiplomaticState::DiplomaticState() = default;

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
