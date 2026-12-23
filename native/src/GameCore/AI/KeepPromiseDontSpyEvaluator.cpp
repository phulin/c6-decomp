#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontSpyEvaluator.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;

// Linux XP2 RVA 0x208bef0
GameCore::FixedPoint KeepPromiseDontSpyEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
}

// Linux XP2 RVA 0x2093500
GameCore::FixedPoint KeepPromiseDontSpyEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}

} // namespace GameCore::AI
