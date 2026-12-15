#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "Serialization/DiplomaticStream.hpp"

#include "GameCore/AI/DiplomaticTransition.hpp"
#include "GameCore/AI/TriggeredTransition.hpp"
#include <EASTL/vector.h>

namespace GameCore::AI {

class DiplomaticState {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const DiplomaticState&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, DiplomaticState&);
    friend class StateVector;
    friend struct Diplomatic;
public:
    bool IsValid() const;
    GameCore::PlayerTypes GetOpponent() const;
    void Activate(bool active);
    bool HasChangedState() const;
    const GameCore::AI::ActionList & GetAllowedActions() const;
    const char * GetStateName() const;
    int GetStateIndex() const;
    GameCore::FixedPoint GetDiplomaticBonus() const;
    const GameCore::AI::ActionList & GetResponseActions() const;
private:
    void ChangeState(int stateIndex, bool fromLoad);
public:
    // XP2 declaration 0x2095280
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    DiplomaticState();
    ~DiplomaticState();
    // XP2 declaration 0x2095de0
    DiplomaticState(GameCore::AI::DiplomaticState && rhs);
    // XP2 declaration 0x2095ef0
    GameCore::AI::DiplomaticState & operator=(GameCore::AI::DiplomaticState && rhs);
    void Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent, bool allowSecondStateChange);
    // XP2 declaration 0x2096140
    void Uninitialize(GameCore::AI::Diplomatic * ownerDiplomacy);
    void InitializeSignals(GameCore::AI::Diplomatic * ownerDiplomacy);
private:
    void UpdateState(GameCore::AI::Diplomatic * ownerDiplomacy);
    void UpdateScore(const GameCore::AI::Diplomatic * ownerDiplomacy);
    // XP2 declaration 0x2096590
    void ImmediateUpdate(GameCore::PlayerTypes opponent);
    void Trigger(GameCore::AI::DiplomaticTriggers trigger);
    GameCore::PlayerTypes m_opponent{-1};  // 0x0
    String::Basic m_stateName;  // 0x8
    int m_stateIndex = -1;  // 0x10
    GameCore::FixedPoint m_diplomaticBonus;  // 0x14
    bool m_isActive = false;  // 0x18
    bool m_isUpdating = false;  // 0x19
    bool m_hasChangedState = false;  // 0x1a
    GameCore::AI::ActionList m_allowedActions;  // 0x20
    GameCore::AI::ActionList m_responseActions;  // 0x40
    GameCore::AI::ActionList m_desiredActions;  // 0x60
    eastl::vector<GameCore::AI::DiplomaticTransition> m_transitions;  // 0x80
    eastl::vector<GameCore::AI::TriggeredTransition> m_triggers;  // 0xa0
    GameCore::PlayerTypes m_owner{-1};  // 0xc0
};

} // namespace GameCore::AI
