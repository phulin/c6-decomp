#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontConvertEvaluator.hpp"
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

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontDigArtifactsEvaluator.hpp"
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

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontSettleTooNearEvaluator.hpp"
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

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontSpyEvaluator.hpp"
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
