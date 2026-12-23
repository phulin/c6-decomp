#include "FixedPointT.inl"
#include "GameCore/AI/MakeAllianceEvaluator.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"

#include <algorithm>

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE;

// Linux XP2 RVA 0x2089720
GameCore::FixedPoint MakeAllianceEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(GameCore::PlayerTypes{other.GetID()}))
        return -ValueManager::INVALID_PV;

    const auto & action = INDEX_DIPLOACTION_ALLIANCE;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);

    const int ownRank = diplo->GetThreatRanking(GameCore::PlayerTypes{owner.GetID()});
    const int bestThreat = std::min(
        ownRank, diplo->GetThreatRanking(GameCore::PlayerTypes{other.GetID()}));
    cost -= GameCore::FixedPoint{5 * (diplo->GetNumMajorsMet() - bestThreat + 1)};
    return cost;
}

// Linux XP2 RVA 0x2089830
GameCore::FixedPoint MakeAllianceEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(GameCore::PlayerTypes{other.GetID()}))
        return GameCore::FixedPoint{0};

    const auto & action = INDEX_DIPLOACTION_ALLIANCE;
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(owner, other, diplo, action);
    worth += DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);

    const int ownRank = diplo->GetThreatRanking(GameCore::PlayerTypes{owner.GetID()});
    const int bestThreat = std::min(
        ownRank, diplo->GetThreatRanking(GameCore::PlayerTypes{other.GetID()}));
    worth += GameCore::FixedPoint{5 * (diplo->GetNumMajorsMet() - bestThreat + 1)};
    return worth;
}

} // namespace GameCore::AI
