#include "FixedPointT.inl"
#include "GameCore/AI/DiplomaticDelegationEvaluator.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Player/Instance.hpp"

#include <algorithm>

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;

bool ms_bForceDelegationWithHuman = false;
bool ms_bForceDelegationWithAI = false;

// Linux XP2 RVA 0x20881d0
GameCore::FixedPoint DiplomaticDelegationEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION,
        DiploActions::ActionScaling::MINOR, true);
    return cost;
}

// Linux XP2 RVA 0x2088230
GameCore::FixedPoint DiplomaticDelegationEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION);
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION,
        DiploActions::ActionScaling::MINOR, true);

    if ((ms_bForceDelegationWithHuman && !owner.IsHuman() && other.IsHuman()) ||
        (ms_bForceDelegationWithAI && !owner.IsHuman() && !other.IsHuman()))
        return std::max(FixedPoint{20}, worth + FixedPoint{20});

    worth += FixedPoint{
        diplo->WantsToBefriend(GameCore::PlayerTypes{other.GetID()}) ? 20 : 0};
    return worth;
}

} // namespace GameCore::AI
