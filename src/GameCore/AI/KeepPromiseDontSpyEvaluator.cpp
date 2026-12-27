#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontSpyEvaluator.hpp"
#include "au/GameCore/AI/KeepPromiseDontSpyEvaluator.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2093500
GameCore::FixedPoint KeepPromiseDontSpyEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}

// Linux XP2 RVA 0x208bf90
bool KeepPromiseDontSpyEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_SPY_ON_ME, &turnPromiseMade, nullptr, nullptr);
}

// Linux XP2 RVA 0x2093510
void KeepPromiseDontSpyEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x208bfe0
void KeepPromiseDontSpyEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x2093520
GameCore::FixedPoint KeepPromiseDontSpyEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}

} // namespace GameCore::AI
