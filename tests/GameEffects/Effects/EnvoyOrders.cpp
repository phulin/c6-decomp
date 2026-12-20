#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameEffects/Effects/EnvoyOrders.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "EnvoyOrdersFixture.hpp"
#include "YieldEffectFixture.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"

#include <stdexcept>

namespace {

void effects() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(sender);
    p.Initialize(sender, 3);
    Simulation::Test::PlayerAmountFixture live{&p.influence};
    live.game.players[sender].game = &live.game;
    o.BindGame(live.game);
    using namespace GameEffects::Effects;
    using Simulation::Test::CreateAmount;
    auto rate = CreateAmount<AdjustInfluencePointsPerTurn>(live, "1.99609375");
    int reports = 0;
    live.upkeep.observe_influence = [&](const auto&, Signal signal) {
        check(signal == Signal::InfluenceChanged, "rate observer");
        ++reports;
    };
    check(rate->Apply(live.recipient, 0) && p.influence.base_points_per_turn_q8 == 256 &&
          rate->Remove(live.recipient, 0) && !p.influence.base_points_per_turn_q8 && reports == 2,
          "floor amount to whole points before granting");
    Simulation::Test::CheckBoolean<AdjustDisableInfluence>(
        live, live.recipient, "Disable", false, [&] { return p.influence.not_earning_points; });
    auto discount = CreateAmount<AdjustPlayerLevyDiscount>(live, "10.99609375", "Percent");
    auto& buyer = g.levy[sender];
    p.influence.AddLevyDiscountPercent(10);
    p.influence.AddLevyDiscountPercent(25);
    check(discount->Apply(live.recipient, 0) && discount->Remove(live.recipient, 0) &&
          buyer.discounts == std::vector<Id>{25, 10} && buyer.GetLevyDiscountPercent(25 * 256) == 4312,
          "levy modifier appends, removes the first equal discount and updates live cost");
    discount = CreateAmount<AdjustPlayerLevyDiscount>(live, "-0.00390625", "Percent");
    auto missing = CreateAmount<AdjustPlayerLevyDiscount>(live, "7");
    check(discount->Remove(live.recipient, 0) && discount->Apply(live.recipient, 0) &&
          missing->Apply(live.recipient, 0) && buyer.discounts == std::vector<Id>{25, 10, -1, 0},
          "signed percent floors, missing removal succeeds and absent percent defaults to zero");

