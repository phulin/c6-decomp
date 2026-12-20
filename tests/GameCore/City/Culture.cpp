#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/DistrictYields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Player/CultureRows.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Player/Stats.hpp"

#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include <array>
#include <iostream>
#include <memory>
#include <new>
#include <stdexcept>
#include <string>

namespace {
using Simulation::Test::CultureRows::BuildingFavor;
using Simulation::Test::CultureRows::Location;
using Simulation::Test::CultureRows::TourismFavor;
using namespace Simulation;
namespace t = Simulation::Tourism;
using t::Int;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : Test::ConstructionFixture {
    t::Rules rules{cities};
    t::City tourism{city, rules};
    Initialization::GrantPlayer& player = grants.players.at(0);
    Fixture() {
        cities.BindPlotYields(yields);
        city.view.location = city.identity.location;
        city.faith.Initialize(city.view);
    }
};

bool fresh(const GameCore::City::Culture& c) {
    return !c.parent && !c.stored_q8 && !c.plots_acquired && !c.plots_from_culture
        && !c.expansion_modifier && !c.expended_person_tiles && c.next_plot == -1 && !c.per_feature
        && !c.citizens_per_work && !c.no_expansion && c.tourism_modifiers.empty() && c.min_era == -1
        && !c.enhanced_percent && !c.improvement_percent && !c.park_percent && !c.green_percent
        && c.great_work_yields.empty();
}

void culture_lifetime() {
    Fixture f;
    f.gameplay.Initialize(31337);
    const auto resets = f.gameplay.GetResetCount();
    alignas(GameCore::City::Culture) std::byte storage[sizeof(GameCore::City::Culture)];
    auto* component = ::new (storage) GameCore::City::Culture(GameCore::City::Culture::Construct());
    check(fresh(*component), "unbound culture defaults");
    bool rejected = false;
    try { (void)component->EditCity(); }
    catch (const std::logic_error&) { rejected = true; }
    check(rejected && fresh(*component), "unbound edit leaves culture untouched");
    component->Initialize(f.city);
    component->EditCity().name = "Harbor";
    component->tourism_modifiers.push_back({3, 4, true, false, 120, 6});
    component->ChangeGreatWorkYieldModifier(1, 2, 3, 4);
    std::destroy_at(component);
    check(f.city.name == "Harbor" && &f.city.turn.culture.EditCity() == &f.city,
          "destroying an independent component keeps the borrowed city live");
    auto* reused = ::new (storage) GameCore::City::Culture(GameCore::City::Culture::Construct());
    check(fresh(*reused), "reuse starts with neither modifiers nor a parent");
    std::destroy_at(reused);
    check(f.gameplay.GetSeed() == 31337 && f.gameplay.GetResetCount() == resets &&
          !f.gameplay.GetCallCount() && !f.map_rng.calls, "culture lifetime preserves RNG");
}

void culture_assignment() {
    Fixture f;
    auto& source = f.city.EditCulture();
    check(&source == &f.city.GetCulture() && &source.EditCity() == &f.city, "live culture edit");
    source.stored_q8 = -513;
    source.plots_acquired = 11;
    source.plots_from_culture = 3;
    source.expansion_modifier = -12;
    source.expended_person_tiles = 5;
    source.next_plot = 79;
    f.city.EditCulture().ChangeLoyaltyFromGreatWorksCitizen(-2);
    source.no_expansion = true;
    source.SetMinEraEnhancedTourismModifier(4, -8);
    source.ChangeGreatWorkYieldModifier(2, 4, 3, 125);
    source.ChangeGreatWorkYieldModifier(2, 4, 7, 150);
    source.ChangeTourism(GameCore::ImprovementTypes(1), GameCore::GreatWorkObjectTypes(2), false, true, 120, 10);
    source.ChangeTourism(GameCore::ImprovementTypes(3), GameCore::GreatWorkObjectTypes(2), true, false, 140, -1);
    f.tourism.ChangeImprovementTourismModifier(-19);
    f.tourism.ChangeNationalParkTourismModifier(20);
    f.tourism.ChangeTourismPerFeature(9);
    source.ChangeTourismFromGreenEnergyModifier(33);
    auto& other = f.cities.players[1].cities.try_emplace(44, WorkerCityID{1, 44},
        f.grants.State(1).religion).first->second;
    auto& target = other.turn.culture;
    t::City view{other, f.rules};
    target.ChangeTourism(GameCore::ImprovementTypes(7), GameCore::GreatWorkObjectTypes(7), true, true, 110, 13);
    target.ChangeGreatWorkYieldModifier(7, 4, 1, 50);
    check(&(target = source) == &target && &target.EditCity() == &f.city &&
          &target.GetPlayer(f.grants) == &f.grants.State(0), "assignment copies the parent and returns the target");
    check(target.stored_q8 == -513 && target.plots_acquired == 11 && target.plots_from_culture == 3 &&
          target.expansion_modifier == -12 && target.expended_person_tiles == 5 && target.next_plot == 79 &&
          view.GetTourismPerFeature() == 9 && other.identity.GetLoyaltyFromGreatWorksCitizen() == -2 &&
          target.no_expansion && target.min_era == 4 && target.enhanced_percent == -8 &&
          view.GetImprovementTourismModifier() == -19 && view.GetNationalParkTourismModifier() == 20 &&
          target.GetTourismFromGreenEnergyModifier() == 33, "all culture counters survive assignment");
    f.city.turn.power.m_xFreePower.raw = 10 * 256;
    other.turn.power.m_xFreePower.raw = 22 * 256;
    check(target.GetTourismFromGreenEnergy() == 3 && view.GetNonreligiousTourism() == 3,
          "copied culture reads power through its borrowed parent");
    target.Initialize(other);
    check(target.GetTourismFromGreenEnergy() == 7 && view.GetNonreligiousTourism() == 7,
          "rebound culture reads power from the new city without changing its modifier");
    target = target;
    check(&target.EditCity() == &other && view.modifiers == f.tourism.modifiers &&
          target.great_work_yields == source.great_work_yields && target.GetGreatWorkYieldChange(2, 4) == 3 &&
          view.GetGreatWorkTourismModifier(2) == 160, "ordered lists survive rebind and self assignment");
    source.great_work_yields.clear();
    f.tourism.modifiers.front().percent = 200;
    check(target.GetGreatWorkYieldModifier(2, 4) == 187 && view.modifiers.front().percent == 120,
          "source mutations leave the copies intact");
    target.Reset();
    check(fresh(target) && view.modifiers.empty() && !view.GetTourismPerFeature() &&
          !other.identity.GetLoyaltyFromGreatWorksCitizen() && !target.expended_person_tiles &&
          source.stored_q8 == -513 && f.tourism.modifiers.size() == 2,
          "archive reset clears borrowed parent and both lists in existing views");
    target.Initialize(other);
    check(&target.EditCity() == &other && !f.gameplay.calls && !f.map_rng.calls,
          "reset permits rebinding without draws");
}

void culture_binding() {
    Fixture f;
    auto& culture = f.city.turn.culture;
    check(&culture.GetCity() == &f.city && &culture.GetPlayer(f.grants) == &f.player
          && &culture.EditPlayer(f.grants) == &f.player, "record constructor binds the live owner");
    auto& other = f.cities.players[1].cities.try_emplace(44, WorkerCityID{1, 44},
        f.grants.State(1).religion).first->second;
    GameCore::City::Culture view{.stored_q8 = 11};
    view.Initialize(f.city);
    view.Initialize(other);
    check(&view.GetCity() == &other && &view.GetPlayer(f.grants) == &f.grants.State(1)
          && view.stored_q8 == 11, "initialize replaces only parent");
    auto& yields = f.city.yields.emplace(f.city.city, f.city.GetCitizens(), f.queue, f.yields, f.city.plot_state);
    yields.effects[4].project_q8 = 333;
    check(culture.GetCultureYield() == 333, "culture query keeps Q8 fraction");
    yields.effects[4].project_q8 = 512;
    BorderExpansion border{f.map, f.gameplay, true, true, true, 100, 4, 1.5f};
    border.buyable_plots = [] { return std::vector<Int>{}; };
    check(culture.GetTurnsLeft(border, f.grants.economic) == 50, "live city expansion estimate");
    culture.DoBorderExpansion(border, f.grants.economic);
    check(culture.stored_q8 == 512 && !f.gameplay.GetCallCount(), "live border accumulation");
}

void work_yields() {
    Fixture f;
    auto& culture = f.city.turn.culture;
    culture.ChangeGreatWorkYieldModifier(0, 4, 0, 0);
    check(culture.great_work_yields.empty() && !culture.GetGreatWorkYieldChange(0, 4)
          && culture.GetGreatWorkYieldModifier(0, 4) == 100, "empty change ignored");
    culture.ChangeGreatWorkYieldModifier(0, 4, 2, 125);
    culture.ChangeGreatWorkYieldModifier(0, 4, 2, 125);
    culture.ChangeGreatWorkYieldModifier(0, 4, 3, 150);
    culture.ChangeGreatWorkYieldModifier(0, 4, -1, 90);
    culture.ChangeGreatWorkYieldModifier(0, 3, 4, -5);
    culture.ChangeGreatWorkYieldModifier(1, 4, 5, 0);
    check(culture.GetGreatWorkYieldModifier(0, 4) == 210 && culture.GetGreatWorkYieldChange(0, 4) == 2
          && culture.GetGreatWorkYieldModifier(0, 3) == 100 && culture.GetGreatWorkYieldChange(0, 3) == 4,
          "first positive change and truncated sequential percentage products");
    culture.ChangeGreatWorkYieldModifier(0, 4, -2, 0);
    check(culture.great_work_yields.size() == 6, "both values must match");
    culture.ChangeGreatWorkYieldModifier(0, 4, -2, -125);
    check(culture.great_work_yields.size() == 4 && culture.GetGreatWorkYieldChange(0, 4) == 3
          && culture.GetGreatWorkYieldModifier(0, 4) == 135, "remove all exact pairs");
    culture.ChangeGreatWorkYieldModifier(2, 4, 0, INT32_MAX);
    check(culture.GetGreatWorkYieldModifier(2, 4) == -1, "product narrows before division");

    auto& city = f.tourism;
    Relics::Rules defs;
    defs.relic_object = 1;
    defs.definitions = {{0, -1, {}, "A"}, {0, -1, {}, "A"}, {0}, {1}};
    defs.buildings = {{{{0, 3, 0, 50, true}}}, {{{1, 1}}}};
    Relics::Culture game{f.gameplay, defs};
    for (Int type : {0, 1, 2, 3, -1}) game.works.emplace_back(type, 0, "", 1);
    Relics::Buildings slots{f.city.identity, f.city.buildings,
        {{0, {{0, 0}, {0, 1}, {0, 2}, {0, 4}, {0}}}, {1, {{1, 3}}}}};
    city.buildings = &slots;
    f.rules.great_works = &game;
    f.rules.buildings = {{false, -1, -1, 8, 1}, {}};
    f.rules.works = {{0, false, {{4, 2}, {-1, 3}, {5, 7}}},
                     {0, false, {{4, 9}}}, {0, false, {{4, 8}}}, {0, false, {{4, 4}}}};
    check(city.GetBuildingYieldFromGreatWorks(4, 0) == 6 + 5 + 4
          && city.GetBuildingYieldFromGreatWorks(4, 1) == 9
          && !city.GetBuildingYieldFromGreatWorks(4, 2)
          && city.GetYieldFromGreatWorks(4) == 24 && city.GetYieldFromGreatWorks(3) == 12,
          "duplicate and anonymous creators, flat amounts even for absent yield rows");
    slots.works[0].slots.resize(2);
    defs.definitions[1].person = "B";
    check(city.GetBuildingYieldFromGreatWorks(4, 0) == 33, "theme scales whole building after per-work truncation");
    f.player.culture.ChangeAllGreatWorksYieldReplacement(80);
    auto& yields = f.city.yields.emplace(f.city.city, f.city.GetCitizens(), f.queue, f.yields, f.city.plot_state);
    yields.great_work_source = &city;
    yields.effects[4].great_works = 777;
    check(city.GetBuildingYieldFromGreatWorks(4, 0) == 39 && culture.GetCultureYield() == 48 * 256,
          "live work output and replacement enter city culture");
    slots.works[1].slots[0].work = -1;
    check(culture.GetCultureYield() == 39 * 256 && !f.gameplay.GetCallCount(), "slot change visible without draws");

    // Feed the same building through both paths of the player culture turn.
    f.city.buildings.entries = {{17}, {18}};
    f.rules.works[0].tourism = 5;
    f.culture.eras = {{2}};
    culture.SetMinEraEnhancedTourismModifier(0, 50);
    std::array majors{Simulation::Civics::Major{0, 0, f.player.culture}, Simulation::Civics::Major{1, 1, f.grants.State(1).culture}};
    majors[0].met.set(1);
    majors[1].era = 0;
    const std::array cities{Simulation::Civics::TourismCity{.live = &city}};
    const Simulation::Civics::TourismWorld world{majors[0], majors, 2, cities};
    const CityYields* rates[]{&yields};
    Simulation::Civics::CultureTurn turn;
    turn.yield.cities = rates;
    turn.tourism = &world;
    f.player.culture.DoCulture(f.culture, turn);
    check(f.player.culture.overflow_q8 == 39 * 256 && f.player.culture.GetTourismOn(1) == 7 * 256
          && f.player.culture.locations == eastl::vector<GameCore::Player::TourismLocation>{Location(17, 5)}
          && !f.gameplay.GetCallCount(), "one culture turn uses live yields, locations and enhanced tourism");
}

void recording() {
    Fixture f;
    auto& c = f.tourism;
    auto& player = f.player.culture;
    auto& out = player.locations;
    using List = eastl::vector<GameCore::Player::TourismLocation>;
    player.ChangeTourismModifier(50);
    PlotYield::DistrictState state{1, true};
    DistrictYields yields{f.yields, state, *f.neighbor(1)};
    yields.ChangeBaseYieldChange(3, 7);
    t::District district{yields, 3}, penalty{yields, -2};
    district.adjacency_percent[3] = 100;
    district.allows_holy_city = true;
    const t::District* districts[]{nullptr, &district, &penalty};
    c.districts = districts;
    const Int site = yields.plot.index;
    c.RecordTourismFromDistricts();
    check(out == List{Location(site, 4)}, "positive flat district only");
    out.clear();
    std::array roster{&f.city.faith};
    f.religions.ever_alive_cities = roster;
    f.player.religion.Values().holy_city = f.city.view.location;
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(-1), GameCore::GreatWorkObjectTypes(-1), false, true, 140, 1);
    c.RecordTourismFromDistricts();
    check(out == List{Location(site, 20)}, "holy and flat entries truncate separately");

