#include "FixedPointT.inl"
#include "GameCore/AI/DiplomaticEmbassyEvaluator.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Player/Instance.hpp"

#include <algorithm>

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_RESIDENT_EMBASSY;
extern bool ms_bForceDelegationWithHuman;
extern bool ms_bForceDelegationWithAI;

// Linux XP2 RVA 0x20885b0
GameCore::FixedPoint DiplomaticEmbassyEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    auto value = DiploActions::GetActionCost(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY);
    value -= DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY,
        DiploActions::ActionScaling::MINOR, true);
    return value;
}

// Linux XP2 RVA 0x2088610
GameCore::FixedPoint DiplomaticEmbassyEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    auto value = DiploActions::GetActionWorth(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY);
    value += DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY,
        DiploActions::ActionScaling::MINOR, true);

    if ((ms_bForceDelegationWithHuman && !owner.IsHuman() && other.IsHuman()) ||
        (ms_bForceDelegationWithAI && !owner.IsHuman() && !other.IsHuman())) {
        return std::max(GameCore::FixedPoint{20},
                        value + GameCore::FixedPoint{20});
    }
    if (diplo->WantsToBefriend(other.GetID())) value += 20;
    return value;
}

} // namespace GameCore::AI
