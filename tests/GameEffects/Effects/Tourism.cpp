#include "GameEffects/Effects/Tourism.hpp"
#include "PlayerAmountEffectFixture.hpp"

#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Effects/Growth.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "AmountEffectFixture.hpp"
#include "Simulation/Modifiers/EffectFactory.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace t = Simulation::Tourism;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

void thanh_tourism() {
    Test::ConstructionFixture f;
    PlotYield::DistrictState state{1, true};
    DistrictYields yields{f.yields, state, *f.p};
    yields.ChangeBaseYieldChange(3, 5);
    t::District district{yields};
    const std::string names[]{"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD", "YIELD_CULTURE"};
    Modifiers::ModifierArguments values{{"Amount", "100"}, {"YieldType", "YIELD_CULTURE"}};
    GameEffects::ArgumentProcessor args(values, {});
    GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier effect;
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
    Test::CityProductionFixture f;
    t::Rules rules{f.cities};
    t::City city{f.city, rules};
    GameEffects::Effects::AdjustCityTourism tourism;
    check(tourism.Initialize({.scaling_q8 = 135 * 256 + 255, .object = 3, .improvement = 2,
                              .boosts_wonders = true, .religious = true})
          && tourism.Apply(city, 12) && city.GetWonderTourismModifier() == 135
          && city.GetGreatWorkTourismModifier(3) == 135 && city.GetReligiousTourismModifier() == 135
          && city.GetImprovementTourismModifier(2) == 135, "resolved categories and scaling");
    const auto wrong = std::make_shared<GameEffects::Objects::ModifierObject>(1);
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
    GameEffects::Effects::AdjustCityTourismLateEras late;
    check(late.Initialize({.modifier_q8 = -257, .era = 3}) && late.Apply(culture)
          && culture.GetMinEraEnhancedTourism() == 3 && culture.GetEnhancedTourismModifier() == -2
          && late.Remove(culture) && culture.GetMinEraEnhancedTourism() == -1
          && !culture.GetEnhancedTourismModifier(), "floor signed Q8, reset both fields");

    auto improvement = Test::CreateAmount<GameEffects::Effects::AdjustCityImprovementTourism>(f, "3.03515625");
    auto parks = Test::CreateAmount<GameEffects::Effects::AdjustCityNationalParkTourism>(f, "3.03515625");
    auto features = Test::CreateAmount<GameEffects::Effects::AdjustCityTourismPerFeature>(f, "3.03515625");
    PlotYield::DistrictState state{1, true};
    DistrictYields yields{f.yields, state, *f.p};
    t::District district{yields};
    GameEffects::Effects::AdjustDistrictTourismChange change;
    const t::Arguments args{.amount_q8 = 3 * 256 + 9};
    check(Test::ApplyAmount(f, improvement, "m_kCulture") && city.GetImprovementTourismModifier() == 3
          && Test::RemoveAmount(f, improvement, "m_kCulture") && !city.GetImprovementTourismModifier(), "improvement rate");
    check(Test::ApplyAmount(f, parks, "m_kCulture") && city.GetNationalParkTourismModifier() == 3
          && Test::RemoveAmount(f, parks, "m_kCulture") && !city.GetNationalParkTourismModifier(), "park rate");
    check(Test::ApplyAmount(f, features, "m_kCulture") && city.GetTourismPerFeature() == 3
          && Test::RemoveAmount(f, features, "m_kCulture") && !city.GetTourismPerFeature(), "feature bonus");
    check(change.Initialize(args) && change.Apply(district) && district.GetTourismChange() == 3
          && change.Remove(district) && !district.GetTourismChange(), "district bonus");
}

