#pragma once
#include "GameCore/AI/KeepPromiseDontDigArtifactsEvaluator.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::AI {
inline GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}
}
namespace GameCore::AI {
inline void KeepPromiseDontDigArtifactsEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void KeepPromiseDontDigArtifactsEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}