    out.clear();
    f.plot.improvement = 0;
    f.defs.improvements = {{71}};
    f.rules.improvements[71] = {0xd73035a6, 0, 0};
    Simulation::Test::SetResearchNodes(f.culture, {{0}});
    Simulation::Test::SetResearchNodes(f.techs, {{0}});
    f.player.techs.acquired = {true};
    c.RecordTourismFromImprovements();
    check(out.empty(), "missing civic skips recording");
    player.acquired = {true};
    f.plot.appeal = 0;
    c.RecordTourismFromImprovements();
    check(out == List{Location(f.p->index, 0)}, "eligible zero amount creates location");
    out.clear();
    f.plot.appeal = 5;
    f.other(2) = f.plot;
    f.other(2).city_id = 44;
    f.other(2).feature = 1;
    f.other(3) = f.plot;
    f.other(3).improvement = -1;
    f.other(3).feature = 1;
    c.RecordTourismFromFeatures();
    check(out.empty(), "nonpositive feature rate");
    c.ChangeTourismPerFeature(3);
    c.RecordTourismFromFeatures();
    check(out == List{Location(f.neighbor(3)->index, 4)}, "owned features only");
    out.clear();
    Relics::Rules defs;
    defs.relic_object = 1;
    defs.definitions = {{1}, {2}};
    defs.buildings = {{{{0, 2}}}, {{{0, 1}}}};
    Relics::Culture game{f.gameplay, defs};
    for (Int type : {0, 1}) game.works.emplace_back(type, 0, "", 1);
    Relics::Buildings slots{f.city.identity, f.city.buildings, {{0, {{0, 0}, {0, 1}}}, {1, {{0}}}}};
    c.buildings = &slots;
    f.rules.great_works = &game;
    f.rules.music = 2;
    f.rules.works = {{1}, {3}};
    f.rules.buildings = {{}, {}, {true}, {true}, {true}};
    f.city.buildings.entries = {{23}, {24}, {25}, {26, -1, true}, {}};
    c.RecordTourismFromGreatWorks();
    check(out == List{Location(23, 6)}, "combine both groups before player modifier and skip empty building");
    out.clear();
    f.config.eras = {{10, 3}};
    f.game.players[0].era = 0;
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(-1), GameCore::GreatWorkObjectTypes(-1), true, false, 150, 9);
    c.RecordTourismFromWonders();
    check(out == List{Location(25, 9)}, "record active wonder only");
    out.clear();
    f.city.EditCulture().ChangeTourismFromGreenEnergyModifier(100);
    f.city.turn.power.m_xFreePower.raw = 7 * 256;
    c.RecordTourism();
    check(out == List{Location(site, 20), Location(f.p->index, 7), Location(f.neighbor(3)->index, 4),
                      Location(23, 6), Location(25, 9)},
          "ordered city recording excludes green and adjacency amounts");
    const std::array cities{Simulation::Civics::TourismCity{.live = &c}};
    const Simulation::Civics::Major me{0, 0, player};
    Simulation::Civics::TourismWorld world{me, {}, 1, cities};
    player.RecordTourism(world);
    check(out == List{Location(site, 40), Location(f.p->index, 14), Location(f.neighbor(3)->index, 8),
                      Location(23, 12), Location(25, 18)}
          && !f.gameplay.GetCallCount(), "player records the live city output");
}

