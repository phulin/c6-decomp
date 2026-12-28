#pragma once
#include "GameCore/AI/ProposePeaceEvaluator.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.inl"
namespace GameCore::AI {
inline void ProposePeaceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint ProposePeaceEvaluator::EvaluateDeal(const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, unsigned int &, GameCore::AI::DealDirection) {
    return FixedPoint(0);
}
}