    GameEffects::Factories::EffectFactory<AdjustPlayerOpenBordersFromInfluence> factory;
    check(!factory.Create(live.params), "borders require a player owner");
    live.params.Owner = live.recipient;
    auto borders = factory.Create(live.params);
    live.params.Owner = live.owner;
    auto& minor_player = live.game.players[city];
    minor_player.game = &live.game;
    minor_player.id = live.game.player_to_index[city] = live.game.player_to_id[city] = city;
    live.processor.players[city].valid = true;
    auto minor_subject = live.objects.MakeObject(&minor_player);
    check(borders && borders->Apply(minor_subject, 0) && g.diplomacy[sender].open_borders_from[city] &&
          borders->Remove(minor_subject, 0) && !g.diplomacy[sender].open_borders_from[city],
          "borders cache the owner ID and use the subject city-state");
    const Player minor{city, true, CivilizationLevel{false, true}};
    auto& giver = live.upkeep.influence_context.owner;
    const auto duplicate = [&]<class Effect>(auto getter, bool accepted = true) {
        auto effect = Simulation::Test::CreateAmount<Effect>(live, "2.00390625");
        giver = minor;
        check(effect->Apply(live.recipient, 0) == accepted && !(p.influence.*getter)() &&
              effect->Remove(live.recipient, 0) == accepted,
              "ineligible subject keeps token count and returns the effect-specific result");
        giver = owner;
        check(effect->Apply(live.recipient, 0) && (p.influence.*getter)() == 2 &&
              effect->Remove(live.recipient, 0) && !(p.influence.*getter)(), "eligible sender gains and loses tokens");
    };
    using I = GameCore::Player::Influence;
    duplicate.operator()<AdjustDuplicateFirstInfluenceToken>(&I::GetDuplicateFirstTokens, false);
    duplicate.operator()<AdjustPlayerTokenOnFirstMeeting>(&I::GetTokensOnFirstToMeet, false);
    duplicate.operator()<AdjustPlayerTokenOnTradeRouteStarted>(&I::GetTokensOnTradeRouteStarted, false);
    duplicate.operator()<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>(
        &I::GetDuplicateTokensWhenRivalGovernment);
    duplicate.operator()<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>(
        &I::GetDuplicateTokensWhenTradeRouteTo);
    duplicate.operator()<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>(
        &I::GetDuplicateTokensWhenSameReligion);
    Simulation::Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_CULTURE"});
    const auto yield = [&]<class Effect>(auto getter) {
        GameEffects::Factories::EffectFactory<Effect> make;
        live.definition->arguments = {{"YieldType", "YIELD_CULTURE"}, {"Amount", "-0.00390625"}};
        auto product = make.Create(live.params);
        live.definition->arguments = {{"Amount", "3"}};
        auto fallback = make.Create(live.params);
        check(product && fallback && product->Apply(live.recipient, 0) && (p.*getter)(2) == -256 &&
              fallback->Apply(live.recipient, 0) && (p.*getter)(0) == 768 &&
              product->Remove(live.recipient, 0) && fallback->Remove(live.recipient, 0) &&
              !(p.*getter)(2) && !(p.*getter)(0), "signed floor, cached yield index and missing yield fallback");
    };
    yield.operator()<AdjustPlayerYieldChangePerTributary>(&EnvoyPlayer::GetYieldPerTributary);
    yield.operator()<AdjustPlayerYieldChangePerUsedInfluenceToken>(&EnvoyPlayer::GetYieldPerGivenToken);
    yield.operator()<AdjustPlayerYieldModifierPerTributary>(&EnvoyPlayer::GetYieldModifierPerTributary);
}

