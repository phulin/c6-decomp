#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontSpyEvaluator.hpp"
#include "au/GameCore/AI/KeepPromiseDontSpyEvaluator.cpp.h"

namespace GameCore::AI {



// Linux XP2 RVA 0x208bf90
bool KeepPromiseDontSpyEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_SPY_ON_ME, &turnPromiseMade, nullptr, nullptr);
}







} // namespace GameCore::AI
