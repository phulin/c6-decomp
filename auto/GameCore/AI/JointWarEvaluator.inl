#pragma once
#include "GameCore/AI/JointWarEvaluator.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
namespace GameCore::AI {
inline GameCore::FixedPoint JointWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}
}
namespace GameCore::AI {
inline void JointWarEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void JointWarEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