void enhanced_era() {
    Fixture f;
    auto& c = f.city.turn.culture;
    auto& player = f.player.culture;
    f.culture.eras = {{4}, {1}, {7}};
    const Simulation::Civics::Major me{0, 0, player};
    Simulation::Civics::Major other{1, 1, f.grants.State(1).culture};
    const std::array cities{Simulation::Civics::TourismCity{.nonreligious = 999, .live = &f.tourism}};
    Simulation::Civics::TourismWorld world{me, {}, 2, cities};
    f.city.EditCulture().ChangeTourismFromGreenEnergyModifier(100);
    f.city.turn.power.m_xFreePower.raw = 5 * 256;
    check(c.GetMinEraEnhancedTourism() == -1 && !c.GetEnhancedTourismModifier(), "default era");
    c.SetMinEraEnhancedTourismModifier(0, 50);
    other.era = 1;
    check(c.GetMinEraEnhancedTourism() == 0 && c.GetEnhancedTourismModifier() == 50
          && player.ComputeTourismOn(f.culture, world, other) == 5 * 256, "earlier chronology");
    other.era = 0;
    check(player.ComputeTourismOn(f.culture, world, other) == 7 * 256, "inclusive chronology and truncation");
    c.SetMinEraEnhancedTourismModifier(1, -50);
    f.city.turn.power.m_xFreePower.raw = 6 * 256;
    check(player.ComputeTourismOn(f.culture, world, other) == 3 * 256, "live rate and power");
}

void tourism_modifiers() {
    Fixture f;
    auto& c = f.tourism;
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(1), GameCore::GreatWorkObjectTypes(2), false, true, 150, 7);
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(1), GameCore::GreatWorkObjectTypes(2), false, true, 80, 7);
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(1), GameCore::GreatWorkObjectTypes(2), false, true, 90, 8);
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(1), GameCore::GreatWorkObjectTypes(2), true, false, 120, 7);
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(2), GameCore::GreatWorkObjectTypes(3), true, true, 200, 7);
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(2), GameCore::GreatWorkObjectTypes(3), true, true, 0, 7);
    check(c.modifiers.size() == 5 && c.GetReligiousTourismModifier() == 220
          && c.GetWonderTourismModifier() == 220 && c.GetGreatWorkTourismModifier(2) == 140
          && c.GetImprovementTourismModifier(2) == 200 && c.GetGreatWorkTourismModifier(4) == 100,
          "add percentage offsets from 100 for each matching category");
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(1), GameCore::GreatWorkObjectTypes(2), false, true, -1, 7);
    check(c.modifiers.size() == 3 && c.modifiers.front().source == 8
          && c.GetImprovementTourismModifier(1) == 110 && c.GetReligiousTourismModifier() == 190,
          "remove all matching sources regardless of percentage");
    c.ChangeImprovementTourismModifier(-3);
    c.ChangeImprovementTourismModifier(5);
    c.ChangeNationalParkTourismModifier(12);
    c.ChangeNationalParkTourismModifier(-16);
    c.ChangeTourismPerFeature(INT32_MAX);
    c.ChangeTourismPerFeature(1);
    check(c.GetImprovementTourismModifier() == 2 && c.GetNationalParkTourismModifier() == -4
          && c.GetTourismPerFeature() == INT32_MIN, "signed city counters wrap");
}

