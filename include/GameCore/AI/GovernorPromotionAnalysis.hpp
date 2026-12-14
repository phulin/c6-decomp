#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class GovernorPromotionAnalysis {
public:
    // XP2 declaration 0x2116210
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x21168f0
    GovernorPromotionAnalysis();
    // XP2 declaration 0x2116940
    void Initialize(GameCore::GovernorPromotionTypes promotion, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21169f0
    void Evaluate();
    // XP2 declaration 0x2118030
    bool HasGovernor(GameCore::GovernorTypes eGovernor) const;
    // XP2 declaration 0x2119370
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x211a090
    GameCore::AI::GovernorPromotionAnalysis & operator=(GameCore::AI::GovernorPromotionAnalysis &&);
    // XP2 declaration 0x211a0d0
    ~GovernorPromotionAnalysis();
    // XP2 declaration 0x211a520
    GovernorPromotionAnalysis(GameCore::AI::GovernorPromotionAnalysis &&);
    // XP2 declaration 0x211a690
    GameCore::AI::GovernorPromotionAnalysis & operator=(const GameCore::AI::GovernorPromotionAnalysis &);
    // XP2 declaration 0x211a6d0
    GovernorPromotionAnalysis(const GameCore::AI::GovernorPromotionAnalysis &);
private:
    const GameCore::Player::Instance * m_player;  // 0x0
    GameCore::GovernorPromotionTypes m_promotion;  // 0x8
    xp2::Type<"eastl::vector<GameCore::GovernorTypes, eastl::allocator>"> m_forGovernors;  // 0x10
    GameCore::FixedPoint m_value;  // 0x30
};

} // namespace GameCore::AI