void green_energy_effect() {
    Test::CityProductionFixture f;
    f.gameplay.Initialize(795);
    const auto resets = f.gameplay.GetResetCount();
    const auto& culture = f.city.GetCulture();
    using Green = GameEffects::Effects::AdjustCityGreenEnergyTourism;
    auto effect = Test::CreateAmount<Green>(f, "3");
    check(std::string_view(Green::GetTypeName()) == "EFFECT_ADJUST_CITY_GREEN_ENERGY_TOURISM" &&
          effect->SupportsRemove(), "removable green tourism effect");
    f.definition->arguments = {{"Amount", "-1.25"}, {"Amount", "50"}};
    check(effect->Initialize(f.params) && Test::ApplyAmount(f, effect, "m_kCulture") &&
          effect->Apply(f.subject, 0) && culture.GetTourismFromGreenEnergyModifier() == -4 &&
          Test::RemoveAmount(f, effect, "m_kCulture") && culture.GetTourismFromGreenEnergyModifier() == -2 &&
          effect->Remove(f.subject, 0) && !culture.GetTourismFromGreenEnergyModifier(), "first Amount floors signed Q8 and stacks");
    f.definition->arguments = {{"Modifier", "33"}, {"Amount", "invalid"}};
    check(effect->Initialize(f.params) && effect->Apply(f.subject, 0) && !culture.GetTourismFromGreenEnergyModifier(),
          "invalid numeric Amount clears the previous value");
    f.definition->arguments.clear();
    check(effect->Initialize(f.params) && effect->Remove(f.subject, 0) && !culture.GetTourismFromGreenEnergyModifier(),
          "missing Amount defaults to zero");

    f.definition->arguments = {{"Amount", "150.75"}};
    PlotYield::DistrictState state{1, true};
    DistrictWork district{state, f.p->index};
    district.id = 77;
    district.city_id = f.city.GetID();
    Modifiers::Events::Objects objects{f.cities, f.yields, [&](GameCore::Player::ComponentID key) {
        return key == district.GetComponentID(f.yields) ? &district : nullptr;
    }};
    const auto city = objects.MakeObject(&f.city);
    const auto wrong = std::make_shared<GameEffects::Objects::ModifierObject>(5);
    auto& base = static_cast<GameEffects::Effects::CityEffect&>(*effect);
    f.processor.players[0].valid = false;
    check(effect->Initialize(f.params) && !base.Apply(wrong, 0) && !base.Remove(wrong, 0) &&
          !base.Apply(city, 0) && !base.Remove(city, 0) && !culture.GetTourismFromGreenEnergyModifier(),
          "missing city interface and unavailable owner reject without changes");
    f.processor.players[0].valid = true;
    f.game.players[0].id = 0;
    const auto subject = objects.MakeObject(&district);
    check(base.Apply(city, 0) && culture.GetTourismFromGreenEnergyModifier() == 150 &&
          !base.CityEffect::Remove(&f.city) && culture.GetTourismFromGreenEnergyModifier() == 150 &&
          base.Remove(city, 0) && !culture.GetTourismFromGreenEnergyModifier(),
          "dispatch forwards the city override, default removal returns false");
    check(base.Apply(subject, 0) && culture.GetTourismFromGreenEnergyModifier() == 150,
          "district exposes its owning city");
    district.id = 78;
    check(!base.Apply(subject, 0) && !base.Remove(subject, 0) && culture.GetTourismFromGreenEnergyModifier() == 150,
          "stale district cannot apply or remove");
    district.id = 77;
    check(base.Remove(subject, 0) && !culture.GetTourismFromGreenEnergyModifier(),
          "district lookup runs on each call");
    check(f.gameplay.GetSeed() == 795 && f.gameplay.GetResetCount() == resets &&
          !f.gameplay.GetCallCount() && !f.map_rng.calls, "effect calls leave RNG unchanged");
}