void green_energy() {
    Fixture f;
    f.gameplay.Initialize(917);
    const auto resets = f.gameplay.GetResetCount();
    auto& culture = f.city.EditCulture();
    culture.Reset();
    check(!culture.GetTourismFromGreenEnergyModifier() && !culture.GetTourismFromGreenEnergy(),
          "zero rate after reset skips parent lookup");
    culture.ChangeTourismFromGreenEnergyModifier(INT32_MAX);
    culture.ChangeTourismFromGreenEnergyModifier(1);
    check(culture.GetTourismFromGreenEnergyModifier() == INT32_MIN && !culture.GetTourismFromGreenEnergy(),
          "wrapped negative rate skips parent lookup");
    culture.ChangeTourismFromGreenEnergyModifier(-1);
    bool rejected = false;
    try { (void)culture.GetTourismFromGreenEnergy(); }
    catch (const std::logic_error&) { rejected = true; }
    check(rejected && culture.GetTourismFromGreenEnergyModifier() == INT32_MAX,
          "positive rate needs a parent and failed lookup preserves the rate");
    culture.Initialize(f.city);
    culture.ChangeTourismFromGreenEnergyModifier(-1073741822);
    f.city.turn.power.m_xFreePower.raw = -256;
    check(!culture.GetTourismFromGreenEnergy(), "negative power ignored");
    f.city.turn.power.m_xFreePower.raw = 3 * 256;
    check(culture.GetTourismFromGreenEnergy() == -10737418,
          "three times 1073741825 wraps before signed division toward zero");
    check(f.gameplay.GetSeed() == 917 && f.gameplay.GetResetCount() == resets &&
          !f.gameplay.GetCallCount() && !f.map_rng.calls, "green rate and power queries preserve RNG");
}

void power_and_districts() {
    Fixture f;
    auto& c = f.tourism;
    f.city.turn.power.m_xFreePower.raw = 3 * 256 + 255;
    auto& culture = f.city.EditCulture();
    culture.ChangeTourismFromGreenEnergyModifier(-10);
    check(culture.GetTourismFromGreenEnergyModifier() == -10 && !culture.GetTourismFromGreenEnergy(),
          "nonpositive green modifier");
    culture.ChangeTourismFromGreenEnergyModifier(160);
    check(culture.GetTourismFromGreenEnergy() == 4, "drop free power fraction before scaling");
    f.city.turn.power.free_percent = 100;
    check(culture.GetTourismFromGreenEnergy() == 10, "modified free power");
    f.city.turn.power.m_xFreePower.raw = 127;
    check(!culture.GetTourismFromGreenEnergy(), "no whole power");

    PlotYield::DistrictState state{1, true};
    DistrictYields yields{f.yields, state, *f.p};
    yields.ChangeBaseYieldChange(3, 5);
    yields.ChangeAdjacencyYieldModifier(3, 50);
    t::District district{yields}, second{yields};
    district.ChangeTourismChange(5);
    district.ChangeTourismChange(-2);
    district.ChangeTourismAdjacencyYieldModifier(-1, 7);
    district.ChangeTourismAdjacencyYieldModifier(6, 7);
    check(district.adjacency_percent == std::vector<Int>(6), "invalid tourism yield has no effect");
    district.ChangeTourismAdjacencyYieldModifier(5, INT32_MAX);
    district.ChangeTourismAdjacencyYieldModifier(5, 1);
    check(district.GetTourismAdjacencyYieldModifier(5) == INT32_MIN, "last yield wraps on addition");
    district.adjacency_percent[3] = 50;
    district.adjacency_percent[2] = -100;
    check(district.GetTourismChange() == 3 && !district.GetTourismAdjacencyYieldModifier(-1)
          && !district.GetTourismAdjacencyYieldModifier(6)
          && district.GetTourismAdjacencyYieldModifier(2) == -100
          && !district.CalculateTourismAdjacencyYieldModifier(2)
          && district.CalculateTourismAdjacencyYieldModifier(3) == 3, "modified adjacency, then tourism");
    second.ChangeTourismChange(-1);
    const t::District* districts[]{&district, nullptr, &second};
    c.districts = districts;
    check(c.GetTourismFromDistricts() == 5, "flat and adjacency changes skip missing districts");
    state.pillaged = true;
    check(c.GetTourismFromDistricts() == 2, "pillaging affects adjacency only");
}

void plots() {
    Int source = 0;
    for (const auto* name : {"FOOD", "PRODUCTION", "GOLD", "SCIENCE", "CULTURE", "FAITH", "APPEAL"}) {
        const auto hash = GameCore::Utilities::MakeHash((std::string("TOURISMSOURCE_") + name).c_str());
        check(t::NameToTourismSourceType(hash) == source++, "tourism source hash");
    }
    check(t::NameToTourismSourceType(0) == -1, "unknown source");
    Fixture f;
    auto& c = f.tourism;
    f.plot.feature = 2;
    f.plot.improvement = 0;
    f.plot.appeal = 5;
    f.defs.improvements = {{71, {{4, 5}}}, {72}};
    f.other(1) = f.other(2) = f.other(3) = f.plot;
    f.other(1).owner = 1;
    f.other(2).city_id = 43;
    f.other(3).improvement = 1;
    f.yields.plots.at(0) = f.plot;
    check(!c.GetTourismFromFeatureOnPlot(f.plot), "no feature bonus");
    c.ChangeTourismPerFeature(2);
    check(!c.GetTourismFromFeatureOnPlot({}) && c.GetTourismFromFeatureOnPlot(f.plot) == 2
          && c.GetTourismFromFeatures() == 4, "only matching owner and city within hexspace");
    c.ChangeImprovementTourismModifier(50);
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(0), GameCore::GreatWorkObjectTypes(-1), false, false, 150, 1);
    f.rules.improvements[71] = {0xd73035a6, 0, 0};
    Simulation::Test::SetResearchNodes(f.culture, {{0}});
    Simulation::Test::SetResearchNodes(f.techs, {{0}});
    f.player.techs.acquired = {true};
    check(!c.GetTourismFromImprovements(), "civic required");
    f.player.culture.acquired = {true};
    f.player.techs.acquired[0] = false;
    check(!c.GetTourismFromImprovements(), "technology required");
    f.player.techs.acquired[0] = true;
    check(c.GetTourismFromImprovements() == 10
          && t::City::GetTourismFromImprovementOnPlot(6, f.yields, *f.p, 150, nullptr) == 7,
          "separate per-type and owning city truncation");
    f.plot.pillaged = true;
    check(c.GetTourismFromImprovements() == 10, "appeal branch independent of pillage");
    f.rules.improvements[71] = {0x7c5d7d67};
    check(!c.GetTourismFromImprovements(), "pillaged improvement yields no culture");
    f.plot.pillaged = false;
    c.ChangeImprovementTourismModifier(-60);
    check(c.GetTourismFromImprovements() == 7
          && t::City::GetTourismFromImprovementOnPlot(4, f.yields, *f.p, 100, &c) == 5,
          "yield difference and nonpositive city modifier");
}

