#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

#include "GameCore/AI/DealDirection.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/WarTypes.hpp"
#include "uint.hpp"

namespace GameCore::AI {

class SurpriseWarEvaluator {
public:
    // XP2 declaration 0x20925f0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes warType);
    // XP2 declaration 0x208b840
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType);
    // XP2 declaration 0x208b9c0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType);
    // XP2 declaration 0x208ba50
    static void PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x208bb80
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType);
    // XP2 declaration 0x20924b0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI
