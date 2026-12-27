#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

#include "GameCore/AI/DealDirection.hpp"
#include "GameCore/FixedPoint.hpp"
#include "uint.hpp"

namespace GameCore::AI {

class MakeAllianceEvaluator {
public:
    // XP2 declaration 0x2089720
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2089830
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2089940
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, bool);
    // XP2 declaration 0x2092f10
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2089950
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092f20
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI
