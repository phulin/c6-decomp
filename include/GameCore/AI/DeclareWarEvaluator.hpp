#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

extern bool ms_bForceDeclarWarWithHuman;

class DeclareWarEvaluator {
public:
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType);
    // XP2 declaration 0x2086ba0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType);
    // XP2 declaration 0x2086c40
    static void PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2086d70
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType);
    // XP2 declaration 0x2092a30
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction);
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes);
};

} // namespace GameCore::AI
