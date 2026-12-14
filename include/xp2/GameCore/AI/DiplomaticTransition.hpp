#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class DiplomaticTransition {
public:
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
    // XP2 declaration 0x2095bc0
    bool RunTransitionScript();
    // XP2 declaration 0x2096ee0
    bool MustTransition() const;
    // XP2 declaration 0x2096ef0
    int GetStateIndex() const;
    // XP2 declaration 0x2096f00
    bool WantsTransition() const;
    // XP2 declaration 0x2096f60
    int GetTransitionIndex() const;
    // XP2 declaration 0x2096f70
    GameCore::FixedPoint TransitionScore() const;
    // XP2 declaration 0x20985c0
    GameCore::AI::DiplomaticTransition & operator=(const GameCore::AI::DiplomaticTransition &);
    // XP2 declaration 0x2098770
    DiplomaticTransition(const GameCore::AI::DiplomaticTransition &);
private:
    const GameCore::AI::Diplomatic * m_playerDiplomacy;  // 0x0
    GameCore::PlayerTypes m_opponentPlayer;  // 0x8
    GameCore::FixedPoint m_currentScore;  // 0xc
    int m_transitionIndex;  // 0x10
    String::Basic m_nextState;  // 0x18
    int m_nextStateIndex;  // 0x20
    bool m_hasRequiredMin;  // 0x24
    int m_requiredMin;  // 0x28
    bool m_hasRequiredMax;  // 0x2c
    int m_requiredMax;  // 0x30
    bool m_hasAllowedMin;  // 0x34
    int m_allowedMin;  // 0x38
    bool m_hasAllowedMax;  // 0x3c
    int m_allowedMax;  // 0x40
    bool m_mustTransition;  // 0x44
    GameCore::FixedPoint m_transitionScore;  // 0x48
    int m_throttleTurns;  // 0x4c
    uint32_t m_conditionHash;  // 0x50
    uint32_t m_transitionHash;  // 0x54
    const xp2::Type<"GameCore::AI::DiplomaticSupport::ConditionFunction"> * m_condition;  // 0x58
    const xp2::Type<"GameCore::AI::DiplomaticSupport::TransitionFunction"> * m_transition;  // 0x60
    GameCore::AI::ActionList m_transitionActions;  // 0x68
    GameCore::AI::ActionList m_actionsGained;  // 0x88
    GameCore::AI::ActionList m_actionsLost;  // 0xa8
};

} // namespace xp2::GameCore::AI
