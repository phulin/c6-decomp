#include "GameCore/AI/DiploActions/Functions.hpp"

#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Serialization/GameStream.hpp"

#include <algorithm>
#include <cmath>

namespace GameCore::AI::DiploActions {

namespace {
DiplomaticPreference preference(const Diplomatic& diplo, const Player::Instance& other, DiplomaticActions action) {
    const auto general = diplo.GetActionDesirability(action);
    if (general != DiplomaticPreference::NEUTRAL) return general;
    return diplo.GetPartnerActionPreference(PlayerTypes{other.GetID()}, action);
}

int diploActionGoldCost(unsigned actionHash) {
    const auto* action = Definitions::GetDiplomaticActionDefinitions().Find(actionHash);
    if (!action) return 0;
    int multiplier = 100;
    const auto* config = Context::Globals::GetConfiguration();
    if (!config) {
        if (const auto* ctx = Context::Globals::GetContext()) config = &ctx->GetStream().game.config;
    }
    if (config) {
        const auto index = Types::GetIndex(static_cast<GameSpeedTypes>(config->GetGameSpeedType()));
        if (index != GameSpeedTypes{-1}) {
            if (const auto* speed = Definitions::GetGameSpeedDefinitions().At(static_cast<unsigned>(index)))
                multiplier = speed->GetCostMultiplier();
        }
    }
    const int adjusted = FixedPoint{action->GetCost()}.ScaleByPercentageClamped(FixedPoint{multiplier}, nullptr).AsInt();
    const auto* params = Context::Globals::GetParameters();
    const int divisor = params ? params->PURCHASE_DIVISOR() : 5;
    if (divisor <= 0) return adjusted;
    return adjusted - adjusted % divisor;
}

FixedPoint clampNonPositiveWhenFavored(FixedPoint value, DiplomaticPreference pref) {
    if (pref == DiplomaticPreference::FAVORED) return FixedPoint{0} < value ? FixedPoint{0} : value;
    if (pref == DiplomaticPreference::DISFAVORED) return value < FixedPoint{0} ? FixedPoint{0} : value;
    return value;
}

FixedPoint clampNonNegativeWhenFavored(FixedPoint value, DiplomaticPreference pref) {
    if (pref == DiplomaticPreference::FAVORED) return value < FixedPoint{0} ? FixedPoint{0} : value;
    if (pref == DiplomaticPreference::DISFAVORED) return FixedPoint{0} < value ? FixedPoint{0} : value;
    return value;
}
} // namespace

// Linux XP2 RVA 0x20844d0
GameCore::FixedPoint GetActionCost(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action) {
    FixedPoint total{0};
    const auto opponent = PlayerTypes{b.GetID()};
    const int state = diplo->GetDiplomaticStateIndex(opponent);
    if (state < 0) return FixedPoint{10000};
    const auto favored = preference(*diplo, b, action);
    const auto* row = Definitions::GetDiplomaticStateDefinitions().At(static_cast<unsigned>(state));
    const auto gold = YieldTypes{Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD")};
    for (const auto* link : row->GetValidActions()) {
        if (!link || !link->GetDiplomaticActionReference()) continue;
        const auto* actionRef = link->GetDiplomaticActionReference();
        if (actionRef->GetCollectionIndex() != static_cast<unsigned>(action)) continue;
        total = clampNonPositiveWhenFavored(FixedPoint{link->GetCost()}, favored);
        const int goldCost = diploActionGoldCost(actionRef->GetDiplomaticActionTypeHash());
        auto normalized = ValueManager::NormalizeYields(FixedPoint{goldCost}, gold, &a);
        normalized = clampNonPositiveWhenFavored(normalized, favored);
        total -= normalized;
    }
    return total;
}

// Linux XP2 RVA 0x2084750
GameCore::FixedPoint GetActionWorth(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action) {
    FixedPoint total{0};
    const auto opponent = PlayerTypes{b.GetID()};
    const int state = diplo->GetDiplomaticStateIndex(opponent);
    if (state < 0) return FixedPoint{10000};
    const auto favored = preference(*diplo, b, action);
    const auto* row = Definitions::GetDiplomaticStateDefinitions().At(static_cast<unsigned>(state));
    const auto gold = YieldTypes{Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD")};
    for (const auto* link : row->GetValidActions()) {
        if (!link || !link->GetDiplomaticActionReference()) continue;
        const auto* actionRef = link->GetDiplomaticActionReference();
        if (actionRef->GetCollectionIndex() != static_cast<unsigned>(action)) continue;
        total = clampNonNegativeWhenFavored(FixedPoint{link->GetWorth()}, favored);
        const int goldCost = diploActionGoldCost(actionRef->GetDiplomaticActionTypeHash());
        auto normalized = ValueManager::NormalizeYields(FixedPoint{goldCost}, gold, &a);
        normalized = clampNonPositiveWhenFavored(normalized, favored);
        total -= normalized;
    }
    total += diplo->GetPartnerActionWorth(opponent, action);
    return total;
}

// Linux XP2 RVA 0x20849e0
GameCore::FixedPoint GetThreatValue(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action, GameCore::AI::DiploActions::ActionScaling scaling, bool isPositive) {
    const auto favored = preference(*diplo, b, action);
    if ((favored == DiplomaticPreference::FAVORED && !isPositive) ||
        (favored == DiplomaticPreference::DISFAVORED && isPositive)) return FixedPoint{0};
    const auto opponent = PlayerTypes{b.GetID()};
    if (diplo->GetThreatValue(opponent) == FixedPoint{0}) return FixedPoint{0};

    const int rank = diplo->GetThreatRanking(opponent);
    const int majors = diplo->GetNumMajorsMet();
    int limit = 1;
    FixedPoint value{0};
    switch (scaling) {
    case ActionScaling::MINOR:
        limit = static_cast<int>(std::ceil(majors * 0.25f));
        value = 10;
        break;
    case ActionScaling::MODERATE:
        limit = static_cast<int>(std::ceil(majors * 0.5f));
        value = 20;
        break;
    case ActionScaling::MAJOR:
        limit = majors;
        value = 40;
        break;
    }
    if (rank > limit) return FixedPoint{0};
    value *= FixedPoint{limit + 1 - rank};
    value.raw = static_cast<int>(std::int64_t{value.raw} * 256 / FixedPoint{limit}.raw);
    if (!isPositive) value *= FixedPoint{-1};
    return value;
}

// Linux XP2 RVA 0x2084be0
GameCore::FixedPoint GetTrustValue(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action, GameCore::AI::DiploActions::ActionScaling scaling, bool isPositive) {
    auto value = diplo->GetTrustValue(PlayerTypes{b.GetID()});
    const auto favored = preference(*diplo, b, action);
    if ((value.raw > 0) == isPositive ? favored == DiplomaticPreference::DISFAVORED
                                     : favored == DiplomaticPreference::FAVORED)
        return FixedPoint{0};
    const FixedPoint cap{scaling == ActionScaling::MINOR ? 10 : scaling == ActionScaling::MODERATE ? 20 : 40};
    value *= FixedPoint{0.02f};
    value *= cap;
    value.raw = std::clamp(value.raw, -cap.raw, cap.raw);
    if (!isPositive) value *= FixedPoint{-1};
    return value;
}

} // namespace GameCore::AI::DiploActions