void plot_tourism() {
    Fixture f;
    auto& player = f.player.culture;
    auto& c = f.tourism;
    const auto at = [&] { return player.GetTourismAt(f.p->index, f.rules, {&c, 1}); };
    player.ChangeTourismModifier(50);
    c.ChangeTourismPerFeature(3);
    f.plot.feature = 2;
    check(at() == 3, "feature bypasses player modifier");
    f.plot.improvement = 0;
    f.plot.appeal = 5;
    f.defs.improvements = {{71}};
    check(at() == 0, "unlisted improvement suppresses feature");
    f.rules.improvements[71] = {0xd73035a6, 0, 0};
    Simulation::Test::SetResearchNodes(f.techs, {{0}});
    Simulation::Test::SetResearchNodes(f.culture, {{0}});
    f.player.techs.acquired = {false};
    player.acquired = {false};
    check(at() == 0, "civic prerequisite");
    player.acquired[0] = true;
    check(at() == 0, "tech prerequisite");
    f.player.techs.acquired[0] = true;
    c.ChangeImprovementTourismModifier(50);
    check(at() == 10, "improvement and player truncate separately");

    PlotYield::DistrictState state{1, true};
    f.plot.district = &state;
    check(at() == 0, "absent district instance suppresses improvement");
    DistrictYields yields{f.yields, state, *f.p};
    yields.ChangeBaseYieldChange(3, 3);
    yields.ChangeBaseYieldChange(2, -5);
    t::District district{yields, 3};
    district.adjacency_percent[2] = district.adjacency_percent[3] = 100;
    const t::District* districts[]{nullptr, &district};
    c.districts = districts;
    check(district.GetAllCalculatedTourismAdjacencyYieldModifier() == 3 && at() == 8,
          "positive adjacency only and separate percentage truncation");
    f.defs.districts[1].internal_only = true;
    f.rules.advanced_era_wonder = false;
    f.rules.buildings = {{true}, {}};
    const auto site = std::int16_t(f.p->index);
    f.city.buildings.entries = {{site}, {site}};
    check(at() == 11, "first colocated building supplies internal district wonder");
    district.allows_holy_city = true;
    std::array roster{&f.city.faith};
    f.religions.ever_alive_cities = roster;
    f.player.religion.Values().holy_city = f.city.view.location;
    check(at() == 11, "holy city requires a founded religion");
    f.religions.religions.Edit().emplace_back().founder = 0;
    check(at() == 23, "holy city parameter is scaled independently");
    auto& power = f.city.turn.power;
    power.free_percent = 100;
    power.free_sources.emplace_back(511, 0, 1, f.p->location);
    f.city.EditCulture().ChangeTourismFromGreenEnergyModifier(150);
    check(at() == 29, "green power adds its modifier before player scaling");
    GameCore::Game::NationalParks parks{f.builder};
    f.rules.parks = &parks;
    auto& park = parks.parks.emplace_back();
    const auto* top = f.map.GetAdjacentPlot(f.neighbor(5)->location, 0);
    park.plots = {site, f.neighbor(5)->index, f.neighbor(0)->index, top->index};
    for (const auto i : park.plots) {
        auto& data = f.yields.plots.at(i);
        data.owner = 0;
        data.city_id = 42;
        data.appeal = 2;
    }
    check(at() == 41 && player.GetTourismAt(top->index, f.rules, {&c, 1}) == 0,
          "park stacks at the base alone");
    f.plot.owner = -1;
    check(at() == 0 && player.locations.empty() && !f.gameplay.GetCallCount(), "unowned, no recording or RNG");
}

void wonder_output() {
    Fixture f;
    auto& c = f.tourism;
    f.config.eras = {{10, 5}, {11, 2}, {12, 7}};
    f.game.players[0].era = 0;
    f.culture.definitions = {{100, 1}};
    f.techs.definitions = {{200, 2}};
    f.rules.buildings = {{true, 0, 0}, {true, -1, 0}, {true}, {}, {true}, {true}};
    f.city.buildings.entries = {{10}, {11}, {12}, {13}, {14, -1, true}, {}};
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(-1), GameCore::GreatWorkObjectTypes(-1), true, false, 150, 5);
    check(c.GetTourismFromOneWonder(0) == 7 && c.GetTourismFromOneWonder(1) == 3
          && c.GetTourismFromOneWonder(2) == 9 && c.GetTourismFromWonders() == 19,
          "civic before tech, zero elapsed floor, chronology one fallback and eligibility");
    f.rules.advanced_era_wonder = false;
    check(c.GetTourismFromOneWonder(2) == 2 && c.GetTourismFromWonders() == 6,
          "advance disabled also bypasses wonder modifier");
}

void great_works() {
    Fixture f;
    auto& c = f.tourism;
    auto& player = f.player.culture;
    Relics::Rules defs;
    defs.relic_object = 1;
    defs.definitions = {{0, -1, {}, "A"}, {0, -1, {}, "A"}, {0}, {1}, {2}};
    defs.buildings = {{{{0, 4, 50, 0, true}}}, {{{1, 2}}}};
    Relics::Culture game{f.gameplay, defs};
    for (Int i : {0, 1, 2, 3, 4, -1}) game.works.emplace_back(i, 0, "", 1);
    Relics::Buildings buildings{f.city.identity, f.city.buildings,
        {{0, {{0, 0}, {0, 1}, {0, 2}, {0, 5}}}, {1, {{1, 3}, {1, 4}, {1}}}}};
    c.buildings = &buildings;
    f.rules.great_works = &game;
    f.rules.buildings = {{false, -1, -1, 2}, {}};
    f.rules.works = {{4}, {7, true}, {8}, {5}, {3}};
    f.rules.music = 2;
    check(!f.rules.IsGreatWorkReligious(-1) && !f.rules.IsGreatWorkReligious(0)
          && f.rules.IsGreatWorkReligious(1) && f.rules.IsGreatWorkReligious(3)
          && !f.rules.IsGreatWorkReligious(8), "religious property or relic");
    check(c.GetBuildingTourismFromGreatWorks(false, 0) == 4
          && c.GetBuildingTourismFromGreatWorks(true, 0) == 2
          && !c.GetBuildingTourismFromGreatWorks(false, 3)
          && c.GetTourismFromGreatWorks(true) == 7 && c.GetTourismFromGreatWorks(false) == 7,
          "track creators before religion filter, skip anonymous art, allow music and relic");
    PlotYield::DistrictState state{1, true};
    f.plot.district = &state;
    DistrictYields yields{f.yields, state, *f.p};
    t::District district{yields};
    const t::District* districts[]{&district};
    c.districts = districts;
    const auto site = std::int16_t(f.p->index);
    f.city.buildings.entries = {{site}, {site}};
    check(player.GetTourismAt(site, f.rules, {&c, 1}) == 14, "religious and secular output at both buildings");
    auto& object = player.great_work_tourism.emplace_back();
    object.type = 1;
    player.SetGreatWorkObjectTourismModifier(1, 55);
    player.ChangeGreatWorkObjectTourismModifier(1, -5);
    player.SetGreatWorkObjectNoTourism(1, true);
    check(t::GetGreatWorkObjectTourismModifier(player, 1) == 50
          && !t::GetGreatWorkObjectTourismModifier(player, -1)
          && !t::GetGreatWorkObjectTourismModifier(player, 99)
          && t::GetGreatWorkObjectNoTourism(player, 1) && !t::GetGreatWorkObjectNoTourism(player, 0)
          && !t::GetGreatWorkObjectNoTourism(player, -1) && c.GetTourismFromGreatWorks(true) == 2,
          "suppressed object and default modifiers");
    player.SetGreatWorkObjectNoTourism(1, false);
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(-1), GameCore::GreatWorkObjectTypes(1), false, false, 120, 4);
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(-1), GameCore::GreatWorkObjectTypes(-1), false, true, 150, 5);
    check(c.GetBuildingTourismFromGreatWorks(true, 1) == 11, "sum city, object and religious modifiers");
    buildings.works.front().slots.resize(2);
    defs.definitions[1].person = "B";
    check(c.GetBuildingTourismFromGreatWorks(false, 0) == 6, "themed work");
    player.ChangeAllGreatWorksTourismReplacement(100);
    check(t::GetAllGreatWorksTourismReplacement(player) == 100
          && c.GetBuildingTourismFromGreatWorks(false, 0) == 8
          && c.GetBuildingTourismFromGreatWorks(true, 0) == 17, "theming replacement floor");
    check(!f.gameplay.GetCallCount(), "no Great Work draws");
}

