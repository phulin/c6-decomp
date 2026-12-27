#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

#include "GameCore/AI/DealDirection.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/WarTypes.hpp"
#include "uint.hpp"

namespace GameCore::AI {

class DeclareWarEvaluator {
public:
    // XP2 declaration 0x2092b70
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes);
    // XP2 declaration 0x2086900
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType);
    // XP2 declaration 0x2086ba0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType);
    // XP2 declaration 0x2086c40
    static void PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2086d70
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType);
    // XP2 declaration 0x2092a30
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI
