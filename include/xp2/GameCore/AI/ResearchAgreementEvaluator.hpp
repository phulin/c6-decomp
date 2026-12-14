#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class ResearchAgreementEvaluator {
public:
    // XP2 declaration 0x208a590
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208a630
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208a6d0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x208a6e0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x208a6f0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction);
    // XP2 declaration 0x2092310
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
};

} // namespace xp2::GameCore::AI
