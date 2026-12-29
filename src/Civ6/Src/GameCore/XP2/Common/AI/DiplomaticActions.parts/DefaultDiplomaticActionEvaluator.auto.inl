#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DefaultDiplomaticActionEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::AI {
inline GameCore::FixedPoint DefaultDiplomaticActionEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{10};
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DefaultDiplomaticActionEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DefaultDiplomaticActionEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &,
    int &,
    unsigned int &,
    GameCore::AI::DealDirection) {
    return FixedPoint{0};
}
}
namespace GameCore::AI {
inline void DefaultDiplomaticActionEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void DefaultDiplomaticActionEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
