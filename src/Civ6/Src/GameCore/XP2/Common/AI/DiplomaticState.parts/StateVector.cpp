#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/AI/StateVector.cpp.h"

namespace GameCore::AI {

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

} // namespace GameCore::AI

namespace GameCore::AI {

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
