#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontSettleTooNearEvaluator.hpp"
#include "au/GameCore/AI/KeepPromiseDontSettleTooNearEvaluator.cpp.h"

namespace GameCore::AI {



// Linux XP2 RVA 0x208c290
bool KeepPromiseDontSettleTooNearEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return !other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME, &turnPromiseMade, nullptr, nullptr);
}







} // namespace GameCore::AI
