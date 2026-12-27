#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

#include "GameCore/AI/DealDirection.hpp"
#include "GameCore/FixedPoint.hpp"
#include "uint.hpp"

namespace GameCore::AI {

class DeclareFriendEvaluator {
public:
    // XP2 declaration 0x2086450
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2086640
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x20867d0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped);
    // XP2 declaration 0x2092f30
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2086890
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092f40
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI
