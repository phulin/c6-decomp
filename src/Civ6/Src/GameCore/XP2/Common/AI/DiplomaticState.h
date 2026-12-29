#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::AI {

using ActionList = eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>;

enum class DiplomaticTriggers : int { NO_TRIGGER = -1, GO_TO_WAR = 0, MAKE_PEACE = 1, DENOUNCE = 2, DENOUNCE_EXPIRES = 3, DECLARE_FRIENDSHIP = 4, DECLARE_FRIENDSHIP_EXPIRES = 5, DECLARE_ALLIANCE = 6, LEAVE_ALLIANCE = 7, };

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticSupport.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::AI { class DiplomaticTransition; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::DiplomaticTransition &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::DiplomaticTransition &);
}

namespace GameCore::AI {

class DiplomaticTransition {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::DiplomaticTransition &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::DiplomaticTransition &);
    friend class DiplomaticSupport;
    const GameCore::AI::Diplomatic * m_playerDiplomacy;
    GameCore::PlayerTypes m_opponentPlayer;
    GameCore::FixedPoint m_currentScore;
    int m_transitionIndex;
    ::String::Basic m_nextState;
    int m_nextStateIndex;
    bool m_hasRequiredMin;
    int m_requiredMin;
    bool m_hasRequiredMax;
    int m_requiredMax;
    bool m_hasAllowedMin;
    int m_allowedMin;
    bool m_hasAllowedMax;
    int m_allowedMax;
    bool m_mustTransition;
    GameCore::FixedPoint m_transitionScore;
    int m_throttleTurns;
    uint32 m_conditionHash;
    uint32 m_transitionHash;
    const GameCore::AI::DiplomaticSupport::ConditionFunction * m_condition;
    const GameCore::AI::DiplomaticSupport::TransitionFunction * m_transition;
    GameCore::AI::ActionList m_transitionActions;
    GameCore::AI::ActionList m_actionsGained;
    GameCore::AI::ActionList m_actionsLost;
public:
    // XP2 declaration 0x2095400
    DiplomaticTransition();
    // XP2 declaration 0x20954f0
    ~DiplomaticTransition() = default;
    // XP2 declaration 0x2095530
    void Initialize(int transitionIndex, const GameCore::AI::ActionList & actions);
    // XP2 declaration 0x2095910
    void Setup(const GameCore::AI::Diplomatic * ownerDiplomacy, GameCore::PlayerTypes opponent, GameCore::FixedPoint diploScore);
    // XP2 declaration 0x2095930
    void EvaluateTransition();
    // XP2 declaration 0x2096ee0
    bool MustTransition() const;
    // XP2 declaration 0x2096f00
    bool WantsTransition() const;
    // XP2 declaration 0x2096f70
    GameCore::FixedPoint TransitionScore() const;
    const char * GetState() const;
    // XP2 declaration 0x2096f60
    int GetTransitionIndex() const;
    // XP2 declaration 0x2096ef0
    int GetStateIndex() const;
    // XP2 declaration 0x2095bc0
    bool RunTransitionScript();
};

} // namespace GameCore::AI

namespace GameCore::Definition { class DiplomaticTriggeredTransition; }

namespace GameCore::AI {

class TriggeredTransition {
public:
    ::String::Basic m_nextStateName;
    int m_nextStateIndex;
    GameCore::AI::DiplomaticTriggers m_trigger;
    // XP2 declaration 0x2095c20
    TriggeredTransition();
    // XP2 declaration 0x2095c40
    void Initialize(const GameCore::Definition::DiplomaticTriggeredTransition * trigger);
    // XP2 declaration 0x2096fc0
    int Next() const;
    // XP2 declaration 0x2096fb0
    GameCore::AI::DiplomaticTriggers Trigger() const;
};

} // namespace GameCore::AI

