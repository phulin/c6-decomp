#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontSettleTooNearEvaluator.hpp"
#include "au/GameCore/AI/KeepPromiseDontSettleTooNearEvaluator.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2093590
GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}

// Linux XP2 RVA 0x208c290
bool KeepPromiseDontSettleTooNearEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return !other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME, &turnPromiseMade, nullptr, nullptr);
}

// Linux XP2 RVA 0x20935a0
void KeepPromiseDontSettleTooNearEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x208c2e0
void KeepPromiseDontSettleTooNearEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x20935b0
GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}

} // namespace GameCore::AI
