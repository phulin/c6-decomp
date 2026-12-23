#include "FixedPointT.inl"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/DeclareFriendEvaluator.hpp"
#include "GameCore/AI/DemandTributeEvaluator.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticDelegationEvaluator.hpp"
#include "GameCore/AI/DiplomaticEmbassyEvaluator.hpp"
#include "GameCore/AI/KeepPromiseDontConvertEvaluator.hpp"
#include "GameCore/AI/KeepPromiseDontDigArtifactsEvaluator.hpp"
#include "GameCore/AI/KeepPromiseDontSettleTooNearEvaluator.hpp"
#include "GameCore/AI/KeepPromiseDontSpyEvaluator.hpp"
#include "GameCore/AI/MakeAllianceEvaluator.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/OpenBordersEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ThirdPartyWarEvaluator.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include <algorithm>
#include <cmath>

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI::DiploActions {

// Linux XP2 RVA 0x20844d0
GameCore::FixedPoint GetActionCost(const GameCore::Player::Instance & a,
                                  const GameCore::Player::Instance & b,
                                  const GameCore::AI::Diplomatic * diplo,
                                  GameCore::AI::DiplomaticActions action) {
    FixedPoint cost{0};
    const int stateIndex = diplo->GetDiplomaticStateIndex(PlayerTypes{b.GetID()});
    if (stateIndex < 0) return FixedPoint{10000};

    auto actionFavorability = diplo->GetActionDesirability(action);
    if (actionFavorability == DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(PlayerTypes{b.GetID()}, action);
    const auto & stateDef = Definitions::GetDiplomaticStateDefinitions().At(
        static_cast<unsigned>(stateIndex));
    for (const auto * const & stateAction : stateDef->GetValidActions()) {
        if (!stateAction || !stateAction->GetDiplomaticActionReference()) continue;
        if (stateAction->GetDiplomaticActionReference()->GetCollectionIndex() !=
            static_cast<unsigned>(action))
            continue;

        cost = stateAction->GetCost();
        if (actionFavorability == DiplomaticPreference::FAVORED) {
            FixedPoint zero{0};
            cost = zero < cost ? zero : cost;
        } else if (actionFavorability == DiplomaticPreference::DISFAVORED) {
            FixedPoint zero{0};
            cost = cost < zero ? zero : cost;
        }
        auto payment = ValueManager::NormalizeYields(
            FixedPoint{Rules::Economic::Get().GetDiplomaticActionCost(
                stateAction->GetDiplomaticActionReference()->GetDiplomaticActionTypeHash())},
            YIELD_GOLD, &a);
        if (actionFavorability == DiplomaticPreference::DISFAVORED) {
            FixedPoint zero{0};
            payment = payment < zero ? zero : payment;
        } else if (actionFavorability == DiplomaticPreference::FAVORED) {
            FixedPoint zero{0};
            payment = zero < payment ? zero : payment;
        }
        cost -= payment;
    }
    return cost;
}

// Linux XP2 RVA 0x2084750
GameCore::FixedPoint GetActionWorth(const GameCore::Player::Instance & a,
                                   const GameCore::Player::Instance & b,
                                   const GameCore::AI::Diplomatic * diplo,
                                   GameCore::AI::DiplomaticActions action) {
    FixedPoint worth{0};
    const int stateIndex = diplo->GetDiplomaticStateIndex(PlayerTypes{b.GetID()});
    if (stateIndex < 0) return FixedPoint{10000};

    auto actionFavorability = diplo->GetActionDesirability(action);
    if (actionFavorability == DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(PlayerTypes{b.GetID()}, action);
    const auto & stateDef = Definitions::GetDiplomaticStateDefinitions().At(
        static_cast<unsigned>(stateIndex));
    for (const auto * const & stateAction : stateDef->GetValidActions()) {
        if (!stateAction || !stateAction->GetDiplomaticActionReference()) continue;
        if (stateAction->GetDiplomaticActionReference()->GetCollectionIndex() !=
            static_cast<unsigned>(action))
            continue;

        worth = stateAction->GetWorth();
        if (actionFavorability == DiplomaticPreference::FAVORED) {
            FixedPoint zero{0};
            worth = worth < zero ? zero : worth;
        } else if (actionFavorability == DiplomaticPreference::DISFAVORED) {
            FixedPoint zero{0};
            worth = zero < worth ? zero : worth;
        }
        auto payment = ValueManager::NormalizeYields(
            FixedPoint{Rules::Economic::Get().GetDiplomaticActionCost(
                stateAction->GetDiplomaticActionReference()->GetDiplomaticActionTypeHash())},
            YIELD_GOLD, &a);
        if (actionFavorability == DiplomaticPreference::FAVORED) {
            FixedPoint zero{0};
            payment = zero < payment ? zero : payment;
        } else if (actionFavorability == DiplomaticPreference::DISFAVORED) {
            FixedPoint zero{0};
            payment = payment < zero ? zero : payment;
        }
        worth -= payment;
    }
    worth += diplo->GetPartnerActionWorth(PlayerTypes{b.GetID()}, action);
    return worth;
}

// Linux XP2 RVA 0x20849e0
GameCore::FixedPoint GetThreatValue(const GameCore::Player::Instance &,
                                   const GameCore::Player::Instance & b,
                                   const GameCore::AI::Diplomatic * diplo,
                                   GameCore::AI::DiplomaticActions action,
                                   GameCore::AI::DiploActions::ActionScaling scaling,
                                   bool isPositive) {
    auto actionFavorability = diplo->GetActionDesirability(action);
    if (actionFavorability == DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(PlayerTypes{b.GetID()}, action);
    if ((actionFavorability == DiplomaticPreference::FAVORED && !isPositive) ||
        (actionFavorability == DiplomaticPreference::DISFAVORED && isPositive))
        return FixedPoint{0};

    FixedPoint threat = diplo->GetThreatValue(PlayerTypes{b.GetID()});
    if (threat == FixedPoint{0}) return FixedPoint{0};

    const int ranking = diplo->GetThreatRanking(PlayerTypes{b.GetID()});
    const int numMajorsTotal = diplo->GetNumMajorsMet();
    int cutoff = 1;
    FixedPoint maxThreatValue{0};
    FixedPoint threatValue{0};
    switch (scaling) {
    case ActionScaling::MINOR:
        cutoff = static_cast<int>(std::ceil(numMajorsTotal * 0.25f));
        maxThreatValue = 10;
        break;
    case ActionScaling::MODERATE:
        cutoff = static_cast<int>(std::ceil(numMajorsTotal * 0.5f));
        maxThreatValue = 20;
        break;
    case ActionScaling::MAJOR:
        cutoff = numMajorsTotal;
        maxThreatValue = 40;
        break;
    }
    if (cutoff >= ranking)
        threatValue = maxThreatValue * FixedPoint{cutoff + 1 - ranking} / FixedPoint{cutoff};
    if (!isPositive) threatValue *= FixedPoint{-1};
    return threatValue;
}

// Linux XP2 RVA 0x2084be0
GameCore::FixedPoint GetTrustValue(const GameCore::Player::Instance &,
                                  const GameCore::Player::Instance & b,
                                  const GameCore::AI::Diplomatic * diplo,
                                  GameCore::AI::DiplomaticActions action,
                                  GameCore::AI::DiploActions::ActionScaling scaling,
                                  bool isPositive) {
    FixedPoint baseTrust = diplo->GetTrustValue(PlayerTypes{b.GetID()});
    auto actionFavorability = diplo->GetActionDesirability(action);
    if (actionFavorability == DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(PlayerTypes{b.GetID()}, action);
    if ((baseTrust > FixedPoint{0}) == isPositive) {
        if (actionFavorability == DiplomaticPreference::DISFAVORED) return FixedPoint{0};
    } else if (actionFavorability == DiplomaticPreference::FAVORED) {
        return FixedPoint{0};
    }

    FixedPoint scaleValue{
        scaling == ActionScaling::MINOR ? 10 : scaling == ActionScaling::MODERATE ? 20 : 40};
    auto trustValue = baseTrust * FixedPoint{0.02f} * scaleValue;
    trustValue = std::max(trustValue, -scaleValue);
    trustValue = std::min(trustValue, scaleValue);
    if (!isPositive) trustValue *= FixedPoint{-1};
    return trustValue;
}

} // namespace GameCore::AI::DiploActions

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
extern DiplomaticActions INDEX_DIPLOACTION_DEMAND_TRIBUTE;
extern DiplomaticActions INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
extern DiplomaticActions INDEX_DIPLOACTION_OPEN_BORDERS;
extern DiplomaticActions INDEX_DIPLOACTION_RESIDENT_EMBASSY;
extern DiplomaticActions INDEX_DIPLOACTION_THIRD_PARTY_WAR;

bool ms_bForceDelegationWithHuman = false;
bool ms_bForceDelegationWithAI = false;

// Linux XP2 RVA 0x2086450
GameCore::FixedPoint DeclareFriendEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(GameCore::PlayerTypes{other.GetID()}))
        return -ValueManager::INVALID_PV;

    const auto & action = INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    cost -= GameCore::FixedPoint(
        diplo->WantsToBefriend(GameCore::PlayerTypes{other.GetID()}) ? 20 : 0);

    if (owner.GetMilitaryAI().HasOperationAgainst(
            GameCore::PlayerTypes{other.GetID()}, false, 0,
            GameCore::AI::Operation::OP_NO_POSITION))
        cost += GameCore::FixedPoint(30);

    for (const GameCore::PlayerTypes & majorCivId :
         GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (owner.GetDiplomacy().IsAtWarWith(majorCivId))
            cost -= GameCore::FixedPoint(5);
    }
    return cost;
}

// Linux XP2 RVA 0x2086640
GameCore::FixedPoint DeclareFriendEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(GameCore::PlayerTypes{other.GetID()}))
        return GameCore::FixedPoint(0);

    const auto & action = INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(owner, other, diplo, action);
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, false);
    worth += DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    worth += GameCore::FixedPoint(
        diplo->WantsToBefriend(GameCore::PlayerTypes{other.GetID()}) ? 20 : 0);

    for (const GameCore::PlayerTypes & majorCivId :
         GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (owner.GetDiplomacy().IsAtWarWith(majorCivId))
            worth += GameCore::FixedPoint(20);
    }
    return worth;
}

