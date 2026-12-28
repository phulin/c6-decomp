#pragma once
#include "GameCore/AI/DiplomaticDelegationEvaluator.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
namespace GameCore::AI {
inline void DiplomaticDelegationEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DiplomaticDelegationEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}
