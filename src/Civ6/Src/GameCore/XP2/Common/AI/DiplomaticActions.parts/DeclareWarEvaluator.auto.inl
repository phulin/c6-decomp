#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DeclareWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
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