// Linux XP2 RVA 0x2087ed0
GameCore::FixedPoint DemandTributeEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_DEMAND_TRIBUTE;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action,
        DiploActions::ActionScaling::MODERATE, true);
    return cost;
}

// Linux XP2 RVA 0x2087f40
GameCore::FixedPoint DemandTributeEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_DEMAND_TRIBUTE;
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, action);
    worth += GameCore::FixedPoint{
        diplo->WantsToBefriend(GameCore::PlayerTypes{other.GetID()}) ? -10 : 0};

    const int ownerStrength = owner.GetStats().GetMilitaryStrength(
        static_cast<GameCore::DomainTypes>(-1), true);
    const int otherStrength = other.GetStats().GetMilitaryStrength(
        static_cast<GameCore::DomainTypes>(-1), true);
    if (ownerStrength <= 2 * otherStrength) {
        if (owner.GetEra() == other.GetEra()) return worth;
        if (GameCore::Definitions::GetEraDefinitions()
                .At(static_cast<unsigned int>(owner.GetEra()))
                ->GetChronologyIndex() <=
            GameCore::Definitions::GetEraDefinitions()
                .At(static_cast<unsigned int>(other.GetEra()))
                ->GetChronologyIndex())
            return worth;
    }
    worth += GameCore::FixedPoint{20} - DiploActions::GetThreatValue(
        owner, other, diplo, action,
        DiploActions::ActionScaling::MODERATE, true);
    return worth;
}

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

    if (ms_bForceDelegationWithHuman && !owner.IsHuman() && other.IsHuman())
        return std::max(FixedPoint{20}, worth + FixedPoint{20});
    if (ms_bForceDelegationWithAI && !owner.IsHuman() && !other.IsHuman())
        return std::max(FixedPoint{20}, worth + FixedPoint{20});

    worth += FixedPoint{diplo->WantsToBefriend(other.GetID()) ? 20 : 0};
    return worth;
}

