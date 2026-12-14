#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class DenouncementEvaluator {
public:
    // XP2 declaration 0x2088110
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088120
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2088170
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
};

} // namespace xp2::GameCore::AI
