#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class SurpriseWarEvaluator {
public:
    // XP2 declaration 0x208b840
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType);
    // XP2 declaration 0x208b9c0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType);
    // XP2 declaration 0x208ba50
    static void PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x208bb80
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType);
    // XP2 declaration 0x20924b0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction);
    // XP2 declaration 0x20925f0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes warType);
};

} // namespace xp2::GameCore::AI
