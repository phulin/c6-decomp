#include "c6/tourism_effects.hpp"

#include "c6/culture_operations.hpp"
#include "c6/relics.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
namespace t = c6::tourism;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

void city_rules() {
    test::ConstructionFixture f;
    t::Rules rules{f.cities};
    t::City city{f.city, rules};
    t::AdjustCityTourism tourism;
    check(tourism.Initialize({.scaling_q8 = 135 * 256 + 255, .object = 3, .improvement = 2,
                              .boosts_wonders = true, .religious = true})
          && tourism.Apply(city, 12) && city.GetWonderTourismModifier() == 135
          && city.GetGreatWorkTourismModifier(3) == 135 && city.GetReligiousTourismModifier() == 135
          && city.GetImprovementTourismModifier(2) == 135, "resolved categories and scaling");
    const auto wrong = std::make_shared<modifiers::ModifierObject>(1);
    const auto subject = std::make_shared<t::CityObject>(2);
    check(!tourism.Apply(wrong, 13) && !tourism.Remove(wrong, 13)
          && !tourism.Apply(subject, 13) && !tourism.Remove(subject, 13), "reject missing interface or city");
    subject->city = &city;
    check(tourism.Apply(subject, 13) && tourism.Apply(subject, 13)
          && tourism.Remove(city, 12) && city.GetWonderTourismModifier() == 170
          && tourism.Remove(subject, 13) && city.modifiers.empty(), "source-specific removal");
    const auto effect = tourism.Bind();
    check(effect.apply(subject, 9) && city.modifiers.front().source == 9 && effect.remove(subject, 9)
          && city.modifiers.empty(), "dispatch through modifier operations");

    auto& culture = f.city.turn.culture;
    t::AdjustCityTourismLateEras late;
    check(late.Initialize({.modifier_q8 = -257, .era = 3}) && late.Apply(culture)
          && culture.GetMinEraEnhancedTourism() == 3 && culture.GetEnhancedTourismModifier() == -2
          && late.Remove(culture) && culture.GetMinEraEnhancedTourism() == -1
          && !culture.GetEnhancedTourismModifier(), "floor signed Q8, reset both fields");

    t::AdjustCityImprovementTourism improvement;
    t::AdjustCityNationalParkTourism parks;
    t::AdjustCityTourismPerFeature features;
    plot_yield::DistrictState state{1, true};
    DistrictYields yields{f.yields, state, *f.p};
    t::District district{yields};
    t::AdjustDistrictTourismChange change;
    const t::Arguments args{.amount_q8 = 3 * 256 + 9};
    check(improvement.Initialize(args) && improvement.Apply(city) && city.GetImprovementTourismModifier() == 3
          && improvement.Remove(city) && !city.GetImprovementTourismModifier(), "improvement rate");
    check(parks.Initialize(args) && parks.Apply(city) && city.GetNationalParkTourismModifier() == 3
          && parks.Remove(city) && !city.GetNationalParkTourismModifier(), "park rate");
    check(features.Initialize(args) && features.Apply(city) && city.GetTourismPerFeature() == 3
          && features.Remove(city) && !city.GetTourismPerFeature(), "feature bonus");
    check(change.Initialize(args) && change.Apply(district) && district.GetTourismChange() == 3
          && change.Remove(district) && !district.GetTourismChange(), "district bonus");
}

void player_rules() {
    test::ConstructionFixture f;
    auto& player = f.grants.State(0).culture;
    const t::Arguments args{.amount_q8 = 50 * 256 + 9, .modifier_q8 = 7 * 256 + 1, .enable = true};
    t::AdjustPlayerAlwaysFullReligiousTourism full;
    check(full.Initialize(args) && full.Apply(player) && player.IsAlwaysFullReligiousTourism()
          && full.Remove(player) && !player.IsAlwaysFullReligiousTourism(), "enable and invert");
    t::AdjustPlayerReligiousTourismReduction religion;
    check(religion.Initialize(args) && religion.Apply(player) && player.GetReligiousTourismReduction() == 7
          && religion.Remove(player) && !player.GetReligiousTourismReduction(), "religious reduction");
    t::AdjustPlayerOverallTourismReduction overall;
    check(overall.Initialize(args) && overall.Apply(player) && player.GetOverallTourismReduction() == 7
          && overall.Remove(player) && !player.GetOverallTourismReduction(), "overall reduction");
    t::AdjustPlayerTourism rate;
    check(rate.Initialize(args) && rate.Apply(player) && player.GetTourismModifier() == 50
          && rate.Remove(player) && !player.GetTourismModifier(), "player modifier");
    t::AdjustPlayerTradeRouteTourismModifier route;
    check(route.Initialize(args) && route.Apply(player) && player.GetExtraTradeRouteTourismModifier() == 50
          && route.Remove(player) && !player.GetExtraTradeRouteTourismModifier(), "trade route");
    culture_operations::NationalParks parks{f.builder};
    t::AdjustPlayerTourismFromNationalParks bonus;
    check(bonus.Initialize(args) && bonus.Apply(parks, 0) && parks.GetTourismNationalParksModifier(0) == 384
          && bonus.Remove(parks, 0) && parks.GetTourismNationalParksModifier(0) == 256, "founder park modifier");
}