void policies() {
    using namespace Simulation::Modifiers;
    using GameCore::Utilities::MakeHash;
    Game g;
    auto& orders = g.orders;
    auto& sender_row = orders.players.at(sender);
    sender_row.Initialize(sender, 2);
    Simulation::Test::PlayerAmountFixture live{&sender_row.influence};
    live.game.players[sender].game = &live.game;
    live.roster.manager.upkeep = nullptr;
    auto first = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>(live, "1");
    check(!live.game.players[sender].GetInfluence() && !first->Apply(live.recipient, 0) &&
          !first->Remove(live.recipient, 0), "unbound subject cannot give envoys");
    orders.BindGame(live.game);
    check(live.game.players[sender].GetInfluence() == &sender_row.influence, "bound roster outside activation");
    Simulation::Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_CULTURE"});
    EffectBindings bindings;
    const auto row = [&](const char* type, const char* effect) {
        bindings.modifiers.rows.push_back({MakeHash("COLLECTION_OWNER"), MakeHash(effect), MakeHash(type)});
    };
    row("MODIFIER_PLAYER_ADJUST_INFLUENCE_POINTS_PER_TURN", "EFFECT_ADJUST_INFLUENCE_POINTS_PER_TURN");
    row("MODIFIER_PLAYER_ADJUST_DUPLICATE_FIRST_INFLUENCE_TOKEN", "EFFECT_ADJUST_DUPLICATE_FIRST_INFLUENCE_TOKEN");
    row("MODIFIER_PLAYER_ADJUST_YIELD_CHANGE_PER_TRIBUTARY", "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_TRIBUTARY");
    row("MODIFIER_PLAYER_ADJUST_YIELD_MODIFIER_PER_TRIBUTARY", "EFFECT_ADJUST_PLAYER_YIELD_MODIFIER_PER_TRIBUTARY");
    row("MODIFIER_PLAYER_ADJUST_LEVY_DISCOUNT_PERCENT", "EFFECT_ADJUST_PLAYER_LEVY_DISCOUNT_PERCENT");
    row("MODIFIER_PLAYER_ADJUST_ENVOYS_FROM_LEVIED_CITY_STATES", "EFFECT_GRANT_INFLUENCE_TOKEN_LEVY_MILITARY");
    row("MODIFIER_PLAYER_ADJUST_DISTRICT_PILLAGE", "EFFECT_ADJUST_UNIT_PILLAGE_DISTRICT_MODIFIER");
    row("MODIFIER_PLAYER_ADJUST_HEALING_FROM_DISPERSAL", "EFFECT_ADJUST_PLAYER_HEALING_FROM_DISPERSAL");
    GameEffects::Instance effects{live.objects.pool, std::move(bindings)};
    auto& system = effects.GetModifierSystem();
    auto player = live.objects.MakeObject(live.game.GetPlayer(sender));
    auto attach = [&](const char* id, const char* type, const char* amount, bool culture = false, const char* key = "Amount") {
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->id = id;
        def->type = MakeHash(type);
        def->arguments = {{key, amount}};
        if (culture) def->arguments.emplace_back("YieldType", "YIELD_CULTURE");
        system.AddModifierDefinition(def);
        auto result = system.AttachModifier(player, id, true);
        check(!result.code && result.modifier && result.modifier->GetSubjects() == Objects{player}, id);
    };
    attach("CHARISMATICLEADER_INFLUENCEPOINTS", "MODIFIER_PLAYER_ADJUST_INFLUENCE_POINTS_PER_TURN", "2");
    attach("DIPLOMATICLEAGUE_DUPLICATEFIRSTINFLUENCETOKEN", "MODIFIER_PLAYER_ADJUST_DUPLICATE_FIRST_INFLUENCE_TOKEN", "1");
    attach("RAJ_CULTUREPERTRIBUTARY", "MODIFIER_PLAYER_ADJUST_YIELD_CHANGE_PER_TRIBUTARY", "2", true);
    attach("COLLECTIVEACTIVISM_CULTUREPERTRIBUTARY", "MODIFIER_PLAYER_ADJUST_YIELD_MODIFIER_PER_TRIBUTARY", "5", true);
    attach("BUILDING_GOV_LEVY_DISCOUNT", "MODIFIER_PLAYER_ADJUST_LEVY_DISCOUNT_PERCENT", "50", false, "Percent");
    attach("LEVY_MILITARY_TWO_FREE_ENVOYS", "MODIFIER_PLAYER_ADJUST_ENVOYS_FROM_LEVIED_CITY_STATES", "2");
    attach("SACK_DOUBLEPILLAGEDISTRICT", "MODIFIER_PLAYER_ADJUST_DISTRICT_PILLAGE", "50");
    attach("INITIATION_RITES_HEALING_DISPERSAL_MODIFIER", "MODIFIER_PLAYER_ADJUST_HEALING_FROM_DISPERSAL", "100");
    const auto& bonuses = live.game.players[sender].modifiers;
    check(sender_row.levy.discounts == std::vector<Id>{50} && bonuses.levy_tokens == 2 &&
          bonuses.pillage_district == 50 && bonuses.healing_from_dispersal == 100,
          "registered player effects change the subject even when Apply returns false");
    check(sender_row.influence.base_points_per_turn_q8 == 512 && sender_row.influence.GetDuplicateFirstTokens() == 1 &&
          !orders.GetYieldFromTributaries(sender, 1), "attached policies before suzerainty");
    orders.SetTokensReceived(city, sender, 3);
    check(orders.GetYieldFromTributaries(sender, 1) == 512 && orders.GetYieldModifierFromTributaries(sender, 1) == 1280,
          "Raj and Collective Activism count the new tributary");
    system.ClearModifiers(player);
    check(sender_row.levy.discounts.empty() && bonuses.levy_tokens == 2 && !bonuses.pillage_district &&
          !bonuses.healing_from_dispersal && player->GetOwnedModifiers().empty(),
          "only the non-removable levy grant survives modifier teardown");
    check(!sender_row.influence.base_points_per_turn_q8 && !sender_row.influence.GetDuplicateFirstTokens() &&
          !orders.GetYieldFromTributaries(sender, 1) && !orders.GetYieldModifierFromTributaries(sender, 1),
          "removing policies restores rates while the tributary remains");
}

} // namespace

int main() {
    effects();
    policies();
}
