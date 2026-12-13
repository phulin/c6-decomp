#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticState
namespace GameCore::AI {
class DiplomaticState {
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
    GameCore::PlayerTypes m_opponent;  // offset 0x0
    String::Basic m_stateName;  // offset 0x8
    int m_stateIndex;  // offset 0x10
    GameCore::FixedPoint m_diplomaticBonus;  // offset 0x14
    bool m_isActive;  // offset 0x18
    bool m_isUpdating;  // offset 0x19
    bool m_hasChangedState;  // offset 0x1a
    GameCore::AI::ActionList m_allowedActions;  // offset 0x20
    GameCore::AI::ActionList m_responseActions;  // offset 0x40
    GameCore::AI::ActionList m_desiredActions;  // offset 0x60
    eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator> m_transitions;  // offset 0x80
    eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator> m_triggers;  // offset 0xa0
    GameCore::PlayerTypes m_owner;  // offset 0xc0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticTransition
namespace GameCore::AI {
class DiplomaticTransition {
public:
    // XP2 declaration 0x20985c0
    GameCore::AI::DiplomaticTransition & operator=(const GameCore::AI::DiplomaticTransition &);
    // XP2 declaration 0x2098770
    DiplomaticTransition(const GameCore::AI::DiplomaticTransition &);
    // XP2 declaration 0x2095400
    DiplomaticTransition();
    // XP2 declaration 0x20954f0
    ~DiplomaticTransition();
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
    // No separate body
    const char * GetState() const;
    // XP2 declaration 0x2096f60
    int GetTransitionIndex() const;
    // XP2 declaration 0x2096ef0
    int GetStateIndex() const;
    // XP2 declaration 0x2095bc0
    bool RunTransitionScript();
private:
    const GameCore::AI::Diplomatic * m_playerDiplomacy;  // offset 0x0
    GameCore::PlayerTypes m_opponentPlayer;  // offset 0x8
    GameCore::FixedPoint m_currentScore;  // offset 0xc
    int m_transitionIndex;  // offset 0x10
    String::Basic m_nextState;  // offset 0x18
    int m_nextStateIndex;  // offset 0x20
    bool m_hasRequiredMin;  // offset 0x24
    int m_requiredMin;  // offset 0x28
    bool m_hasRequiredMax;  // offset 0x2c
    int m_requiredMax;  // offset 0x30
    bool m_hasAllowedMin;  // offset 0x34
    int m_allowedMin;  // offset 0x38
    bool m_hasAllowedMax;  // offset 0x3c
    int m_allowedMax;  // offset 0x40
    bool m_mustTransition;  // offset 0x44
    GameCore::FixedPoint m_transitionScore;  // offset 0x48
    int m_throttleTurns;  // offset 0x4c
    uint32 m_conditionHash;  // offset 0x50
    uint32 m_transitionHash;  // offset 0x54
    const GameCore::AI::DiplomaticSupport::ConditionFunction * m_condition;  // offset 0x58
    const GameCore::AI::DiplomaticSupport::TransitionFunction * m_transition;  // offset 0x60
    GameCore::AI::ActionList m_transitionActions;  // offset 0x68
    GameCore::AI::ActionList m_actionsGained;  // offset 0x88
    GameCore::AI::ActionList m_actionsLost;  // offset 0xa8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::StateVector
namespace GameCore::AI {
class StateVector : public Platform::Job {
public:
    // XP2 declaration 0x2076640
    // XP2 declaration 0x20974c0
    virtual ~StateVector();  // virtual slot 0
    // XP2 declaration 0x2076720
    GameCore::AI::StateVector & operator=(GameCore::AI::StateVector &&);
    // XP2 declaration 0x2096650
    StateVector();
    // XP2 declaration 0x20966a0
    void Initialize(int numPlayers);
    // XP2 declaration 0x206d4b0
    void Uninitialize();
    // XP2 declaration 0x20966b0
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
    // No separate body
    bool IsReady() const;
    // XP2 declaration 0x2082590
    void ResetTurn();
    // XP2 declaration 0x20953b0
    AutoVariableString toString() const;
private:
    using DiploStateVector = Types::InlineVector<GameCore::AI::DiplomaticState, MAX_PLAYERS>;
    using iterator = Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64, 1, 0> >::iterator;
    using const_iterator = Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64, 1, 0> >::const_iterator;
public:
    // XP2 declaration 0x206c510
    GameCore::AI::StateVector::iterator begin();
    // No separate body
    GameCore::AI::StateVector::const_iterator begin() const;
    // XP2 declaration 0x206c520
    GameCore::AI::StateVector::iterator end();
    // No separate body
    GameCore::AI::StateVector::const_iterator end() const;
    // XP2 declaration 0x206d450
    GameCore::AI::DiplomaticState & operator[](int i);
    // XP2 declaration 0x206d930
    const GameCore::AI::DiplomaticState & operator[](int i) const;
private:
    GameCore::AI::StateVector::DiploStateVector m_states;  // offset 0x28
    bool m_isUpdated;  // offset 0x3250
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TriggeredTransition
namespace GameCore::AI {
class TriggeredTransition {
public:
    // XP2 declaration 0x2098be0
    ~TriggeredTransition();
    // XP2 declaration 0x2098c60
    GameCore::AI::TriggeredTransition & operator=(const GameCore::AI::TriggeredTransition &);
    // XP2 declaration 0x2098d80
    TriggeredTransition(const GameCore::AI::TriggeredTransition &);
    // XP2 declaration 0x209a3a0
    GameCore::AI::TriggeredTransition & operator=(GameCore::AI::TriggeredTransition &&);
    // XP2 declaration 0x209a470
    TriggeredTransition(GameCore::AI::TriggeredTransition &&);
    // XP2 declaration 0x2095c20
    TriggeredTransition();
    // XP2 declaration 0x2095c40
    void Initialize(const GameCore::Definition::DiplomaticTriggeredTransition * trigger);
    // XP2 declaration 0x2096fc0
    int Next() const;
    // XP2 declaration 0x2096fb0
    GameCore::AI::DiplomaticTriggers Trigger() const;
    String::Basic m_nextStateName;  // offset 0x0
    int m_nextStateIndex;  // offset 0x8
    GameCore::AI::DiplomaticTriggers m_trigger;  // offset 0xc
};
}
#endif // XP2 scaffold
