#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class RequestAssistanceEvaluator {
public:
    // XP2 declaration 0x208b1d0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208b2e0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208b3d0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x208b420
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092320
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2092330
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction);
};

} // namespace xp2::GameCore::AI
