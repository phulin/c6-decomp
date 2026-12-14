#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

#include "GameCore/AI/DiplomaticTransition.hpp"
#include "GameCore/AI/TriggeredTransition.hpp"
#include <EASTL/vector.h>

namespace GameCore::AI {

class DiplomaticState {
public:
    // XP2 declaration 0x206d8d0
    bool IsValid() const;
    // XP2 declaration 0x206d8e0
    GameCore::PlayerTypes GetOpponent() const;
    // XP2 declaration 0x206d8f0
    void Activate(bool active);
    // XP2 declaration 0x206d940
    bool HasChangedState() const;
    // XP2 declaration 0x206d950
    const GameCore::AI::ActionList & GetAllowedActions() const;
    // XP2 declaration 0x206df60
    const char * GetStateName() const;
    // XP2 declaration 0x206df70
    int GetStateIndex() const;
    // XP2 declaration 0x206e000
    GameCore::FixedPoint GetDiplomaticBonus() const;
    // XP2 declaration 0x206f940
    const GameCore::AI::ActionList & GetResponseActions() const;
private:
    // XP2 declaration 0x2094e90
    void ChangeState(int stateIndex, bool fromLoad);
public:
    // XP2 declaration 0x2095280
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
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
    // XP2 declaration 0x20961c0
    void InitializeSignals(GameCore::AI::Diplomatic * ownerDiplomacy);
private:
    // XP2 declaration 0x20961d0
    void UpdateState(GameCore::AI::Diplomatic * ownerDiplomacy);
    // XP2 declaration 0x20964f0
    void UpdateScore(const GameCore::AI::Diplomatic * ownerDiplomacy);
    // XP2 declaration 0x2096590
    void ImmediateUpdate(GameCore::PlayerTypes opponent);
    // XP2 declaration 0x20965d0
    void Trigger(GameCore::AI::DiplomaticTriggers trigger);
    GameCore::PlayerTypes m_opponent;  // 0x0
    String::Basic m_stateName;  // 0x8
    int m_stateIndex;  // 0x10
    GameCore::FixedPoint m_diplomaticBonus;  // 0x14
    bool m_isActive;  // 0x18
    bool m_isUpdating;  // 0x19
    bool m_hasChangedState;  // 0x1a
    GameCore::AI::ActionList m_allowedActions;  // 0x20
    GameCore::AI::ActionList m_responseActions;  // 0x40
    GameCore::AI::ActionList m_desiredActions;  // 0x60
    eastl::vector<GameCore::AI::DiplomaticTransition> m_transitions;  // 0x80
    eastl::vector<GameCore::AI::TriggeredTransition> m_triggers;  // 0xa0
    GameCore::PlayerTypes m_owner;  // 0xc0
};

} // namespace GameCore::AI
