#include "FixedPointT.inl"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/OpenBordersEvaluator.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"

#include <algorithm>

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_OPEN_BORDERS;

bool ms_bForceOpenBordersWithHuman = false;

// Linux XP2 RVA 0x208a200
GameCore::FixedPoint OpenBordersEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS,
        DiploActions::ActionScaling::MODERATE, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS,
        DiploActions::ActionScaling::MINOR, true);
    return cost;
}

// Linux XP2 RVA 0x208a2a0
GameCore::FixedPoint OpenBordersEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS);
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS,
        DiploActions::ActionScaling::MODERATE, false);

    if (ms_bForceOpenBordersWithHuman && !owner.IsHuman() && other.IsHuman())
        return std::max(worth + GameCore::FixedPoint{20}, GameCore::FixedPoint{20});

    const auto * map = Context::Globals::GetMap();
    int minDistanceToBorders = -1;
    for (const auto & knownCity : owner.GetTargets().GetKnowledgeBase().GetKnownCities()) {
        if (knownCity.GetOwner() != GameCore::PlayerTypes{other.GetID()}) continue;

        const GameCore::PlotCoord & loc = knownCity.GetLocation();
        for (const GameCore::City::Instance & myCity : owner.GetCities()) {
            if (minDistanceToBorders < 0 ||
                map->GetPlotDistance(loc, myCity.GetLocation()) < minDistanceToBorders) {
                minDistanceToBorders = map->GetPlotDistance(loc, myCity.GetLocation());
            }
        }
    }

    if (minDistanceToBorders > 0 && minDistanceToBorders < 40)
        worth += GameCore::FixedPoint{(40 - minDistanceToBorders) >> 1};
    if (diplo->WantsToBefriend(GameCore::PlayerTypes{other.GetID()}))
        worth += GameCore::FixedPoint{10};
    return worth;
}

} // namespace GameCore::AI
