#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

#include "GameCore/AI/DealDirection.hpp"
#include "GameCore/FixedPoint.hpp"
#include "uint.hpp"

namespace GameCore::AI {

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
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI
