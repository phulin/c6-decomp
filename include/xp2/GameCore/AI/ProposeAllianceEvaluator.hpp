#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class ProposeAllianceEvaluator {
public:
    // XP2 declaration 0x2089960
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType);
    // XP2 declaration 0x2089ba0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType);
    // XP2 declaration 0x2089de0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, bool, GameCore::AllianceTypes allianceType);
    // XP2 declaration 0x2089df0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::AllianceTypes allianceType);
    // XP2 declaration 0x2093040
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2093090
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction);
};

} // namespace xp2::GameCore::AI
