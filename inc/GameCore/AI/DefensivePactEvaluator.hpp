#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

#include "GameCore/AI/DealDirection.hpp"
#include "GameCore/FixedPoint.hpp"
#include "uint.hpp"

namespace GameCore::AI {

class DefensivePactEvaluator {
public:
    // XP2 declaration 0x2087d30
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2087dd0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2087e70
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x20922d0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2087ec0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x20922e0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI
