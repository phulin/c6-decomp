#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class KeepPromiseDontSettleTooNearEvaluator {
public:
    // XP2 declaration 0x208c1f0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208c290
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x208c2e0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2093590
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x20935a0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x20935b0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction);
};

} // namespace xp2::GameCore::AI