void work_modifiers() {
    Fixture f;
    auto& player = f.player.culture;
    f.culture.great_work_object_types = {3, -1, 1, 3};
    Policies::PlayerPolicies state{f.policies};
    player.Reset(f.culture, state, f.policies);
    const auto empty = player.great_work_tourism;
    for (Int type : {-1, 2}) {
        player.SetGreatWorkObjectTourismModifier(type, 10);
        player.ChangeGreatWorkObjectTourismModifier(type, -1);
        player.SetGreatWorkObjectNoTourism(type, true);
    }
    check(player.great_work_tourism == empty, "missing or sentinel Great Work object ignored");
    player.SetGreatWorkObjectTourismModifier(3, 7);
    player.SetGreatWorkObjectTourismModifier(3, INT32_MAX);
    player.ChangeGreatWorkObjectTourismModifier(3, 1);
    player.SetGreatWorkObjectNoTourism(3, true);
    check(t::GetGreatWorkObjectTourismModifier(player, 3) == INT32_MIN
          && t::GetGreatWorkObjectNoTourism(player, 3)
          && player.great_work_tourism.back() == empty.back(), "wrap first matching object only");

    player.ChangeAllGreatWorksTourismReplacement(5);
    player.ChangeAllGreatWorksTourismReplacement(100);
    player.ChangeAllGreatWorksYieldReplacement(9);
    player.ChangeAllGreatWorksYieldReplacement(-2);
    check(t::GetAllGreatWorksTourismReplacement(player) == 100
          && player.GetAllGreatWorksYieldReplacement() == -2, "replacement values overwrite");
    Relics::Rules defs;
    defs.definitions = {{1, -1, {}, "Artist"}};
    defs.buildings = {{{{0, 2, 50, 0, true}}}};
    Relics::Culture game{f.gameplay, defs};
    game.works.emplace_back(0, 0, "", 1);
    game.works.emplace_back(0, 0, "", 1);
    Relics::Buildings buildings{f.city.identity, f.city.buildings, {{0, {{0, 0}, {0, 1}}}}};
    f.tourism.buildings = &buildings;
    f.rules.great_works = &game;
    f.rules.works = {{4}};
    f.rules.buildings = {{false, -1, -1, 1}};
    check(f.tourism.GetTourismFromGreatWorks(false) == 5, "ordinary duplicate creator");
    player.SetAutoThemedBuilding(0);
    check(player.GetAutoThemedBuilding() == 0 && f.tourism.GetTourismFromGreatWorks(false) == 16,
          "player building override themes live slots");
    player.SetAutoThemedBuilding(-1);
    player.ChangeAutoThemedBuildingsWithXSlots(3);
    player.ChangeAutoThemedBuildingsWithXSlots(2);
    check(player.GetAutoThemedBuildingsWithXSlots() == 2 && f.tourism.GetTourismFromGreatWorks(false) == 16,
          "building threshold assigned");
    defs.buildings[0].wonder = true;
    check(f.tourism.GetTourismFromGreatWorks(false) == 5, "wonder uses separate threshold");
    player.ChangeAutoThemedWondersWithXSlots(4);
    player.ChangeAutoThemedWondersWithXSlots(1);
    check(player.GetAutoThemedWondersWithXSlots() == 1 && f.tourism.GetTourismFromGreatWorks(false) == 16,
          "wonder threshold assigned");
    const Relics::AutoTheme override_theme{};
    buildings.auto_theme = &override_theme;
    check(f.tourism.GetTourismFromGreatWorks(false) == 5, "explicit theme binding has priority");
    buildings.auto_theme = nullptr;
    buildings.works.front().slots.back().work = -1;
    check(f.tourism.GetTourismFromGreatWorks(false) == 4, "auto theme still requires full building");
}

