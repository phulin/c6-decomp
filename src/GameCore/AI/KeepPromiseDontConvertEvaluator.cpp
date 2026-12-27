#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontConvertEvaluator.hpp"
#include "au/GameCore/AI/KeepPromiseDontConvertEvaluator.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2093530
GameCore::FixedPoint KeepPromiseDontConvertEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}

// Linux XP2 RVA 0x208c090
bool KeepPromiseDontConvertEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return !other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES, &turnPromiseMade, nullptr, nullptr);
}

// Linux XP2 RVA 0x2093540
void KeepPromiseDontConvertEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x208c0e0
void KeepPromiseDontConvertEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x2093550
GameCore::FixedPoint KeepPromiseDontConvertEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}

} // namespace GameCore::AI
