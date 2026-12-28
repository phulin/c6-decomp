#pragma once
#include "GameCore/AI/GrantInfluenceEvaluator.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::AI {
inline GameCore::FixedPoint GrantInfluenceEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}
}
namespace GameCore::AI {
inline void GrantInfluenceEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint GrantInfluenceEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}
