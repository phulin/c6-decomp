#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

class DenouncementEvaluator {
public:
    // XP2 declaration 0x2088110
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088120
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2088170
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
};

} // namespace GameCore::AI
