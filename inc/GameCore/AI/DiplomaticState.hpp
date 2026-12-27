#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { class Diplomatic; }
namespace GameCore::AI { class StateVector; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/AI/ActionList.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/AI/DiplomaticTransition.hpp"
#include "GameCore/AI/DiplomaticTriggers.hpp"
#include "GameCore/AI/TriggeredTransition.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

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
