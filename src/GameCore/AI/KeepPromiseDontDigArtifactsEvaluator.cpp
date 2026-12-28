#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontDigArtifactsEvaluator.hpp"
#include "au/GameCore/AI/KeepPromiseDontDigArtifactsEvaluator.cpp.h"

namespace GameCore::AI {



// Linux XP2 RVA 0x208c190
bool KeepPromiseDontDigArtifactsEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return !other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS, &turnPromiseMade, nullptr, nullptr);
}







} // namespace GameCore::AI
