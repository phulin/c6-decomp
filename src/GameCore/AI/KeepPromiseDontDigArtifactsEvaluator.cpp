#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontDigArtifactsEvaluator.hpp"
#include "au/GameCore/AI/KeepPromiseDontDigArtifactsEvaluator.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2093560
GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}

// Linux XP2 RVA 0x208c190
bool KeepPromiseDontDigArtifactsEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return !other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS, &turnPromiseMade, nullptr, nullptr);
}

// Linux XP2 RVA 0x2093570
void KeepPromiseDontDigArtifactsEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x208c1e0
void KeepPromiseDontDigArtifactsEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x2093580
GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}

} // namespace GameCore::AI