class AutoVariableString;
namespace GameCore::AI { class Diplomatic; }
namespace GameCore::AI { class StateVector; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI { class DiplomaticState; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::DiplomaticState &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::DiplomaticState &);
}

namespace GameCore::AI {

class DiplomaticState {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::DiplomaticState &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::DiplomaticState &);
    friend class Diplomatic;
    friend class StateVector;
    GameCore::PlayerTypes m_opponent;
    ::String::Basic m_stateName;
    int m_stateIndex;
    GameCore::FixedPoint m_diplomaticBonus;
    bool m_isActive;
    bool m_isUpdating;
    bool m_hasChangedState;
    GameCore::AI::ActionList m_allowedActions;
    GameCore::AI::ActionList m_responseActions;
    GameCore::AI::ActionList m_desiredActions;
    eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator> m_transitions;
    eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator> m_triggers;
    GameCore::PlayerTypes m_owner;
public:
    // XP2 declaration 0x2095c90
    DiplomaticState();
    // XP2 declaration 0x2095d70
    ~DiplomaticState();
    // XP2 declaration 0x2095de0
    DiplomaticState(GameCore::AI::DiplomaticState && rhs);
    // XP2 declaration 0x2095ef0
    GameCore::AI::DiplomaticState & operator=(GameCore::AI::DiplomaticState && rhs);
    // XP2 declaration 0x2096040
    void Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent, bool allowSecondStateChange);
    // XP2 declaration 0x2096140
    void Uninitialize(GameCore::AI::Diplomatic * ownerDiplomacy);
    // XP2 declaration 0x206d8f0
    void Activate(bool active);
    // XP2 declaration 0x206d8d0
    bool IsValid() const;
    // XP2 declaration 0x206d8e0
    GameCore::PlayerTypes GetOpponent() const;
    // XP2 declaration 0x206df60
    const char * GetStateName() const;
    // XP2 declaration 0x206df70
    int GetStateIndex() const;
    // XP2 declaration 0x206e000
    GameCore::FixedPoint GetDiplomaticBonus() const;
    // XP2 declaration 0x206d940
    bool HasChangedState() const;
    // XP2 declaration 0x20961c0
    void InitializeSignals(GameCore::AI::Diplomatic * ownerDiplomacy);
    // XP2 declaration 0x206d950
    const GameCore::AI::ActionList & GetAllowedActions() const;
    // XP2 declaration 0x206f940
    const GameCore::AI::ActionList & GetResponseActions() const;
    // XP2 declaration 0x2095280
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x20964f0
    void UpdateScore(const GameCore::AI::Diplomatic * ownerDiplomacy);
    // XP2 declaration 0x20961d0
    void UpdateState(GameCore::AI::Diplomatic * ownerDiplomacy);
    // XP2 declaration 0x2096590
    void ImmediateUpdate(GameCore::PlayerTypes opponent);
    // XP2 declaration 0x20965d0
    void Trigger(GameCore::AI::DiplomaticTriggers trigger);
    // XP2 declaration 0x2094e90
    void ChangeState(int stateIndex, bool fromLoad);
};

} // namespace GameCore::AI

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI { class StateVector; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::StateVector &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::StateVector &);
}