void work_roster() {
    Fixture f;
    auto& second = f.cities.players[0].cities.try_emplace(43, WorkerCityID{0, 43},
        f.player.religion).first->second;
    Relics::Rules defs;
    defs.definitions = {{1}, {2}, {3}, {-1}};
    defs.definitions[2].has_object_name = false;
    defs.valid = {{4, 2}, {5, 1}};
    Relics::Culture game{f.gameplay, defs};
    for (Int type : {1, 0, -1, 5, 2, 3}) game.works.emplace_back(type, 0, "", 1);
    f.rules.great_works = &game;
    Relics::Buildings a{f.city.identity, f.city.buildings, {{8, {{5}}}}};
    Relics::Buildings b{second.identity, second.buildings,
        {{7, {{4, 0}, {4}, {4, 2}, {4, 1}}}, {3, {{4, 3}, {4, 4}, {4, 5}, {4, 99}, {4, 0}}}}};
    const std::array cities{t::City{f.city, f.rules, &a}, t::City{second, f.rules, &b}};
    t::Player player{0, cities};
    WorkerCityID city{0, 77};
    Int building = 13;
    check(!player.HasSlotForGreatWork(4, &city, &building) && city.id == 77 && building == 13,
          "failed slot search leaves outputs alone");
    check(player.HasSlotForGreatWork(0, &city, &building) && city == second.key && building == 7
          && player.HasSlotForGreatWork(1) && player.HasSlotForGreatWork(1, &city) && city == f.city.key,
          "first compatible slot and optional outputs");
    auto& culture = f.player.culture;
    Int slot = 10;
    check(!culture.HasGreatWork(6, player, &city, &building, &slot)
          && city == f.city.key && building == 7 && slot == 10, "missing work preserves all outputs");
    check(culture.HasGreatWork(1, player, nullptr, &building, &slot) && building == 7 && slot == 10
          && culture.HasGreatWork(1, player, &city, nullptr, &slot) && city == second.key && slot == 10,
          "outputs require all earlier pointers");
    check(culture.HasGreatWork(1, player, &city, &building, &slot) && building == 7 && slot == 3
          && culture.HasGreatWork(0, player, &city, &building, &slot) && building == 7 && slot == 0
          && culture.HasGreatWork(-1, player, &city, &building) && city == f.city.key && building == 8,
          "first match including repeated work and empty slot sentinel");
    check(b.CanTradeGreatWorks(1, 0, game) && !b.CanTradeGreatWorks(1, 1, game)
          && !b.CanTradeGreatWorks(1, 2, game) && !a.CanTradeGreatWorks(1, 99, game),
          "incoming game index resolves to type and object only on an existing work match");
    b.works.back().slots.back().type = 5;
    check(b.CanTradeGreatWorks(0, 1, game), "later compatible repeat after incompatible slot");

    auto* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    auto context = std::make_unique<Test::DefinitionContext>();
    context->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto row = std::make_unique<GameCore::Definition::Building>();
    auto* definition = row.get();
    row->SetCollectionIndex(7);
    row->m_BuildingTypeHash = 0x800;
    const_cast<GameCore::Definition::BuildingCollection&>(GameCore::Definitions::GetBuildingDefinitions())
        .push_back(std::move(row));
    const auto type = GameCore::BuildingTypes(0x800);
    culture.ChangeAutoThemedBuildingsWithXSlots(4);
    culture.ChangeAutoThemedWondersWithXSlots(5);
    check(!culture.IsEverAutoThemable(GameCore::BuildingTypes(-1), player)
          && !culture.IsEverAutoThemable(type, t::Player{0})
          && culture.IsEverAutoThemable(type, player), "building hash resolves to collection index and counts empties");
    definition->SetIsIsWonder(true);
    check(!culture.IsEverAutoThemable(type, player), "wonder threshold is separate");
    b.works.front().slots.push_back({5});
    check(culture.IsEverAutoThemable(type, player), "live slot change reaches wonder threshold");
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
    std::vector<Int> out{77};
    player.GetGreatWorksInCity(100, out);
    check(out == std::vector<Int>{77}, "missing city leaves output alone");
    player.GetGreatWorksInCity(43, out);
    check(out == std::vector<Int>{77, 0, 1, 5, 0},
          "append valid named objects in slot order even for unresolved object IDs");
    out.clear();
    GameCore::Player::Congress owner;
    owner.visitor_stats = &player;
    GameCore::Player::Stats stats{f.player.treasury, owner};
    check(stats.GetNumGreatWorks() == 4, "statistics include only named, resolved works");
    a.works.front().slots.front().work = 1;
    check(stats.GetNumGreatWorks() == 5, "fresh per-city lists include duplicates and live changes");
    player.cities = {};
    check(stats.GetNumGreatWorks() == 0, "no cities");
    b.GetGreatWorks(game, out, 2);
    check(out == std::vector<Int>{0, 0} && !f.gameplay.GetCallCount(), "object filter keeps duplicates");
}