void work_rules() {
    test::ConstructionFixture f;
    auto& player = f.grants.State(0).culture;
    auto& culture = f.city.turn.culture;
    const t::Arguments args{.amount_q8 = 2 * 256 + 1, .change_q8 = 257, .scaling_q8 = 175 * 256,
                            .object = 3, .yield = 2, .building = 1, .slot = 4, .no_tourism = true};
    t::AdjustCityGreatWorkYield work;
    check(work.Initialize(args) && work.Apply(culture) && culture.GetGreatWorkYieldChange(3, 2) == 1
          && culture.GetGreatWorkYieldModifier(3, 2) == 100 && work.Remove(culture)
          && culture.great_work_yields.empty(), "nonzero change overrides scaling");
    check(work.Initialize({.change_q8 = 255, .scaling_q8 = 135 * 256, .object = 3, .yield = 2})
          && work.Apply(culture) && culture.GetGreatWorkYieldModifier(3, 2) == 135
          && work.Remove(culture) && culture.great_work_yields.empty(), "fractional change becomes zero");

    player.great_work_tourism.emplace_back().type = 3;
    t::AdjustGreatWorkObjectTourismModifier modify;
    check(modify.Initialize(args) && modify.Apply(player) && modify.Apply(player)
          && t::GetGreatWorkObjectTourismModifier(player, 3) == 4 && modify.Remove(player)
          && t::GetGreatWorkObjectTourismModifier(player, 3) == 2, "object modifiers accumulate");
    t::AdjustGreatWorkObjectNoTourism disable;
    check(disable.Initialize(args) && disable.Apply(player) && t::GetGreatWorkObjectNoTourism(player, 3)
          && disable.Remove(player) && !t::GetGreatWorkObjectNoTourism(player, 3), "object exclusion");
    t::AdjustAllGreatWorksTourismModifier tourism;
    check(tourism.Initialize(args) && tourism.Apply(player) && t::GetAllGreatWorksTourismReplacement(player) == 2
          && tourism.Remove(player) && t::GetAllGreatWorksTourismReplacement(player) == -2,
          "tourism removal assigns negative replacement");
    t::AdjustAllGreatWorksYieldsModifier yields;
    check(yields.Initialize(args) && yields.Apply(player) && player.GetAllGreatWorksYieldReplacement() == 2
          && yields.Remove(player) && player.GetAllGreatWorksYieldReplacement() == -2,
          "yield removal assigns negative replacement");
    t::AdjustAutoThemedBuildingsWithXSlots threshold;
    check(threshold.Initialize(args) && threshold.Apply(player) && player.GetAutoThemedBuildingsWithXSlots() == 2
          && threshold.Remove(player) && player.GetAutoThemedBuildingsWithXSlots() == -2,
          "ordinary threshold removal");
    check(threshold.Initialize({.amount_q8 = 3 * 256, .is_wonder = true}) && threshold.Apply(player)
          && player.GetAutoThemedWondersWithXSlots() == 3 && threshold.Remove(player)
          && player.GetAutoThemedWondersWithXSlots() == -3 && player.GetAutoThemedBuildingsWithXSlots() == -2,
          "separate wonder threshold");

    PlayerBuildingProduction production{{-1, 0}};
    t::AdjustPlayerAutoThemedBuilding theme;
    check(theme.Initialize(args) && theme.Apply(player, production) && theme.building == 0
          && player.GetAutoThemedBuilding() == 0 && theme.Apply(player, production)
          && theme.building == -1 && player.GetAutoThemedBuilding() == 0
          && theme.Remove(player) && player.GetAutoThemedBuilding() == -1, "remap stored building on each apply");

    t::Rules rules{f.cities};
    relics::Rules defs;
    defs.buildings = {{{{1, 1}}}};
    defs.definitions = {{3}, {4}};
    relics::Culture game{f.gameplay, defs};
    for (int type : {0, 1, 0}) game.works.emplace_back(type, 0, "", 1);
    rules.great_works = &game;
    f.city.buildings.entries = {{5}};
    relics::Buildings slots{f.city.identity, f.city.buildings};
    t::City city{f.city, rules, &slots};
    t::AdjustExtraGreatWorkSlots extra;
    check(extra.Initialize(args) && extra.Apply(slots, production, defs) && slots.GetNumGreatWorkSlots(0) == 3
          && slots.GetGreatWorkSlotType(0, 2) == 4 && !extra.SupportsRemove() && !extra.Remove(slots)
          && slots.GetNumGreatWorkSlots(0) == 3, "permanent slots on replacement");
    slots.works.front().slots = {{1, 0}, {4, 1}, {4, 2}};
    t::GrantYieldPerGreatWorkInCity grant;
    auto& treasury = f.grants.State(0).treasury;
    const auto gold = treasury.GetGoldBalance();
    check(grant.Initialize(args) && !grant.Apply(city, f.defs.types) && treasury.GetGoldBalance() == gold + 4 * 256
          && !grant.SupportsRemove() && !grant.Remove(city) && treasury.GetGoldBalance() == gold + 4 * 256
          && !f.gameplay.GetCallCount(), "grant per matching work returns false and cannot be undone");
}
} // namespace

int main() try {
    city_rules();
    player_rules();
    work_rules();
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
