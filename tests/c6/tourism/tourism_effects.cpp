#include "c6/tourism/tourism_effects.hpp"

#include "c6/culture_operations/culture_operations.hpp"
#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/growth_effects/growth_effects.hpp"
#include "c6/relics/relics.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
namespace t = c6::tourism;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

void thanh_tourism() {
    test::ConstructionFixture f;
    plot_yield::DistrictState state{1, true};
    DistrictYields yields{f.yields, state, *f.p};
    yields.ChangeBaseYieldChange(3, 5);
    t::District district{yields};
    const std::string names[]{"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD", "YIELD_CULTURE"};
    modifiers::ModifierArguments values{{"Amount", "100"}, {"YieldType", "YIELD_CULTURE"}};
    modifiers::ArgumentProcessor args(values, {});
    t::AdjustDistrictTourismAdjacencyYieldModifier effect;
    check(effect.Initialize(args, names) && effect.Apply(district) && effect.Apply(district) &&
          district.CalculateTourismAdjacencyYieldModifier(3) == 10 && effect.Remove(district) &&
          district.CalculateTourismAdjacencyYieldModifier(3) == 5, "Thanh culture adjacency converts to tourism");
    values.front().value = "-1.25";
    check(effect.Initialize(args, names) && effect.Apply(district) &&
          district.GetTourismAdjacencyYieldModifier(3) == 98 && effect.Remove(district) &&
          district.GetTourismAdjacencyYieldModifier(3) == 100, "signed Q8 floors before removal negates");
    values.clear();
    check(effect.Initialize(args, names) && effect.amount == 0 && effect.yield == -1 &&
          effect.Apply(district) && effect.Remove(district) && district.GetTourismAdjacencyYieldModifier(3) == 100 &&
          !f.gameplay.GetCallCount() && !f.map_rng.calls, "missing tourism arguments and no RNG calls");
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

void green_energy_effect() {
    test::ConstructionFixture f;
    f.gameplay.Initialize(795);
    const auto resets = f.gameplay.GetResetCount();
    const auto& culture = f.city.GetCulture();
    t::AdjustCityGreenEnergyTourism effect;
    auto def = std::make_shared<modifiers::SimpleModifierDefinition>();
    check(effect.GetTypeName() == "EFFECT_ADJUST_CITY_GREEN_ENERGY_TOURISM" && effect.SupportsRemove(),
          "removable green tourism effect");
    def->arguments = {{"Amount", "-1.25"}, {"Amount", "50"}};
    check(effect.Initialize(def) && effect.Apply(f.city) && effect.Apply(f.city) &&
          culture.GetTourismFromGreenEnergyModifier() == -4 && effect.Remove(f.city) &&
          culture.GetTourismFromGreenEnergyModifier() == -2 && effect.Remove(f.city) &&
          !culture.GetTourismFromGreenEnergyModifier(), "first Amount floors signed Q8 and stacks");
    def->arguments = {{"Modifier", "33"}, {"Amount", "invalid"}};
    check(effect.Initialize(def) && effect.Apply(f.city) && !culture.GetTourismFromGreenEnergyModifier(),
          "invalid numeric Amount clears the previous value");
    def->arguments.clear();
    check(effect.Initialize(def) && effect.Remove(f.city) && !culture.GetTourismFromGreenEnergyModifier(),
          "missing Amount defaults to zero");

    def->arguments = {{"Amount", "150.75"}};
    plot_yield::DistrictState state{1, true};
    DistrictWork district{state, f.p->index};
    district.id = 77;
    district.city_id = f.city.GetID();
    modifiers::events::Objects objects{f.cities, f.yields, [&](NotificationTarget key) {
        return key == district.GetComponentID(f.yields) ? &district : nullptr;
    }};
    const auto city = objects.MakeObject(&f.city);
    const auto wrong = std::make_shared<modifiers::ModifierObject>(5);
    modifiers::CityEffect& base = effect;
    f.processor.players[0].valid = false;
    check(effect.Initialize(def) && !base.Apply(wrong) && !base.Remove(wrong) &&
          !base.Apply(city) && !base.Remove(city) && !culture.GetTourismFromGreenEnergyModifier(),
          "missing city interface and unavailable owner reject without changes");
    f.processor.players[0].valid = true;
    f.game.players[0].id = 0;
    const auto subject = objects.MakeObject(&district);
    check(base.Apply(city) && culture.GetTourismFromGreenEnergyModifier() == 150 &&
          !base.CityEffect::Remove(f.city) && culture.GetTourismFromGreenEnergyModifier() == 150 &&
          base.Remove(city) && !culture.GetTourismFromGreenEnergyModifier(),
          "dispatch forwards the city override, default removal returns false");
    check(base.Apply(subject) && culture.GetTourismFromGreenEnergyModifier() == 150,
          "district exposes its owning city");
    district.id = 78;
    check(!base.Apply(subject) && !base.Remove(subject) && culture.GetTourismFromGreenEnergyModifier() == 150,
          "stale district cannot apply or remove");
    district.id = 77;
    check(base.Remove(subject) && !culture.GetTourismFromGreenEnergyModifier(),
          "district lookup runs on each call");
    check(f.gameplay.GetSeed() == 795 && f.gameplay.GetResetCount() == resets &&
          !f.gameplay.GetCallCount() && !f.map_rng.calls, "effect calls leave RNG unchanged");
}

void green_energy_dispatch() {
    test::ConstructionFixture f;
    f.gameplay.Initialize(917431);
    const auto resets = f.gameplay.GetResetCount();
    f.game.players[0].id = 0;
    f.processor.players[0].valid = true;
    modifiers::events::Objects objects{f.cities, f.yields, {}};
    const auto city = objects.MakeObject(&f.city);
    t::Rules rules{f.cities};
    t::City view{f.city, rules};
    t::Player player{0, {&view, 1}};
    auto def = std::make_shared<modifiers::SimpleModifierDefinition>();
    def->type = 19;
    def->id = "green";
    def->owner_limit = 1;
    def->arguments = {{"Amount", "75.25", "Double", "", ""}};
    const modifiers::ArgumentFunction functions[]{{"Double", false,
        [&](auto input, const auto&, const auto&, auto& output, const auto& owner) {
            check(owner == city && input == 75 * 256 + 64, "effect initialization sees owner and Q8 Amount");
            output = 2 * input;
            return true;
        }}};
    auto factory = t::TourismEffectFactory(def->type, t::AdjustCityGreenEnergyTourism::GetTypeName(), functions);
    check(factory && !t::TourismEffectFactory(def->type, "UNKNOWN"), "register only the known effect");
    modifiers::ModifierSystem system;
    system.GetLibrary().factories[def->type] = std::make_shared<modifiers::DynamicModifierFactory>(
        modifiers::Resolve{}, nullptr, std::make_shared<modifiers::EffectFactory>(*factory));
    system.AddModifierDefinition(def);
    auto attached = system.AttachModifier(city, def->id, true);
    const auto& power = f.city.GetPower();
    const auto& culture = f.city.GetCulture();
    check(!attached.code && attached.modifier && culture.GetTourismFromGreenEnergyModifier() == 150 &&
          !player.GetTourism() && !power.GetFreePower(), "activated modifier waits for free power");
    check(system.AttachModifier(city, def->id, true).code == 4 &&
          culture.GetTourismFromGreenEnergyModifier() == 150, "owner limit prevents duplicate application");

    PowerRules power_rules;
    int recalculations = 0;
    power_rules.signal = [&](bool) { ++recalculations; };
    growth_effects::AdjustCityFreePower wind;
    growth_effects::AdjustModifiedFreePowerInCity boost;
    growth_effects::AdjustCityRequiredPower demand;
    const growth_effects::PowerTarget target{&f.city, f.p->location};
    check(wind.Initialize(3 * 256, "FREE_POWER_SOURCE_WIND") && wind.Apply(target, power_rules) &&
          demand.Initialize(7 * 256) && demand.Apply(f.city, power_rules) && power.GetMissingPower() == 4 * 256 &&
          !view.GetReligiousTourism() && view.GetNonreligiousTourism() == 4 && player.GetTourism() == 4 * 256,
          "tourism uses free supply even below demand");
    check(boost.Initialize(50 * 256) && boost.Apply(f.city, power_rules) && power.GetFreePower() == 1152 &&
          view.GetTourism() == 6 && player.GetTourism() == 6 * 256 && recalculations == 3,
          "apply power bonus before whole power conversion and green scaling");
    attached.modifier->Deactivate();
    check(!culture.GetTourismFromGreenEnergyModifier() && !player.GetTourism() &&
          power.GetFreePower() == 1152 && recalculations == 3, "removing the rate leaves power intact");
    attached.modifier->Activate();
    check(player.GetTourism() == 6 * 256 && boost.Remove(f.city, power_rules) &&
          player.GetTourism() == 4 * 256 && wind.Remove(target, power_rules) &&
          !player.GetTourism() && demand.Remove(f.city, power_rules) && recalculations == 6,
          "reactivation sees current power and both power effects can be removed");
    attached.modifier->Deactivate();
    check(!culture.GetTourismFromGreenEnergyModifier() && f.gameplay.GetSeed() == 917431 &&
          f.gameplay.GetResetCount() == resets && !f.gameplay.GetCallCount() && !f.map_rng.calls,
          "modifier and power transitions leave RNG unchanged");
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
    thanh_tourism();
    city_rules();
    green_energy_effect();
    green_energy_dispatch();
    player_rules();
    work_rules();
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}

// XP2 test 0x23cd2d0 AdjustAllGreatWorksTourismModifier::GetTypeName
// XP2 test 0x23cd2e0 AdjustAllGreatWorksTourismModifier::GetTypeInfo
// XP2 test 0x24373a0 AdjustAllGreatWorksTourismModifier::~AdjustAllGreatWorksTourismModifier
// XP2 test 0x25e43e0 AdjustAllGreatWorksTourismModifier::AdjustAllGreatWorksTourismModifier

// XP2 test 0x23cd3b0 AdjustAllGreatWorksYieldsModifier::GetTypeName
// XP2 test 0x23cd3c0 AdjustAllGreatWorksYieldsModifier::GetTypeInfo
// XP2 test 0x24373c0 AdjustAllGreatWorksYieldsModifier::~AdjustAllGreatWorksYieldsModifier
// XP2 test 0x25e4940 AdjustAllGreatWorksYieldsModifier::AdjustAllGreatWorksYieldsModifier

// XP2 test 0x23cdce0 AdjustAutoThemedBuildingsWithXSlots::GetTypeName
// XP2 test 0x23cdcf0 AdjustAutoThemedBuildingsWithXSlots::GetTypeInfo
// XP2 test 0x2437490 AdjustAutoThemedBuildingsWithXSlots::~AdjustAutoThemedBuildingsWithXSlots
// XP2 test 0x25e6450 AdjustAutoThemedBuildingsWithXSlots::AdjustAutoThemedBuildingsWithXSlots

// XP2 test 0x2346980 AdjustCityGreatWorkYield::GetTypeName
// XP2 test 0x2346990 AdjustCityGreatWorkYield::GetTypeInfo
// XP2 test 0x24312a0 AdjustCityGreatWorkYield::~AdjustCityGreatWorkYield
// XP2 test 0x2473250 AdjustCityGreatWorkYield::AdjustCityGreatWorkYield

// XP2 test 0x23cee50 AdjustCityGreenEnergyTourism::GetTypeInfo
// XP2 test 0x2437670 AdjustCityGreenEnergyTourism::~AdjustCityGreenEnergyTourism
// XP2 test 0x25eb500 AdjustCityGreenEnergyTourism::AdjustCityGreenEnergyTourism

// XP2 test 0x23cef20 AdjustCityImprovementTourism::GetTypeName
// XP2 test 0x23cef30 AdjustCityImprovementTourism::GetTypeInfo
// XP2 test 0x2437690 AdjustCityImprovementTourism::~AdjustCityImprovementTourism
// XP2 test 0x25eba60 AdjustCityImprovementTourism::AdjustCityImprovementTourism

// XP2 test 0x23cf000 AdjustCityNationalParkTourism::GetTypeName
// XP2 test 0x23cf010 AdjustCityNationalParkTourism::GetTypeInfo
// XP2 test 0x24376b0 AdjustCityNationalParkTourism::~AdjustCityNationalParkTourism
// XP2 test 0x25ebfc0 AdjustCityNationalParkTourism::AdjustCityNationalParkTourism

// XP2 test 0x23a3c10 AdjustCityTourism::GetTypeName
// XP2 test 0x23a3c20 AdjustCityTourism::GetTypeInfo
// XP2 test 0x2435c90 AdjustCityTourism::~AdjustCityTourism
// XP2 test 0x257edd0 AdjustCityTourism::AdjustCityTourism

// XP2 test 0x2347f10 AdjustCityTourismLateEras::GetTypeName
// XP2 test 0x2347f20 AdjustCityTourismLateEras::GetTypeInfo
// XP2 test 0x2431500 AdjustCityTourismLateEras::~AdjustCityTourismLateEras
// XP2 test 0x2479a10 AdjustCityTourismLateEras::AdjustCityTourismLateEras

// XP2 test 0x23cf4f0 AdjustCityTourismPerFeature::GetTypeName
// XP2 test 0x23cf500 AdjustCityTourismPerFeature::GetTypeInfo
// XP2 test 0x2437770 AdjustCityTourismPerFeature::~AdjustCityTourismPerFeature
// XP2 test 0x25edfc0 AdjustCityTourismPerFeature::AdjustCityTourismPerFeature

// XP2 test 0x234abd0 AdjustDistrictTourismAdjacencyYieldModifier::GetTypeName
// XP2 test 0x234abe0 AdjustDistrictTourismAdjacencyYieldModifier::GetTypeInfo
// XP2 test 0x24319a0 AdjustDistrictTourismAdjacencyYieldModifier::~AdjustDistrictTourismAdjacencyYieldModifier
// XP2 test 0x2484410 AdjustDistrictTourismAdjacencyYieldModifier::AdjustDistrictTourismAdjacencyYieldModifier

// XP2 test 0x234acf0 AdjustDistrictTourismChange::GetTypeName
// XP2 test 0x234ad00 AdjustDistrictTourismChange::GetTypeInfo
// XP2 test 0x24319c0 AdjustDistrictTourismChange::~AdjustDistrictTourismChange
// XP2 test 0x2484970 AdjustDistrictTourismChange::AdjustDistrictTourismChange

// XP2 test 0x234b6c0 AdjustExtraGreatWorkSlots::GetTypeName
// XP2 test 0x234b6d0 AdjustExtraGreatWorkSlots::GetTypeInfo
// XP2 test 0x2431b00 AdjustExtraGreatWorkSlots::~AdjustExtraGreatWorkSlots
// XP2 test 0x2487f30 AdjustExtraGreatWorkSlots::AdjustExtraGreatWorkSlots

// XP2 test 0x23d12a0 AdjustGreatWorkObjectNoTourism::GetTypeName
// XP2 test 0x23d12b0 AdjustGreatWorkObjectNoTourism::GetTypeInfo
// XP2 test 0x2437a40 AdjustGreatWorkObjectNoTourism::~AdjustGreatWorkObjectNoTourism
// XP2 test 0x25f5310 AdjustGreatWorkObjectNoTourism::AdjustGreatWorkObjectNoTourism

// XP2 test 0x23d13b0 AdjustGreatWorkObjectTourismModifier::GetTypeName
// XP2 test 0x23d13c0 AdjustGreatWorkObjectTourismModifier::GetTypeInfo
// XP2 test 0x2437a60 AdjustGreatWorkObjectTourismModifier::~AdjustGreatWorkObjectTourismModifier
// XP2 test 0x25f5870 AdjustGreatWorkObjectTourismModifier::AdjustGreatWorkObjectTourismModifier

// XP2 test 0x234e0a0 AdjustPlayerAlwaysFullReligiousTourism::GetTypeName
// XP2 test 0x234e0b0 AdjustPlayerAlwaysFullReligiousTourism::GetTypeInfo
// XP2 test 0x2431fa0 AdjustPlayerAlwaysFullReligiousTourism::~AdjustPlayerAlwaysFullReligiousTourism
// XP2 test 0x2492c00 AdjustPlayerAlwaysFullReligiousTourism::AdjustPlayerAlwaysFullReligiousTourism

// XP2 test 0x234e170 AdjustPlayerAutoThemedBuilding::GetTypeName
// XP2 test 0x234e180 AdjustPlayerAutoThemedBuilding::GetTypeInfo
// XP2 test 0x2431fc0 AdjustPlayerAutoThemedBuilding::~AdjustPlayerAutoThemedBuilding
// XP2 test 0x2493160 AdjustPlayerAutoThemedBuilding::AdjustPlayerAutoThemedBuilding

// XP2 test 0x23d3ef0 AdjustPlayerOverallTourismReduction::GetTypeName
// XP2 test 0x23d3f00 AdjustPlayerOverallTourismReduction::GetTypeInfo
// XP2 test 0x2437ee0 AdjustPlayerOverallTourismReduction::~AdjustPlayerOverallTourismReduction
// XP2 test 0x26015b0 AdjustPlayerOverallTourismReduction::AdjustPlayerOverallTourismReduction

// XP2 test 0x234ff70 AdjustPlayerReligiousTourismReduction::GetTypeName
// XP2 test 0x234ff80 AdjustPlayerReligiousTourismReduction::GetTypeInfo
// XP2 test 0x2432330 AdjustPlayerReligiousTourismReduction::~AdjustPlayerReligiousTourismReduction
// XP2 test 0x249bf70 AdjustPlayerReligiousTourismReduction::AdjustPlayerReligiousTourismReduction

// XP2 test 0x2350cf0 AdjustPlayerTourism::GetTypeName
// XP2 test 0x2350d00 AdjustPlayerTourism::GetTypeInfo
// XP2 test 0x2432450 AdjustPlayerTourism::~AdjustPlayerTourism
// XP2 test 0x249e580 AdjustPlayerTourism::AdjustPlayerTourism

// XP2 test 0x23a7f00 AdjustPlayerTourismFromNationalParks::GetTypeName
// XP2 test 0x23a7f10 AdjustPlayerTourismFromNationalParks::GetTypeInfo
// XP2 test 0x2436350 AdjustPlayerTourismFromNationalParks::~AdjustPlayerTourismFromNationalParks
// XP2 test 0x2590190 AdjustPlayerTourismFromNationalParks::AdjustPlayerTourismFromNationalParks

// XP2 test 0x23513f0 AdjustPlayerTradeRouteTourismModifier::GetTypeName
// XP2 test 0x2351400 AdjustPlayerTradeRouteTourismModifier::GetTypeInfo
// XP2 test 0x24324f0 AdjustPlayerTradeRouteTourismModifier::~AdjustPlayerTradeRouteTourismModifier
// XP2 test 0x24a0160 AdjustPlayerTradeRouteTourismModifier::AdjustPlayerTradeRouteTourismModifier

// XP2 test 0x236f2e0 GrantYieldPerGreatWorkInCity::GetTypeName
// XP2 test 0x236f2f0 GrantYieldPerGreatWorkInCity::GetTypeInfo
// XP2 test 0x2434ab0 GrantYieldPerGreatWorkInCity::~GrantYieldPerGreatWorkInCity
// XP2 test 0x24f3b20 GrantYieldPerGreatWorkInCity::GrantYieldPerGreatWorkInCity
