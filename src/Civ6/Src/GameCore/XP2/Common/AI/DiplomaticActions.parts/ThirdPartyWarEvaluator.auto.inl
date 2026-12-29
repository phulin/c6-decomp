#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ThirdPartyWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::AI {
inline GameCore::FixedPoint ThirdPartyWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}
}
namespace GameCore::AI {
inline void ThirdPartyWarEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void ThirdPartyWarEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
