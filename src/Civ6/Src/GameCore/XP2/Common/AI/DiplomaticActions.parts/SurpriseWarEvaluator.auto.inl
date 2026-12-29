#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/SurpriseWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
namespace GameCore::AI {
inline GameCore::FixedPoint SurpriseWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}
