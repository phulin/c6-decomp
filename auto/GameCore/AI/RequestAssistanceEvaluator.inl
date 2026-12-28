#pragma once
#include "GameCore/AI/RequestAssistanceEvaluator.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::AI {
inline void RequestAssistanceEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void RequestAssistanceEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint RequestAssistanceEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}
