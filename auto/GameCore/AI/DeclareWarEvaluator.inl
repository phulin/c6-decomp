#pragma once
#include "GameCore/AI/DeclareWarEvaluator.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/Diplomatic.hpp"
namespace GameCore::AI {
inline void DeclareWarEvaluator::TakeAction(
    GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & opponent,
    GameCore::WarTypes warType) {
    GameCore::Diplomacy::Manager::SendAction(
        GameCore::Diplomacy::Action::SetWarState::Create(
            owner.GetID(), opponent.GetID(), warType, false));
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DeclareWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes) {
    return 0;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DeclareWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}
