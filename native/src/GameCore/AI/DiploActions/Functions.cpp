#include "FixedPointT.inl"
#include "GameCore/AI/DiploActions/Functions.hpp"

#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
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
