#pragma once
#include "GameCore/AI/ProposeDealEvaluator.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/AI/Diplomatic.hpp"
namespace GameCore::AI {
inline GameCore::FixedPoint ProposeDealEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &,
    int &,
    unsigned int &,
    GameCore::AI::DealDirection) {
    return FixedPoint(0);
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint ProposeDealEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint(0);
}
}
namespace GameCore::AI {
inline void ProposeDealEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
