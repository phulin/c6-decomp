#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class JointWarEvaluator {
public:
    // XP2 declaration 0x2088990
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x20889a0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088bb0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2088bc0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2088bd0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction);
    // XP2 declaration 0x20922f0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
};

} // namespace xp2::GameCore::AI