void green_energy_dispatch() {
    Test::CityProductionFixture f;
    f.gameplay.Initialize(917431);
    const auto resets = f.gameplay.GetResetCount();
    f.game.players[0].id = 0;
    f.processor.players[0].valid = true;
    const auto city = f.objects.MakeObject(&f.city);
    t::Rules rules{f.cities};
    t::City view{f.city, rules};
    t::Player player{0, {&view, 1}};
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->type = 19;
    def->id = "green";
    def->owner_limit = 1;
    def->arguments = {{"Amount", "75.25", "Double", "", ""}};
    GameEffects::ArgumentFunction twice{"Double", false,
        [&](auto input, const auto&, const auto&, auto& output, const auto& owner) {
            check(owner == city && input == 75 * 256 + 64, "effect initialization sees owner and Q8 Amount");
            output = 2 * input;
            return true;
        }};
    using Green = GameEffects::Effects::AdjustCityGreenEnergyTourism;
    Modifiers::ModifierRegistry registry;
    Modifiers::RegisterEffect<Green>(registry, f.effects);
    check(registry.effects.empty(), "unlisted effect skipped");
    registry.rows.push_back({GameCore::Utilities::MakeHash("COLLECTION_OWNER"),
                             GameCore::Utilities::MakeHash(Green::GetTypeName()), def->type});
    Modifiers::RegisterEffect<Green>(registry, f.effects);
    auto& system = f.effects.GetModifierSystem();
    system.Initialize(registry);
    system.AddModifierDefinition(def);
    GameEffects::ArgumentFunction::Add(&twice);
    auto attached = system.AttachModifier(city, def->id, true);
    GameEffects::ArgumentFunction::Remove(&twice);
    const auto& power = f.city.GetPower();
    const auto& culture = f.city.GetCulture();
    check(!attached.code && attached.modifier && culture.GetTourismFromGreenEnergyModifier() == 150 &&
          !player.GetTourism() && !power.GetFreePower(), "activated modifier waits for free power");
    check(system.AttachModifier(city, def->id, true).code == 4 &&
          culture.GetTourismFromGreenEnergyModifier() == 150, "owner limit prevents duplicate application");

    auto& power_rules = f.city.turn.power_rules;
    int recalculations = 0;
    power_rules.signal = [&](bool) { ++recalculations; };
    GameEffects::Effects::AdjustCityFreePower wind;
    auto boost = Test::CreateAmount<GameEffects::Effects::AdjustModifiedFreePowerInCity>(f, "50");
    GameEffects::Effects::AdjustCityRequiredPower demand;
    const GrowthEffects::PowerTarget target{&f.city, f.p->location};
    check(wind.Initialize(3 * 256, "FREE_POWER_SOURCE_WIND") && wind.Apply(target, power_rules) &&
          demand.Initialize(7 * 256) && demand.Apply(f.city, power_rules) && power.GetMissingPower() == 4 * 256 &&
          !view.GetReligiousTourism() && view.GetNonreligiousTourism() == 4 && player.GetTourism() == 4 * 256,
          "tourism uses free supply even below demand");
    check(boost->Apply(f.subject, 0) && power.GetFreePower() == 1152 &&
          view.GetTourism() == 6 && player.GetTourism() == 6 * 256 && recalculations == 3,
          "apply power bonus before whole power conversion and green scaling");
    attached.modifier->Deactivate();
    check(!culture.GetTourismFromGreenEnergyModifier() && !player.GetTourism() &&
          power.GetFreePower() == 1152 && recalculations == 3, "removing the rate leaves power intact");
    attached.modifier->Activate();
    check(player.GetTourism() == 6 * 256 && boost->Remove(f.subject, 0) &&
          player.GetTourism() == 4 * 256 && wind.Remove(target, power_rules) &&
          !player.GetTourism() && demand.Remove(f.city, power_rules) && recalculations == 6,
          "reactivation sees current power and both power effects can be removed");
    attached.modifier->Deactivate();
    check(!culture.GetTourismFromGreenEnergyModifier() && f.gameplay.GetSeed() == 917431 &&
          f.gameplay.GetResetCount() == resets && !f.gameplay.GetCallCount() && !f.map_rng.calls,
          "modifier and power transitions leave RNG unchanged");
}