namespace GameCore::AI {

class StateVector : public ::Platform::Job {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::StateVector &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::StateVector &);
    using DiploStateVector = ::Types::Vector<GameCore::AI::DiplomaticState, ::Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64, 1, 0> >;
    using iterator = ::Types::Vector<GameCore::AI::DiplomaticState, ::Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64, 1, 0> >::iterator;
    using const_iterator = ::Types::Vector<GameCore::AI::DiplomaticState, ::Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64, 1, 0> >::const_iterator;
    GameCore::AI::StateVector::DiploStateVector m_states;
    bool m_isUpdated;
public:
    // XP2 declaration 0x2096650
    StateVector();
    // XP2 declaration 0x20966a0
    void Initialize(int numPlayers);
    // XP2 declaration 0x206d4b0
    void Uninitialize();
    // XP2 declaration 0x20966b0
    virtual void Execute(const uint32 nThreadID);
    bool IsReady() const;
    // XP2 declaration 0x2082590
    void ResetTurn();
    // XP2 declaration 0x20953b0
    AutoVariableString toString() const;
    // XP2 declaration 0x206c510
    GameCore::AI::StateVector::iterator begin();
    GameCore::AI::StateVector::const_iterator begin() const;
    // XP2 declaration 0x206c520
    GameCore::AI::StateVector::iterator end();
    GameCore::AI::StateVector::const_iterator end() const;
    // XP2 declaration 0x206d450
    GameCore::AI::DiplomaticState & operator[](int i);
    // XP2 declaration 0x206d930
    const GameCore::AI::DiplomaticState & operator[](int i) const;
};

} // namespace GameCore::AI

inline bool GameCore::AI::DiplomaticTransition::MustTransition() const {
    return m_mustTransition;
}
inline int GameCore::AI::DiplomaticTransition::GetStateIndex() const {
    return m_nextStateIndex;
}
inline int GameCore::AI::DiplomaticTransition::GetTransitionIndex() const {
    return m_transitionIndex;
}

namespace GameCore::AI {
inline bool DiplomaticTransition::WantsTransition() const {
    return m_transitionScore > FixedPoint{0};
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DiplomaticTransition::TransitionScore() const {
    return m_transitionScore;
}
}
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.h"
inline int GameCore::AI::TriggeredTransition::Next() const {
    return m_nextStateIndex;
}

namespace GameCore::AI {
inline GameCore::AI::DiplomaticTriggers TriggeredTransition::Trigger() const {
    return m_trigger;
}
}
namespace GameCore::AI {
inline TriggeredTransition::TriggeredTransition()
    : m_nextStateIndex(-1), m_trigger(static_cast<DiplomaticTriggers>(-1)) {}
}

namespace GameCore::AI {

// Linux XP2 RVA 0x206d950
inline const GameCore::AI::ActionList & DiplomaticState::GetAllowedActions() const {
    return m_allowedActions;
}

} // namespace GameCore::AI

inline bool GameCore::AI::DiplomaticState::IsValid() const {
    return m_isActive;
}
inline void GameCore::AI::DiplomaticState::Activate(bool active) {
    this->m_isActive = active;
}
inline bool GameCore::AI::DiplomaticState::HasChangedState() const {
    return m_hasChangedState;
}
inline int GameCore::AI::DiplomaticState::GetStateIndex() const {
    return m_stateIndex;
}
namespace GameCore::AI {
inline GameCore::PlayerTypes DiplomaticState::GetOpponent() const { return m_opponent; }
}
namespace GameCore::AI {
inline const char * DiplomaticState::GetStateName() const {
    return m_stateName.c_str();
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DiplomaticState::GetDiplomaticBonus() const {
    return m_diplomaticBonus;
}
}
namespace GameCore::AI {
inline const GameCore::AI::ActionList & DiplomaticState::GetResponseActions() const {
    return m_responseActions;
}
}

inline void GameCore::AI::StateVector::ResetTurn() {
    this->m_isUpdated = false;
}
namespace GameCore::AI {
inline GameCore::AI::StateVector::iterator StateVector::begin() {
    return m_states.begin();
}
}
namespace GameCore::AI {
inline GameCore::AI::StateVector::iterator StateVector::end() {
    return m_states.end();
}
}
namespace GameCore::AI {
inline void StateVector::Uninitialize() {
    m_states.clear();
    m_isUpdated = false;
}
}
#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x206d450
inline GameCore::AI::DiplomaticState & StateVector::operator[](int i) {
    return m_states[i];
}

// Linux XP2 RVA 0x206d930
inline const GameCore::AI::DiplomaticState & StateVector::operator[](int i) const {
    return m_states[i];
}

} // namespace GameCore::AI
