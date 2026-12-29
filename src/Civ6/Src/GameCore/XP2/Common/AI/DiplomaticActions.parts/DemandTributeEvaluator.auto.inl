#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DemandTributeEvaluator.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
namespace GameCore::AI {
inline void DemandTributeEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void DemandTributeEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DemandTributeEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}