// Linux XP2 RVA 0x20885b0
GameCore::FixedPoint DiplomaticEmbassyEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY,
        DiploActions::ActionScaling::MINOR, true);
    return cost;
}

// Linux XP2 RVA 0x2088610
GameCore::FixedPoint DiplomaticEmbassyEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY);
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY,
        DiploActions::ActionScaling::MINOR, true);

    if (ms_bForceDelegationWithHuman && !owner.IsHuman() && other.IsHuman())
        return std::max(FixedPoint{20}, worth + FixedPoint{20});
    if (ms_bForceDelegationWithAI && !owner.IsHuman() && !other.IsHuman())
        return std::max(FixedPoint{20}, worth + FixedPoint{20});

    worth += FixedPoint{diplo->WantsToBefriend(other.GetID()) ? 20 : 0};
    return worth;
}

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

// Linux XP2 RVA 0x208bff0
GameCore::FixedPoint KeepPromiseDontConvertEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
}

// Linux XP2 RVA 0x208c0f0
GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
}

// Linux XP2 RVA 0x208c1f0
GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
}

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

// Linux XP2 RVA 0x20892b0
GameCore::FixedPoint ThirdPartyWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (owner.GetDiplomacy().NumMajorCivWars() == 0)
        return GameCore::AI::ValueManager::INVALID_PV;
    if (owner.GetDiplomacy().IsAtWarWith(other.GetID()))
        return GameCore::AI::ValueManager::INVALID_PV;

    const int VALUE_PER_MAJOR_WAR = 50;
    const GameCore::AI::DiplomaticActions * const action =
        &INDEX_DIPLOACTION_THIRD_PARTY_WAR;
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(owner, other, diplo, *action);
    worth += GameCore::FixedPoint{
        owner.GetDiplomacy().NumMajorCivWars() * VALUE_PER_MAJOR_WAR};
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, *action, DiploActions::ActionScaling::MAJOR, true);
    worth += DiploActions::GetTrustValue(
        owner, other, diplo, *action, DiploActions::ActionScaling::MODERATE, true);
    return worth;
}

} // namespace GameCore::AI
