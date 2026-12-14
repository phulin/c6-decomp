#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include <vector>

namespace GameCore::AI {

class BeliefAnalysis {
public:
    // XP2 declaration 0x2171790
    void Initialize(GameCore::BeliefTypes belief, const GameCore::Player::Instance * player);
    // XP2 declaration 0x2171f70
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2172130
    BeliefAnalysis();
    // XP2 declaration 0x2172170
    BeliefAnalysis(GameCore::AI::BeliefAnalysis && rhs);
    // XP2 declaration 0x2172270
    void Execute(const uint32_t threadId);
    // XP2 declaration 0x2179550
    ~BeliefAnalysis();
    // XP2 declaration 0x2179f00
    GameCore::BeliefTypes GetBelief() const;
    // XP2 declaration 0x2179f10
    bool IsTaken() const;
    // XP2 declaration 0x2179f20
    GameCore::FixedPoint GetBonus() const;
    // XP2 declaration 0x217a5b0
    GameCore::BeliefClassTypes GetBeliefClass() const;
    // XP2 declaration 0x217a9e0
    GameCore::AI::BeliefAnalysis & operator=(const GameCore::AI::BeliefAnalysis & rhs);
private:
    const GameCore::Player::Instance * m_player;  // 0x0
    GameCore::BeliefTypes m_belief;  // 0x8
    GameCore::BeliefClassTypes m_beliefClass;  // 0xc
    bool m_isTaken;  // 0x10
    GameCore::FixedPoint m_expectedBonusValue;  // 0x14
    std::vector<GameCore::AI::ModifierAnalyzer> m_modAnalyzers;  // 0x18
};

} // namespace GameCore::AI
