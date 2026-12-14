#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class DefaultDiplomaticActionEvaluator {
public:
    // XP2 declaration 0x2092340
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x2092360
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x2092370
    static bool IsReady(const GameCore::Player::Instance &, const GameCore::Player::Instance &, bool);
    // XP2 declaration 0x2092380
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2092390
    static void TakeAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x20923a0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction);
};

} // namespace xp2::GameCore::AI
