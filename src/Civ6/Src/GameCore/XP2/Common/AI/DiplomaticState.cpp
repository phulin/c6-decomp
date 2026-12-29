#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/AI/DiplomaticState.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2094c40
OStream& operator<<(OStream& stream, const GameCore::AI::DiplomaticState& value) {
    const unsigned int version = 5;
    stream << version;
    EnumToStream(stream, value.m_owner);
    EnumToStream(stream, value.m_opponent);
    stream << value.m_stateName;
    stream << value.m_isUpdating;
    stream << value.m_isActive;
    stream << value.m_hasChangedState;
    stream << value.m_diplomaticBonus;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_stateIndex),
                     GameCore::Definitions::GetDiplomaticStateDefinitions());
    stream << value.m_allowedActions;
    stream << value.m_responseActions;
    stream << value.m_desiredActions;
    stream << value.m_transitions;
    stream << value.m_triggers;
    return stream;
}

// Linux XP2 RVA 0x2094d20
IStream& operator>>(IStream& stream, GameCore::AI::DiplomaticState& value) {
    unsigned int version;
    stream >> version;
    EnumFromStream(stream, value.m_owner);
    EnumFromStream(stream, value.m_opponent);
    stream >> value.m_stateName;
    stream >> value.m_isUpdating;
    stream >> value.m_isActive;
    ReadVersioned(stream, value.m_hasChangedState, version, 3, false);
    ReadVersioned(stream, value.m_diplomaticBonus, version, 2, GameCore::FixedPoint(0));
    value.m_stateIndex = ReadHashToIndex(stream, GameCore::Definitions::GetDiplomaticStateDefinitions());
    stream >> value.m_allowedActions;
    ReadVersioned(stream, value.m_responseActions, version, 5, value.m_responseActions);
    stream >> value.m_desiredActions;
    ReadVersioned(stream, value.m_transitions, version, 4, value.m_transitions);
    ReadVersioned(stream, value.m_triggers, version, 4, value.m_triggers);
    if (version <= 4 && value.m_opponent != GameCore::PlayerTypes(-1)) {
        value.ChangeState(value.m_stateIndex, true);
    }
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "au/GameCore/AI/DiplomaticState.cpp.h"

namespace GameCore::AI {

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
    for (; triggerEnd != triggerIt; ++triggerIt) {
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
    : m_opponent(static_cast<PlayerTypes>(-1)), m_stateName(), m_stateIndex(-1), m_diplomaticBonus(0),
      m_isActive(false), m_isUpdating(false), m_hasChangedState(false), m_allowedActions(),
      m_responseActions(), m_desiredActions(), m_transitions(), m_triggers(), m_owner(static_cast<PlayerTypes>(-1)) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x2096140
void DiplomaticState::Uninitialize(GameCore::AI::Diplomatic * ownerDiplomacy) {
    m_opponent = static_cast<PlayerTypes>(-1);
    (void)Context::Globals::GetPlayer(ownerDiplomacy->GetPlayerId());
    m_owner = static_cast<PlayerTypes>(-1);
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

// Linux XP2 RVA 0x20961d0
void DiplomaticState::UpdateState(GameCore::AI::Diplomatic * ownerDiplomacy) {
    if (!m_isActive || m_isUpdating || m_opponent == static_cast<PlayerTypes>(-1)) return;
    m_isUpdating = true;
    m_hasChangedState = false;
    m_desiredActions.clear();
    for (auto action : m_allowedActions)
        if (ownerDiplomacy->DealValue(action, m_opponent) > FixedPoint{0})
            m_desiredActions.push_back(action);

    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    (void)gameTurn;

    for (auto& transition : m_transitions) {
        if (transition.MustTransition()) {
            if (transition.RunTransitionScript() && !m_hasChangedState) {
                ChangeState(transition.GetStateIndex(), false);
                m_isUpdating = false;
                return;
            }
            if (m_hasChangedState) {
                m_isUpdating = false;
                return;
            }
        }
    }

    DiplomaticTransition* bestTransition = nullptr;
    FixedPoint bestTransitionScore{0};
    for (auto& transition : m_transitions) {
        if (!transition.WantsTransition()) continue;
        bool willLoseDesiredAction = false;
        for (const auto& desiredAction : m_desiredActions) {
            willLoseDesiredAction = true;
            for (const auto& actionState : Definitions::GetDiplomaticActionDefinitions().At(unsigned(desiredAction))->GetValidStates()) {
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
    if (!m_isActive || m_opponent == static_cast<PlayerTypes>(-1)) return;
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
    : m_opponent(static_cast<PlayerTypes>(-1)), m_stateName(), m_stateIndex(-1), m_diplomaticBonus(0),
      m_isActive(false), m_isUpdating(false), m_hasChangedState(false), m_allowedActions(),
      m_responseActions(), m_desiredActions(), m_transitions(), m_triggers(), m_owner(static_cast<PlayerTypes>(-1)) {}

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
