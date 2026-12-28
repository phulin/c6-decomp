#pragma once
#include "GameCore/AI/ProposeAllianceEvaluator.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.inl"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/AI/DealDirection.hpp"
namespace GameCore::AI {
inline bool ProposeAllianceEvaluator::IsReady(const Player::Instance &,
                                       const Player::Instance &,
                                       bool,
                                       AllianceTypes) {
    return false;
}
}
namespace GameCore::AI {
inline void ProposeAllianceEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint ProposeAllianceEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}
