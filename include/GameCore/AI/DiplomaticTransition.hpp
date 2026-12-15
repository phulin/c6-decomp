#pragma once

#include "XP2/Types.hpp"
#include "Serialization/DiplomaticStream.hpp"
#include <EASTL/vector.h>
#include "GameCore/AI/DiplomaticSupport.hpp"

namespace GameCore::AI {

class DiplomaticTransition {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const DiplomaticTransition&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, DiplomaticTransition&);
    friend class DiplomaticSupport;
public:
    DiplomaticTransition();
    ~DiplomaticTransition();
    void Initialize(int transitionIndex, const GameCore::AI::ActionList & actions);
    void Setup(const GameCore::AI::Diplomatic * ownerDiplomacy, GameCore::PlayerTypes opponent, GameCore::FixedPoint diploScore);
    void EvaluateTransition();
    bool RunTransitionScript();
    bool MustTransition() const;
    int GetStateIndex() const;
    bool WantsTransition() const;
    int GetTransitionIndex() const;
    GameCore::FixedPoint TransitionScore() const;
    GameCore::AI::DiplomaticTransition & operator=(const GameCore::AI::DiplomaticTransition &);
    DiplomaticTransition(const GameCore::AI::DiplomaticTransition &);
private:
    const GameCore::AI::Diplomatic * m_playerDiplomacy{nullptr};  // 0x0
    GameCore::PlayerTypes m_opponentPlayer{-1};  // 0x8
    GameCore::FixedPoint m_currentScore{0};  // 0xc
    int m_transitionIndex{-1};  // 0x10
    String::Basic m_nextState;  // 0x18
    int m_nextStateIndex{-1};  // 0x20
    bool m_hasRequiredMin{false};  // 0x24
    int m_requiredMin{-1};  // 0x28
    bool m_hasRequiredMax{false};  // 0x2c
    int m_requiredMax{-1};  // 0x30
    bool m_hasAllowedMin{false};  // 0x34
    int m_allowedMin{-1};  // 0x38
    bool m_hasAllowedMax{false};  // 0x3c
    int m_allowedMax{-1};  // 0x40
    bool m_mustTransition{false};  // 0x44
    GameCore::FixedPoint m_transitionScore{0};  // 0x48
    int m_throttleTurns{-1};  // 0x4c
    uint32_t m_conditionHash{UINT32_MAX};  // 0x50
    uint32_t m_transitionHash{UINT32_MAX};  // 0x54
    const GameCore::AI::DiplomaticSupport::ConditionFunction * m_condition{nullptr};  // 0x58
    const GameCore::AI::DiplomaticSupport::TransitionFunction * m_transition{nullptr};  // 0x60
    GameCore::AI::ActionList m_transitionActions;  // 0x68
    GameCore::AI::ActionList m_actionsGained;  // 0x88
    GameCore::AI::ActionList m_actionsLost;  // 0xa8
};

} // namespace GameCore::AI
