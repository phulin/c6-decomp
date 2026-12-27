#pragma once
#include "GameCore/AI/SurpriseWarEvaluator.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::AI {
inline void SurpriseWarEvaluator::TakeAction(
    GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & opponent,
    GameCore::WarTypes) {
    GameCore::Diplomacy::Manager::SendAction(
        GameCore::Diplomacy::Action::SetWarState::Create(
            owner.GetID(), opponent.GetID(),
            GameCore::WarTypes::SURPRISE_WAR, false));
}
}
