#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/StateVector.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "au/Serialization/GameCore/AI/DiplomaticTransition.cpp.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "au/Serialization/GameCore/AI/TriggeredTransition.cpp.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/AI/DiplomaticState.cpp.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/AI/StateVector.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2094810
OStream& operator<<(OStream& stream, const GameCore::AI::StateVector& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_states;
    stream << value.m_isUpdated;
    return stream;
}

// Linux XP2 RVA 0x2094860
IStream& operator>>(IStream& stream, GameCore::AI::StateVector& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_states;
    ReadVersioned(stream, value.m_isUpdated, version, 2, false);
    return stream;
}

// Linux XP2 RVA 0x20948c0
OStream& operator<<(OStream& stream, const GameCore::AI::DiplomaticTransition& value) {
    const unsigned int version = 2;
    stream << version;
    stream << (value.m_playerDiplomacy ? value.m_playerDiplomacy->GetPlayerId() : GameCore::PlayerTypes(-1));
    stream << value.m_opponentPlayer;
    stream << value.m_currentScore;
    stream << value.m_transitionIndex;
    stream << value.m_nextState;
    stream << value.m_nextStateIndex;
    stream << value.m_hasRequiredMin;
    stream << value.m_requiredMin;
    stream << value.m_hasRequiredMax;
    stream << value.m_requiredMax;
    stream << value.m_hasAllowedMin;
    stream << value.m_allowedMin;
    stream << value.m_hasAllowedMax;
    stream << value.m_allowedMax;
    stream << value.m_mustTransition;
    stream << value.m_transitionScore;
    stream << value.m_throttleTurns;
    stream << value.m_conditionHash;
    stream << value.m_transitionHash;
    stream << value.m_transitionActions;
    stream << value.m_actionsGained;
    stream << value.m_actionsLost;
    return stream;
}

// Linux XP2 RVA 0x2094a10
IStream& operator>>(IStream& stream, GameCore::AI::DiplomaticTransition& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_playerDiplomacy = player == GameCore::PlayerTypes(-1)
        ? nullptr : &GameCore::Player::Manager::GetInstance().GetPlayer(player).GetDiplomaticAI();
    stream >> value.m_opponentPlayer;
    stream >> value.m_currentScore;
    stream >> value.m_transitionIndex;
    stream >> value.m_nextState;
    stream >> value.m_nextStateIndex;
    stream >> value.m_hasRequiredMin;
    stream >> value.m_requiredMin;
    stream >> value.m_hasRequiredMax;
    stream >> value.m_requiredMax;
    stream >> value.m_hasAllowedMin;
    stream >> value.m_allowedMin;
    stream >> value.m_hasAllowedMax;
    stream >> value.m_allowedMax;
    stream >> value.m_mustTransition;
    stream >> value.m_transitionScore;
    stream >> value.m_throttleTurns;
    stream >> value.m_conditionHash;
    stream >> value.m_transitionHash;
    GameCore::Context::Globals::GetGame()->GetGlobalAi().GetDiplomaticSupport().SetupFunctions(value);
    ReadVersioned(stream, value.m_transitionActions, version, 2, value.m_transitionActions);
    stream >> value.m_actionsGained;
    stream >> value.m_actionsLost;
    return stream;
}

// Linux XP2 RVA 0x2094ba0
OStream& operator<<(OStream& stream, const GameCore::AI::TriggeredTransition& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_nextStateName;
    stream << value.m_nextStateIndex;
    EnumToStream(stream, value.m_trigger);
    return stream;
}

// Linux XP2 RVA 0x2094bf0
IStream& operator>>(IStream& stream, GameCore::AI::TriggeredTransition& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_nextStateName;
    stream >> value.m_nextStateIndex;
    EnumFromStream(stream, value.m_trigger);
    return stream;
}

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

// Linux XP2 RVA 0x20966a0
void StateVector::Initialize(int numPlayers) {
    m_states.resize(numPlayers);
}

// Linux XP2 RVA 0x20966b0
void StateVector::Execute(const uint32 nThreadID) {
    for (auto& state : m_states) {
        if (!state.IsValid() || state.m_opponent == static_cast<GameCore::PlayerTypes>(-1)) continue;
        for (auto& transition : state.m_transitions) transition.EvaluateTransition();
    }
    m_isUpdated = true;
}

// Linux XP2 RVA 0x2096650
StateVector::StateVector() : m_isUpdated(false) {}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2095360
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::StateVector & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.parts/DiplomaticStateTransition.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/DiplomaticTransition.cpp.h"

#include <algorithm>
#include <iterator>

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

// Linux XP2 RVA 0x2095bc0
bool DiplomaticTransition::RunTransitionScript() {
    if (!m_playerDiplomacy) return false;
    auto & owner = Context::Globals::GetPlayer(m_playerDiplomacy->GetPlayerId());
    const auto & opponent = Context::Globals::GetPlayer(m_opponentPlayer);
    if (!m_transition) return true;
    if (owner.IsHuman()) return false;
    return (*m_transition)(owner, opponent);
}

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

} // namespace GameCore::AI

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "au/GameCore/AI/DiplomaticStateText.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2095280
AutoVariableString DiplomaticState::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("From=%i, To=%i, State=%s, StateID=%i, Active=%i, Updating=%i, Bonus=%3.2f, AllowedActions=",
        m_owner, m_opponent, m_stateName.c_str(), m_stateIndex, m_isActive, m_isUpdating,
        m_diplomaticBonus.AsFloat());
    text << m_allowedActions;
    text << m_responseActions;
    text += " DesiredActions=";
    text << m_desiredActions;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2095230
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::DiplomaticState & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
