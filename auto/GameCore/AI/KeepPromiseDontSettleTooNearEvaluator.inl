#pragma once
#include "GameCore/AI/KeepPromiseDontSettleTooNearEvaluator.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::AI {
inline GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}
}
namespace GameCore::AI {
inline void KeepPromiseDontSettleTooNearEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void KeepPromiseDontSettleTooNearEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}