void player_rules() {
    Test::PlayerAmountFixture f;
    auto& player = f.grants.State(0).culture;
    const t::Arguments args{.amount_q8 = 50 * 256 + 9, .modifier_q8 = 7 * 256 + 1, .enable = true};
    GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism full;
    check(full.Initialize(args) && full.Apply(player) && player.IsAlwaysFullReligiousTourism()
          && full.Remove(player) && !player.IsAlwaysFullReligiousTourism(), "enable and invert");
    GameEffects::Effects::AdjustPlayerReligiousTourismReduction religion;
    check(religion.Initialize(args) && religion.Apply(player) && player.GetReligiousTourismReduction() == 7
          && religion.Remove(player) && !player.GetReligiousTourismReduction(), "religious reduction");
    GameEffects::Effects::AdjustPlayerOverallTourismReduction overall;
    check(overall.Initialize(args) && overall.Apply(player) && player.GetOverallTourismReduction() == 7
          && overall.Remove(player) && !player.GetOverallTourismReduction(), "overall reduction");
    auto rate = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerTourism>(f, "50.03515625");
    check(rate->Apply(f.recipient, 0) && player.GetTourismModifier() == 50
          && rate->Remove(f.recipient, 0) && !player.GetTourismModifier(), "player modifier");
    auto route = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>(f, "50.03515625");
    check(route->Apply(f.recipient, 0) && player.GetExtraTradeRouteTourismModifier() == 50
          && route->Remove(f.recipient, 0) && !player.GetExtraTradeRouteTourismModifier(), "trade route");
    GameCore::Game::NationalParks parks{f.builder};
    auto bonus = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>(f, "50.03515625");
    check(bonus->Apply(f.recipient, 0) && parks.GetTourismNationalParksModifier(0) == 384
          && bonus->Remove(f.recipient, 0) && parks.GetTourismNationalParksModifier(0) == 256, "founder park modifier");
}

