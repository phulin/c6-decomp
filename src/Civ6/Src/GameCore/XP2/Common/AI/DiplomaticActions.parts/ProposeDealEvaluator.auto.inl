#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ProposeDealEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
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
