#include "GameEffects/Effects/EnvoyOrders.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "EnvoyOrdersFixture.hpp"

#include <stdexcept>

namespace {

void effects() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(sender);
    p.Initialize(sender, 3);
    GameEffects::Effects::AdjustInfluencePointsPerTurn rate;
    int reports = 0;
    p.observe = [&](const auto&, Signal signal) {
        check(signal == Signal::InfluenceChanged, "rate observer");
        ++reports;
    };
    check(rate.Initialize(511) && rate.Apply(p) && p.influence.base_points_per_turn_q8 == 256 &&
          rate.Remove(p) && !p.influence.base_points_per_turn_q8 && reports == 2,
          "floor amount to whole points before granting");
    GameEffects::Effects::AdjustDisableInfluence pause;
    check(pause.Initialize(std::nullopt) && pause.SupportsRemove() && pause.Apply(p) &&
          !p.influence.not_earning_points && pause.Remove(p) && p.influence.not_earning_points,
          "removal writes inverse of default");
    check(pause.Initialize(true) && pause.Apply(p) && p.influence.not_earning_points &&
          pause.Remove(p) && !p.influence.not_earning_points, "disable and restore");
    GameEffects::Effects::AdjustPlayerLevyDiscount discount;
    auto& buyer = g.levy[sender];
    buyer.AddLevyDiscountPercent(10);
    buyer.AddLevyDiscountPercent(25);
    check(discount.Initialize(10 * 256 + 255) && discount.Apply(p) && discount.Remove(p) &&
          buyer.discounts == std::vector<Id>{25, 10} && buyer.GetLevyDiscountPercent(25 * 256) == 4312,
          "levy modifier appends, removes the first equal discount and updates live cost");
    check(discount.Initialize(-1) && discount.Remove(p) && discount.Apply(p) &&
          buyer.discounts == std::vector<Id>{25, 10, -1} && discount.Initialize() && !discount.percent,
          "signed percent floors, missing removal succeeds and absent percent defaults to zero");
    GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence borders;
    check(!borders.Initialize(std::nullopt) && borders.Initialize(sender) && borders.Apply(o, city) &&
          g.diplomacy[sender].open_borders_from[city] && borders.Remove(o, city) &&
          !g.diplomacy[sender].open_borders_from[city], "player interface required for borders");
    const Player minor{city, true, CivilizationLevel{false, true}};
    auto& city_state = o.players.at(city).influence;
    GameEffects::Effects::AdjustDuplicateFirstInfluenceToken first;
    check(first.Initialize(513) && !first.Apply(city_state, minor) &&
          !city_state.GetDuplicateFirstTokens() && !first.Remove(city_state, minor) &&
          first.Apply(p.influence, owner) && p.influence.GetDuplicateFirstTokens() == 2 &&
          first.Remove(p.influence, owner) && !p.influence.GetDuplicateFirstTokens(),
          "first modifier eligibility and removal");
    GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting meeting;
    check(meeting.Initialize(513) && !meeting.Apply(city_state, minor) &&
          !city_state.GetTokensOnFirstToMeet() && !meeting.Remove(city_state, minor) &&
          meeting.Apply(p.influence, owner) && p.influence.GetTokensOnFirstToMeet() == 2 &&
          meeting.Remove(p.influence, owner) && !p.influence.GetTokensOnFirstToMeet(),
          "meeting modifier eligibility and removal");
    GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted route;
    check(route.Initialize(513) && !route.Apply(city_state, minor) &&
          !city_state.GetTokensOnTradeRouteStarted() && !route.Remove(city_state, minor) &&
          route.Apply(p.influence, owner) && p.influence.GetTokensOnTradeRouteStarted() == 2 &&
          route.Remove(p.influence, owner) && !p.influence.GetTokensOnTradeRouteStarted(),
          "route modifier eligibility and removal");
    Simulation::Test::PlayerAmountFixture live{&p.influence};
    auto& giver = live.upkeep.influence_context.owner;
    const auto duplicate = [&]<class Effect>(auto getter) {
        auto effect = Simulation::Test::CreateAmount<Effect>(live, "2.00390625");
        giver = minor;
        check(effect->Apply(live.recipient, 0) && !(p.influence.*getter)() && effect->Remove(live.recipient, 0),
              "ineligible subject succeeds without changing token count");
        giver = owner;
        check(effect->Apply(live.recipient, 0) && (p.influence.*getter)() == 2 &&
              effect->Remove(live.recipient, 0) && !(p.influence.*getter)(), "eligible sender gains and loses tokens");
    };
    using I = GameCore::Player::Influence;
    duplicate.operator()<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>(
        &I::GetDuplicateTokensWhenRivalGovernment);
    duplicate.operator()<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>(
        &I::GetDuplicateTokensWhenTradeRouteTo);
    duplicate.operator()<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>(
        &I::GetDuplicateTokensWhenSameReligion);
    GameEffects::Effects::AdjustPlayerYieldChangePerTributary tributary;
    check(tributary.Initialize(2, -1) && tributary.Apply(p) && p.GetYieldPerTributary(2) == -256 &&
          tributary.Remove(p) && !p.GetYieldPerTributary(2), "tributary effect signed floor");
    GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken used;
    check(used.Initialize(2, -1) && used.Apply(p) && p.GetYieldPerGivenToken(2) == -256 &&
          used.Remove(p) && !p.GetYieldPerGivenToken(2), "used effect signed floor");
    GameEffects::Effects::AdjustPlayerYieldModifierPerTributary modifier;
    check(modifier.Initialize(2, -1) && modifier.Apply(p) && p.GetYieldModifierPerTributary(2) == -256 &&
          modifier.Remove(p) && !p.GetYieldModifierPerTributary(2), "modifier effect signed floor");
    check(used.Initialize(std::nullopt, std::nullopt) && !used.yield && !used.amount,
          "absent definition and amount both default to zero");
}

} // namespace

int main() {
    effects();
}

// XP2 test 0x24910e0 AdjustInfluencePointsPerTurn::AdjustInfluencePointsPerTurn
// XP2 test 0x2580e70 AdjustDisableInfluence::AdjustDisableInfluence
// XP2 test 0x24982e0 AdjustPlayerLevyDiscount::AdjustPlayerLevyDiscount
// XP2 test 0x259a430 AlliancePlayersShareSuzerain::AlliancePlayersShareSuzerain
// XP2 test 0x26056e0 AdjustPlayerSuzerainBonusDisabled::AdjustPlayerSuzerainBonusDisabled
// XP2 test 0x2499300 AdjustPlayerOpenBordersFromInfluence::AdjustPlayerOpenBordersFromInfluence
// XP2 test 0x2486450 AdjustDuplicateFirstInfluenceToken::AdjustDuplicateFirstInfluenceToken
// XP2 test 0x249dac0 AdjustPlayerTokenOnFirstMeeting::AdjustPlayerTokenOnFirstMeeting
// XP2 test 0x249e020 AdjustPlayerTokenOnTradeRouteStarted::AdjustPlayerTokenOnTradeRouteStarted
// XP2 test 0x24a5610 AdjustPlayerYieldChangePerTributary::AdjustPlayerYieldChangePerTributary
// XP2 test 0x24a5b70 AdjustPlayerYieldChangePerUsedInfluenceToken::AdjustPlayerYieldChangePerUsedInfluenceToken
// XP2 test 0x24a6630 AdjustPlayerYieldModifierPerTributary::AdjustPlayerYieldModifierPerTributary