void work_rules() {
    Test::PlayerAmountFixture f;
    auto& player = f.grants.State(0).culture;
    auto& culture = f.city.turn.culture;
    const t::Arguments args{.amount_q8 = 2 * 256 + 1, .change_q8 = 257, .scaling_q8 = 175 * 256,
                            .object = 3, .yield = 2, .building = 1, .slot = 4, .no_tourism = true};
    GameEffects::Effects::AdjustCityGreatWorkYield work;
    check(work.Initialize(args) && work.Apply(culture) && culture.GetGreatWorkYieldChange(3, 2) == 1
          && culture.GetGreatWorkYieldModifier(3, 2) == 100 && work.Remove(culture)
          && culture.great_work_yields.empty(), "nonzero change overrides scaling");
    check(work.Initialize({.change_q8 = 255, .scaling_q8 = 135 * 256, .object = 3, .yield = 2})
          && work.Apply(culture) && culture.GetGreatWorkYieldModifier(3, 2) == 135
          && work.Remove(culture) && culture.great_work_yields.empty(), "fractional change becomes zero");

    player.great_work_tourism.emplace_back().type = 3;
    GameEffects::Effects::AdjustGreatWorkObjectTourismModifier modify;
    check(modify.Initialize(args) && modify.Apply(player) && modify.Apply(player)
          && t::GetGreatWorkObjectTourismModifier(player, 3) == 4 && modify.Remove(player)
          && t::GetGreatWorkObjectTourismModifier(player, 3) == 2, "object modifiers accumulate");
    GameEffects::Effects::AdjustGreatWorkObjectNoTourism disable;
    check(disable.Initialize(args) && disable.Apply(player) && t::GetGreatWorkObjectNoTourism(player, 3)
          && disable.Remove(player) && !t::GetGreatWorkObjectNoTourism(player, 3), "object exclusion");
    auto tourism = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>(f, "2.00390625");
    check(tourism->Apply(f.recipient, 0) && t::GetAllGreatWorksTourismReplacement(player) == 2
          && tourism->Remove(f.recipient, 0) && t::GetAllGreatWorksTourismReplacement(player) == -2,
          "tourism removal assigns negative replacement");
    auto yields = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>(f, "2.00390625");
    check(yields->Apply(f.recipient, 0) && player.GetAllGreatWorksYieldReplacement() == 2
          && yields->Remove(f.recipient, 0) && player.GetAllGreatWorksYieldReplacement() == -2,
          "yield removal assigns negative replacement");
    GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots threshold;
    check(threshold.Initialize(args) && threshold.Apply(player) && player.GetAutoThemedBuildingsWithXSlots() == 2
          && threshold.Remove(player) && player.GetAutoThemedBuildingsWithXSlots() == -2,
          "ordinary threshold removal");
    check(threshold.Initialize({.amount_q8 = 3 * 256, .is_wonder = true}) && threshold.Apply(player)
          && player.GetAutoThemedWondersWithXSlots() == 3 && threshold.Remove(player)
          && player.GetAutoThemedWondersWithXSlots() == -3 && player.GetAutoThemedBuildingsWithXSlots() == -2,
          "separate wonder threshold");

    PlayerBuildingProduction production{{-1, 0}};
    GameEffects::Effects::AdjustPlayerAutoThemedBuilding theme;
    check(theme.Initialize(args) && theme.Apply(player, production) && theme.building == 0
          && player.GetAutoThemedBuilding() == 0 && theme.Apply(player, production)
          && theme.building == -1 && player.GetAutoThemedBuilding() == 0
          && theme.Remove(player) && player.GetAutoThemedBuilding() == -1, "remap stored building on each apply");

    t::Rules rules{f.cities};
    Relics::Rules defs;
    defs.buildings = {{{{1, 1}}}};
    defs.definitions = {{3}, {4}};
    Relics::Culture game{f.gameplay, defs};
    for (int type : {0, 1, 0}) game.works.emplace_back(type, 0, "", 1);
    rules.great_works = &game;
    f.city.buildings.entries = {{5}};
    Relics::Buildings slots{f.city.identity, f.city.buildings};
    t::City city{f.city, rules, &slots};
    GameEffects::Effects::AdjustExtraGreatWorkSlots extra;
    check(extra.Initialize(args) && extra.Apply(slots, production, defs) && slots.GetNumGreatWorkSlots(0) == 3
          && slots.GetGreatWorkSlotType(0, 2) == 4 && !extra.SupportsRemove() && !extra.Remove(slots)
          && slots.GetNumGreatWorkSlots(0) == 3, "permanent slots on replacement");
    slots.works.front().slots = {{1, 0}, {4, 1}, {4, 2}};
    GameEffects::Effects::GrantYieldPerGreatWorkInCity grant;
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

// XP2 test 0x25e6450 AdjustAutoThemedBuildingsWithXSlots::AdjustAutoThemedBuildingsWithXSlots

// XP2 test 0x2473250 AdjustCityGreatWorkYield::AdjustCityGreatWorkYield

// XP2 test 0x257edd0 AdjustCityTourism::AdjustCityTourism

// XP2 test 0x2479a10 AdjustCityTourismLateEras::AdjustCityTourismLateEras

// XP2 test 0x2484410 AdjustDistrictTourismAdjacencyYieldModifier::AdjustDistrictTourismAdjacencyYieldModifier

// XP2 test 0x2484970 AdjustDistrictTourismChange::AdjustDistrictTourismChange

// XP2 test 0x2487f30 AdjustExtraGreatWorkSlots::AdjustExtraGreatWorkSlots

// XP2 test 0x25f5310 AdjustGreatWorkObjectNoTourism::AdjustGreatWorkObjectNoTourism

// XP2 test 0x25f5870 AdjustGreatWorkObjectTourismModifier::AdjustGreatWorkObjectTourismModifier

// XP2 test 0x2492c00 AdjustPlayerAlwaysFullReligiousTourism::AdjustPlayerAlwaysFullReligiousTourism

// XP2 test 0x2493160 AdjustPlayerAutoThemedBuilding::AdjustPlayerAutoThemedBuilding

// XP2 test 0x26015b0 AdjustPlayerOverallTourismReduction::AdjustPlayerOverallTourismReduction

// XP2 test 0x249bf70 AdjustPlayerReligiousTourismReduction::AdjustPlayerReligiousTourismReduction

// XP2 test 0x24f3b20 GrantYieldPerGreatWorkInCity::GrantYieldPerGreatWorkInCity