void favor() {
    Fixture f;
    auto& culture = f.player.culture;
    auto& second = f.cities.players[0].cities.try_emplace(43, WorkerCityID{0, 43},
        f.player.religion).first->second;
    f.city.turn.power.m_xFreePower.raw = 7 * 256;
    f.city.EditCulture().ChangeTourismFromGreenEnergyModifier(100);
    second.queue.effects.delayed_death = true;
    const std::array cities{f.tourism, t::City{second, f.rules}};
    t::Player player{0, cities};
    check(player.GetTourism() == 7 * 256 && !culture.GetTourismIntoFavorCalculated(player),
          "no conversions");
    culture.AddTourismIntoFavor(3, 1);
    culture.AddTourismIntoFavor(1, 3);
    check(culture.GetTourismIntoFavorCalculated(player) == 6, "ratio sequence loses one Q8 tick");
    culture.AddTourismIntoFavor(3, 1);
    culture.AddTourismIntoFavor(3, -1);
    culture.RemoveTourismIntoFavor(3, 1);
    check(culture.tourism_into_favor == decltype(culture.tourism_into_favor){TourismFavor(1, 3), TourismFavor(3, -1)}
          && culture.GetTourismIntoFavorCalculated(player) == -7, "erase all exact pairs in order");
    culture.RemoveTourismIntoFavor(1, 3);
    check(culture.GetTourismIntoFavorCalculated(player) == -3, "floor after signed Q8 division");
    culture.RemoveTourismIntoFavor(3, -1);
    culture.AddTourismIntoFavor(2, 0x400000);
    check(culture.GetTourismIntoFavorCalculated(player) == -2097152, "product narrows before division");
    culture.RemoveTourismIntoFavor(2, 0x400000);
    culture.AddTourismIntoFavor(0, 1);
    bool rejected = false;
    try {
        (void)culture.GetTourismIntoFavorCalculated(player);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    check(rejected && culture.tourism_into_favor.size() == 1, "guard invalid zero divisor");
    culture.RemoveTourismIntoFavor(0, 1);
    culture.AddTourismIntoFavor(2, 1);

    f.city.buildings.entries = {{3}, {4}, {5}, {}};
    second.buildings.entries = {{6}, {7, -1, true}, {}, {}};
    culture.SetFavorPerTurnFromBuilding(GameCore::BuildingTypes(-1), 90);
    culture.SetFavorPerTurnFromBuilding(GameCore::BuildingTypes(0), 8);
    culture.SetFavorPerTurnFromBuilding(GameCore::BuildingTypes(1), 2);
    culture.SetFavorPerTurnFromBuilding(GameCore::BuildingTypes(0), 3);
    culture.SetFavorPerTurnFromBuilding(GameCore::BuildingTypes(2), -4);
    culture.SetFavorPerTurnFromBuilding(GameCore::BuildingTypes(3), 5);
    check(culture.building_favor == decltype(culture.building_favor){
              BuildingFavor(0, 3), BuildingFavor(1, 2), BuildingFavor(2, -4), BuildingFavor(3, 5)}
          && !culture.GetFavorPerTurnFromBuilding(-1) && !culture.GetFavorPerTurnFromBuilding(7)
          && culture.GetFavorPerTurnFromBuilding(2) == -4, "upsert and read signed building favor");
    check(culture.CalcFavorPerTurnFromCurrentBuildings(player, 4) == 8,
          "positive amounts only, skip pillage and include city pending deletion");
    GameCore::Congress::Manager manager;
    auto& delegate = manager.players[0];
    delegate.id = 0;
    delegate.tourism = delegate.buildings = -99;
    delegate.culture = &culture;
    delegate.visitor_stats = &player;
    delegate.building_count = 4;
    check(delegate.GetDiplomaticFavorPerTurn(manager, false).value_q8 == 11 * 256
          && !f.gameplay.GetCallCount(), "whole culture contributions enter Congress favor");
    f.city.buildings.entries[0].pillaged = true;
    f.city.turn.power.m_xFreePower.raw = 10 * 256;
    const auto favor = delegate.GetDiplomaticFavorPerTurn(manager, true);
    check(favor.value_q8 == 10 * 256 &&
          favor.steps_q8.at(3) == std::pair{Congress::Source::tourism, 5 * 256} &&
          favor.steps_q8.at(5) == std::pair{Congress::Source::buildings, 5 * 256},
          "current building and tourism values read in source order");
    culture.SetFavorPerTurnFromBuilding(GameCore::BuildingTypes(0), 5);
    culture.AddTourismIntoFavor(1, 3);
    check(delegate.GetDiplomaticFavorPerTurn(manager, false).value_q8 == 22 * 256,
          "extra building favor skips pillage and tourism conversion follows the existing pair");
    culture.SetFavorPerTurnFromBuilding(GameCore::BuildingTypes(0), 3);
    culture.RemoveTourismIntoFavor(1, 3);
    check(delegate.GetDiplomaticFavorPerTurn(manager, false).value_q8 == favor.value_q8 &&
          !f.gameplay.GetCallCount(), "removing effects restores the live total without draws");
}

void city_totals() {
    Fixture f;
    auto& c = f.tourism;
    std::array roster{&f.city.faith};
    f.religions.ever_alive_cities = roster;
    check(!c.GetTourism() && !c.GetReligiousTourism(), "no holy city");
    f.player.religion.Values().holy_city = f.city.view.location;
    f.city.EditCulture().ChangeTourism(GameCore::ImprovementTypes(-1), GameCore::GreatWorkObjectTypes(-1), false, true, 140, 8);
    f.player.culture.ChangeTourismModifier(50);
    check(c.GetReligiousTourism() == 16, "holy city rounds before player percent");
    GameCore::Game::NationalParks parks{f.builder};
    auto& park = parks.parks.emplace_back();
    park.plots = {f.p->index};
    f.plot.appeal = 5;
    f.rules.parks = &parks;
    c.ChangeNationalParkTourismModifier(-10);
    check(c.GetNonreligiousTourism() == 7, "negative park modifier ignored");
    c.ChangeNationalParkTourismModifier(60);
    check(c.GetNonreligiousTourism() == 10 && c.GetTourism() == 26, "sum separately truncated groups");
    f.city.EditCulture().ChangeTourismFromGreenEnergyModifier(100);
    f.city.turn.power.m_xFreePower.raw = 2 * 256;
    check(c.GetNonreligiousTourism() == 13 && c.GetTourism() == 29, "park and energy share city rate");
    auto& other = f.cities.players[1].cities.try_emplace(42, WorkerCityID{1, 42},
        f.grants.State(1).religion).first->second;
    other.view.location = {0, 0};
    other.faith.Initialize(other.view);
    roster[0] = &other.faith;
    f.player.religion.Values().holy_city = {0, 0};
    check(c.GetReligiousTourism() == 16, "holy city test compares IDs only");
    auto& second = f.cities.players[0].cities.try_emplace(43, WorkerCityID{0, 43},
        f.player.religion).first->second;
    t::City different{second, f.rules};
    check(!different.GetReligiousTourism(), "different city ID");
    f.player.culture.ChangeTourismModifier(-160);
    check(!c.GetTourism(), "player rate lower bound");
}

void player_totals() {
    Fixture f;
    GameCore::Player::Diplomacy diplomacy[2];
    GameCore::Game::DiplomaticRelations relations{2};
    for (Int i = 0; i < 2; ++i) {
        relations.players[i] = &diplomacy[i];
        diplomacy[i].player = i;
        diplomacy[i].alive_majors = {0, 1};
    }
    const std::array hashes{0x12345678u, 0x40c39831u};
    Deals::Treaties treaties{relations, {}, hashes};
    const auto make_city = [&](Int owner, t::Hash id, Int energy, bool dying) {
        auto& record = f.cities.players[owner].cities.try_emplace(id, WorkerCityID{owner, id},
            f.grants.State(owner).religion).first->second;
        record.queue.effects.delayed_death = dying;
        record.turn.power.m_xFreePower.raw = 256 * energy;
        t::City city{record, f.rules};
        record.EditCulture().ChangeTourismFromGreenEnergyModifier(100);
        return city;
    };
    std::array home{make_city(0, 43, 7, false), make_city(0, 44, 1, true)};
    std::array away{make_city(1, 45, 2, false), make_city(1, 46, 3, true)};
    t::Player player{0, home, &treaties}, ally{1, away};
    Int lookups = 0;
    player.valid_player = [&](Int id) {
        ++lookups;
        check(id == 1, "cultural alliance partner");
        return &ally;
    };
    diplomacy[0].SetAllianceTourismMultiplier(10);
    check(diplomacy[0].AllianceTourismMultiplier() == 10 && !player.GetTourismFromAlliances()
          && player.GetTourism() == 7 * 256 && !lookups, "no alliance and delayed own death");
    relations.SetIsAllied(0, 1, 0, 1);
    check(!player.GetTourismFromAlliances(), "wrong alliance");
    relations.SetIsAllied(0, 1, 1, 2);
    check(player.GetTourismFromAlliances() == 125, "factor truncates to 25 ticks, includes dying ally");
    const auto breakdown = player.CalculateTourism(true);
    check(breakdown.base.Value() == 7 * 256 && breakdown.modifier.Value() == 1785
          && breakdown.Value() == 1916 && player.GetTourism() == 1916,
          "alliance percent reapplication loses one tick");
    f.player.culture.AddTourismIntoFavor(1, 3);
    check(f.player.culture.GetTourismIntoFavorCalculated(player) == 22,
          "conversion preserves fractional alliance tourism");
    diplomacy[0].SetAllianceTourismMultiplier(-10);
    check(player.GetTourismFromAlliances() == -125 && player.GetTourism() == 1668,
          "negative multiplier and signed division");
    lookups = 0;
    f.cities.players.at(0).cities.at(43).EditCulture().ChangeTourismFromGreenEnergyModifier(-100);
    check(!player.GetTourism() && !player.CalculateTourism(false).modifier.Value() && !lookups,
          "zero base bypasses alliance lookup");
    diplomacy[0].SetAllianceTourismMultiplier(0);
    check(!player.GetTourismFromAlliances() && !lookups, "zero multiplier");
    diplomacy[0].SetAllianceTourismMultiplier(20);
    player.valid_player = [](Int) -> const t::Player* { return nullptr; };
    check(!player.GetTourismFromAlliances() && !f.gameplay.GetCallCount(), "invalid partner, no draws");
}
} // namespace

int main() try {
    culture_lifetime();
    culture_assignment();
    culture_binding();
    work_yields();
    recording();
    enhanced_era();
    tourism_modifiers();
    green_energy();
    power_and_districts();
    plots();
    plot_tourism();
    wonder_output();
    great_works();
    work_modifiers();
    work_roster();
    favor();
    city_totals();
    player_totals();
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
