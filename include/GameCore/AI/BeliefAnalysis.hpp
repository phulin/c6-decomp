#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"

namespace GameCore::AI { class BeliefAnalysis; }
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::BeliefAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::BeliefAnalysis&);
}

namespace GameCore::AI {

class BeliefAnalysis {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const BeliefAnalysis&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, BeliefAnalysis&);
public:
    void Initialize(GameCore::BeliefTypes belief, const GameCore::Player::Instance * player);
    // XP2 declaration 0x2171f70
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    BeliefAnalysis() noexcept;
    BeliefAnalysis(GameCore::AI::BeliefAnalysis && rhs) noexcept;
    // XP2 declaration 0x2172270
    void Execute(const uint32_t threadId);
    ~BeliefAnalysis();
    GameCore::BeliefTypes GetBelief() const;
    bool IsTaken() const;
    GameCore::FixedPoint GetBonus() const;
    GameCore::BeliefClassTypes GetBeliefClass() const;
    void setTaken(bool taken) { m_isTaken = taken; }
    void setBonus(GameCore::FixedPoint bonus) { m_expectedBonusValue = bonus; }
    // XP2 declaration 0x217a9e0
    GameCore::AI::BeliefAnalysis & operator=(const GameCore::AI::BeliefAnalysis & rhs);
private:
    const GameCore::Player::Instance * m_player;  // 0x0
    GameCore::BeliefTypes m_belief;  // 0x8
    GameCore::BeliefClassTypes m_beliefClass;  // 0xc
    bool m_isTaken;  // 0x10
    GameCore::FixedPoint m_expectedBonusValue;  // 0x14
    TreeModifierList m_modAnalyzers;  // 0x18
};

} // namespace GameCore::AI
