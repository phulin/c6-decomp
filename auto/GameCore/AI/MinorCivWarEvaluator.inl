#pragma once
#include "GameCore/AI/MinorCivWarEvaluator.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::AI {
inline GameCore::FixedPoint MinorCivWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint MinorCivWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}
