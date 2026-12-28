#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontConvertEvaluator.hpp"
#include "au/GameCore/AI/KeepPromiseDontConvertEvaluator.cpp.h"

namespace GameCore::AI {



// Linux XP2 RVA 0x208c090
bool KeepPromiseDontConvertEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return !other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES, &turnPromiseMade, nullptr, nullptr);
}







} // namespace GameCore::AI
