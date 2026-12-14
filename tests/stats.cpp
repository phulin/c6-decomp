#include "c6/stats.hpp"
#include "c6/relics.hpp"
#include "c6/tourism.hpp"
#include "construction_fixture.hpp"
#include "c6/game_stats.hpp"
#include "c6/player_events.hpp"
#include "c6/score.hpp"
#include "c6/starting_grants.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <tuple>

namespace {
using namespace c6;
using namespace c6::stats;
using Formation = combat::MilitaryFormation;

void Check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Fixture {
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    initialization::GrantPlayer owner{Treasury{1}, religion::PlayerReligion{1},
        research::PlayerTechs{techs}, civics::PlayerCulture{culture}, policies::PlayerPolicies{policies}};
    congress::Player congress;
    score::Player score;
    Stats stats{owner.treasury, congress};

    Fixture() {
        congress.id = score.id = 1;
        stats.score = &score;
    }
};

struct Town {
    Map map{44, 26, true, false};
    plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    plot_yield::Rules rules{map, defs};
    plot_yield::Player player;
    City city{1, 0};
    CityCitizens citizens;
    CityBuildings buildings{{{0}}};
    CityBuildQueue queue;
    plot_yield::CityState state{{1, 9}, 0, &buildings};
    CityYields yields{city, citizens, queue, rules, state};

    Town() {
        namespace py = plot_yield;
        defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
        rules.players.slots[1] = {1, &player};
    }
};

void TestDistrictCapacity() {
    test::ConstructionFixture game;
    auto& owner = game.cities.players.at(0);
    PlayerDistrictProduction player{};
    DistrictProduction a{player, game.yields, {}}, b{player, game.yields, {}};
    game.city.queue.effects.districts = &a;
    game.city.city.population = 4;
    Check(Stats::GetNumDistrictsPossible(game.cities.players[1], 3) == 0, "empty city roster");
    Check(Stats::GetNumDistrictsPossible(owner, 3) == 2, "round each city separately");
    auto& second = owner.cities.try_emplace(43, WorkerCityID{0, 43}, game.grants.State(0).religion).first->second;
    second.queue.effects.districts = &b;
    second.city.population = 1;
    b.ChangeExtraDistricts(2);
    Check(Stats::GetNumDistrictsPossible(owner, 3) == 5, "sum live city capacities and bonuses");
    Check(Stats::GetNumDistrictsPossible(owner, 0) == 2, "delegate per-city population rule");
    a.extra_districts = INT32_MAX - 2;
    Check(Stats::GetNumDistrictsPossible(owner, 3) == INT32_MIN + 2, "signed 32-bit accumulation");
}

void TestThemedBuildings() {
    test::ConstructionFixture game;
    auto& owner = game.grants.State(0);
    found_city::Record second{{0, 43}, owner.religion};
    relics::Rules defs;
    defs.buildings.resize(3);
    for (auto& building : defs.buildings) building.rows = {{0, 1, 5}};
    relics::Culture works{game.gameplay, defs};
    works.works.emplace_back(0, 0, "", 1);
    tourism::Rules rules{game.cities};
    rules.great_works = &works;
    game.city.buildings.entries = {{1, -1, true}, {}, {3}};
    second.buildings.entries = {{4}, {5}, {}};
    relics::Buildings a{game.city.identity, game.city.buildings,
        {{2, {{0, 0}}}, {1, {{0, 99}}}, {0, {{0, 0}}}}};
    relics::Buildings b{second.identity, second.buildings, {{0, {{0}}}, {1, {{0, 0}}}}};
    const tourism::City cities[]{{game.city, rules, &a}, {second, rules, &b}};
    tourism::Player player{0};
    congress::Player congress;
    congress.visitor_stats = &player;
    Stats stats{owner.treasury, congress};
    stats.player = &owner;
    Check(!stats.GetNumThemedBuildings(), "no cities");
    player.cities = cities;
    Check(stats.GetNumThemedBuildings() == 3, "owned buildings only, including pillaged, across cities");
    b.works[0].slots[0].work = 0;
    Check(stats.GetNumThemedBuildings() == 4, "live slot changes include duplicate type across cities");
    second.buildings.entries[1].location = -1;
    Check(stats.GetNumThemedBuildings() == 3 && !game.gameplay.GetCallCount(),
          "removed building leaves stale slots uncounted and consumes no draws");
}

void TestGameStats() {
    initialization::GameSignals signals;
    GameStats game;
    game.killed = 9;
    game.Initialize(signals, 3, 2);
    Check(game.archive_id == 0xaffff && !signals.building_constructed.Empty() &&
          !game.GetNumUnitsKilled() && game.constructed == std::vector<Int>(3), "game stats setup");
    signals.building_constructed.Emit(nullptr, 1, 7, true);
    signals.building_constructed.Emit(nullptr, 1, 7, false);
    Check(game.buildings.counts == std::vector<Int>{0, 1}, "construction signal excludes repairs");
    initialization::StartingUnit unit{1, 2, 19};
    game.UnitConstructed(nullptr);
    game.UnitConstructed(&unit);
    game.IncrementNumUnitsConstructed(-1);
    game.IncrementNumUnitsConstructed(3);
    game.IncrementNumUnitsConstructed(2);
    Check(game.GetNumUnitsConstructed(2) == 2 && game.constructed == std::vector<Int>{0, 0, 2},
          "global unit counts reject missing and invalid types");
    game.constructed[1] = INT32_MAX;
    game.IncrementNumUnitsConstructed(1);
    game.alliances = 4;
    game.emergency_alliances = 5;
    game.free_cities = 6;
    game.smallest = 2;
    game.largest = 9;
    game.average = 4.25f;
    game.killed = 3;
    game.DoTurn();
    Check(game.GetNumUnitsConstructed(1) == INT32_MIN && game.GetTotalAlliancesFormed() == 4 &&
          game.GetTotalEmergencyAlliances() == 5 && game.GetTotalFreeCities() == 6 &&
          game.GetSmallestEmergencyAllianceSize() == 2 && game.GetLargestEmergencyAllianceSize() == 9 &&
          game.GetAverageEmergencyAllianceSize() == 4.25f && game.GetNumUnitsKilled() == 3,
          "turn leaves game totals and wrapped count unchanged");
    game.unit_count = 1;
    game.building_count = 4;
    game.Reset();
    Check(game.constructed == std::vector<Int>(1) && game.buildings.counts == std::vector<Int>(4) &&
          !game.alliances && !game.emergency_alliances && !game.free_cities && !game.smallest &&
          !game.largest && !game.average && !game.killed, "reset uses current definition counts");
    signals.building_constructed.Emit(nullptr, 3, 7, true);
    game.Uninitialize();
    signals.building_constructed.Emit(nullptr, 3, 7, true);
    Check(game.archive_id == UINT32_MAX && signals.building_constructed.Empty() &&
          game.buildings.GetNumBuildingsBuilt(3) == 1, "reset preserves subscription until teardown");
}

void TestActivation() {
    Fixture f;
    auto& s = f.stats;
    combat::MeleeUnit land{}, air{}, sea{}, other{};
    land.combat = 21;
    land.damage = 50;
    air.combat = 5;
    air.max_damage = 10;
    air.damage = 5;
    sea.combat = 4;
    sea.delayed_death = true;
    other.combat = 2;
    const Unit units[]{{land, 0, 2, 3, 100}, {air, 1, 1, 11}, {sea, 2, 0}, {other, 3, 3}};
    s.units = units;
    Check(units[0].GetDamage() == 50, "live unit damage");
    f.owner.treasury.SetGoldBalance(18 * 256);
    Check(s.CalculateMilitaryStrength(2) == 10 && s.CalculateMilitaryStrength(1) == 5 &&
          s.CalculateMilitaryStrength(0) == 4 && s.CalculateMilitaryStrength(3) == 2,
          "domain, remaining damage, ranged maximum, no bombard or delayed death filter");
    Check(s.CalculateMilitaryStrength(-1) == 23 && s.GetMilitaryStrength(-1, true) == 0,
          "live strength keeps fractions until the last shift");
    Town town;
    const CityYields* cities[]{&town.yields};
    s.cities = cities;
    f.congress.favor = 6;
    Check(GetDiplomaticFavor(f.congress) == 6, "live favor");
    std::vector<Int> order;
    town.yields.outgoing_q8 = [&](WorkerCityID, Int yield) {
        Check(s.GetMilitaryStrength(-1, false) == 22 && s.history.current_favor == 0,
              "military before city yield before favor");
        order.push_back(yield);
        return yield == 0 ? 387 : 0;
    };
    s.science_changed = [&](Int player) {
        Check(player == 1 && s.GetScienceVictoryPoints() == 129 && s.GetNewFavor() == 6 &&
              s.GetYield(0, true) == 387, "progress and all earlier writes visible at signal");
        order.push_back(8);
    };
    const Int yield_order[]{3, 1, 2, 0, 5, 4};
    s.yield_order = yield_order;
    s.ChangeScienceVictoryPointsPerTurn(129);
    s.DoTurnActivate();
    Check(order == std::vector<Int>{3, 1, 2, 0, 5, 4, 8}, "activation order");
    Check(s.GetMilitaryStrength(1, true) == 5 && s.GetMilitaryStrength(2, false) == 10 &&
          s.GetMilitaryStrength(0, true) == 4 && s.GetMilitaryStrength(3, true) == 23 &&
          s.GetMilitaryStrength(-1, false) == 22, "cached domains and separately rounded gold");
    s.ChangeScienceVictoryPointsPerTurn(-129);
    f.congress.favor = 1;
    f.owner.treasury.SetGoldBalance(0);
    town.yields.outgoing_q8 = {};
    land.damage = 100;
    Check(s.GetMilitaryStrength(2, true) == 10 && s.CalculateMilitaryStrength(2) == 0,
          "cached military remains unchanged");
    s.DoTurnActivate();
    Check(s.GetNewFavor() == -5 && s.history.favor_gains == 6 && s.GetYield(0, true) == 0 &&
          s.GetMilitaryStrength(-1, true) == 11 && order.size() == 7, "negative favor and zero rate");
    f.congress.favor = 3;
    s.DoTurnActivate();
    Check(s.GetNewFavor() == 2 && s.history.favor_gains == 8 && f.congress.favor_earned == 0,
          "only positive net changes enter favor history");

    // Each 1/3 is truncated to 85 raw Q8 units, leaving a total of 255.
    land.combat = 1;
    land.max_damage = 3;
    land.damage = 2;
    Unit thirds[]{{land, 0, 2}, {land, 0, 2}, {land, 0, 2}};
    s.units = thirds;
    Check(s.CalculateMilitaryStrength(-1) == 0, "per-unit truncation");
    f.owner.treasury.SetGoldBalance(12);
    Check(s.CalculateMilitaryStrength(-1) == 1, "one more raw Q8 unit");
    s.units = {};
    f.owner.treasury.SetGoldBalance(-13);
    Check(s.CalculateMilitaryStrength(-1) == -1, "signed division then arithmetic shift");
}

void TestYields() {
    Fixture f;
    Town a, b;
    auto& s = f.stats;
    const CityYields* cities[]{&a.yields, &b.yields};
    s.cities = cities;
    a.defs.terrains = {{111}};
    a.defs.terrain_changes = {{111, {plot_yield::food, 2}}};
    a.state.plots = {0};
    a.rules.plots[0].terrain = 0;
    a.citizens.plots = {{1, 0}};
    a.yields.buildings.resize(1);
    a.yields.buildings[0].changes = {{0, 2}, {3, 1}};
    b.yields.district_count = 2;
    b.yields.effects[0].per_district = 3;
    b.yields.outgoing_q8 = [](WorkerCityID, Int yield) { return yield == 0 ? 11 : 0; };
    Check(s.GetTileYields() == 512 && s.GetBuildingYields() == 768, "worked tile and owned building");
    Check(s.GetPopulationYields() == 2 * (128 + 76), "population science and culture truncated per city");
    Check(s.GetOutgoingTradeRouteYields() == 11 && s.GetDistrictYields() == 6 * 256 &&
          GetYieldFromDistricts(b.yields, 0) == 6 * 256, "route and district components");
    Check(s.GetYield(-1, false) == 0 && s.GetYield(0, false) == 2571 && s.GetYield(0, true) == 0,
          "sum both cities before the first snapshot");
    s.DoTurnActivate();
    b.yields.effects[0].change = 1;
    Check(s.GetYield(0, true) == 2571 && s.GetYield(0, false) == 2827, "snapshot independent of live yields");
    bool rejected = false;
    try { (void)s.GetYield(-1, true); } catch (const std::out_of_range&) { rejected = true; }
    Check(rejected && s.GetYield(0, true) == 2571, "cached path checks its index first");
    a.queue.entries = {{{ProductionKind::unit, 7}, 1}};
    b.queue.entries = {{{ProductionKind::building, 7}}, {{ProductionKind::unit, 7}}};
    Check(s.GetNumUnitsOfType(7, 2, false, true) == 1 && s.GetNumUnitsOfType(7, 2, true, false) == 0,
          "only the current production unit counts regardless of formation");
}

void TestPlots() {
    Fixture f;
    auto& s = f.stats;
    Town town;
    auto& map = town.rules;
    auto& plots = map.plots;
    town.defs.features = {{42, true}};
    plot_yield::DistrictState district{1};
    for (Int i = 0; i < 8; ++i) plots[i].owner = 1;
    plots[0].district = &district;
    plots[0].improvement = 7;
    plots[1].terrain = 14;
    plots[2].feature = 0;
    plots[3].improvement = 7;
    plots[3].pillaged = true;
    plots[4].improvement = 10;
    plots[5].improvement = 7;
    plots[8].improvement = 7;
    Check(IsMountain(plots[1]) && !IsMountain(plots[2]), "mountain terrain set");
    Check(s.GetNumOwnedTiles(map) == 8 && s.GetNumImprovedTiles(map, 10) == 1 &&
          s.GetNumImprovementsOfType(map, 7) == 2, "only improved tile count excludes districts and camps");
    const Int improvements[]{3, 4, 5};
    Check(s.GetNumUnpillagedImprovements(map, improvements) == 2, "player improvement list");
    std::vector<Int> checked;
    const auto coastal = s.GetNumOwnedCoastalLandTiles(map, [&](Int index, Int minimum) {
        Check(minimum == -1, "default coastal land minimum");
        checked.push_back(index);
        return index < 3;
    });
    Check(coastal == 3 && checked == std::vector<Int>{0, 1, 2, 3, 4, 5, 6, 7}, "query owned plots in order");
    const std::vector<Int> purchased[]{{0, 1, 2}, {3, 4, 5, 6, 7}};
    Check(s.CalculateImprovedTilePercentage(map, std::span{purchased}.first(1)) == 0 &&
          s.CalculateImprovedTilePercentage(map, purchased) == 59,
          "remove districts, mountains and wonders then truncate three fifths in Q8");
    const CityYields* cities[]{&town.yields};
    s.cities = cities;
    town.yields.happiness = Happiness::Ecstatic;
    score::CityView view[]{{town.city, town.buildings}};
    f.score.cities = view;
    Check(s.GetOverallHappiness() == 6 && s.GetNumBuildingsOfType(0) == 1,
          "city happiness index and building count");
}

void TestBestUnit() {
    Fixture f;
    auto& s = f.stats;
    f.techs.nodes = {{0}};
    f.culture.nodes = {{0}};
    UnitDefinition defs[]{{2, 3}, {2, 3}, {2, 3}, {2, 3}, {2, 3}, {2, 3}, {0}};
    defs[0].combat = defs[1].ranged = 14;
    defs[2].combat = 20;
    defs[2].tech = 0;
    defs[3].combat = 25;
    defs[3].civic = 0;
    defs[4].combat = 40;
    defs[4].must_purchase = true;
    defs[5].combat = 60;
    s.definitions = defs;
    s.Initialize(f.owner, false);
    std::vector<Int> checked;
    Training training{f.techs, f.culture, [&](Int type) {
        checked.push_back(type);
        return type != 5;
    }};
    Check(s.GetBestUnitOfDomain(2, training) == 1 && checked == std::vector<Int>{0, 1, 2, 3, 4, 5, 6},
          "last equal strength wins, trainability checked first");
    Check(s.GetBestUnitOfPromotionClass(3, training) == 1 &&
          s.GetBestUnitOfPromotionClass(-1, training) == -1 && s.GetBestUnitOfDomain(0, training) == 6,
          "missing promotion reference, zero strength still eligible");
    f.owner.techs.acquired = {true};
    Check(s.GetBestUnitOfPromotionClass(3, training) == 2, "newly researched technology");
    f.owner.culture.acquired = {true};
    Check(s.GetBestUnitOfDomain(2, training) == 3 && s.GetBestUnitOfDomain(1, training) == -1,
          "newly acquired civic and absent domain");
}

void TestProgress() {
    Fixture f;
    auto& s = f.stats;
    std::vector<Int> reports;
    s.science_changed = [&](Int id) {
        Check(id == 1, "science recipient");
        reports.push_back(s.GetScienceVictoryPoints());
    };
    s.ChangeScienceVictoryPoints(0);
    s.ChangeScienceVictoryPoints(385);
    s.ChangeScienceVictoryPointsPerTurn(-129);
    Check(s.GetScienceVictoryPointsPerTurn() == -129 && s.GetScienceVictoryPoints() == 385 &&
          reports == std::vector<Int>{385}, "zero and rate changes are silent");
    s.DoTurnActivate();
    Check(reports == std::vector<Int>{385, 256}, "negative progress dispatches after mutation");
    Check(s.GetScienceVictoryPointsTotalNeeded(51, Economic{150}) == 76 * 256 + 128,
          "speed scaling retains fixed-point fractions");
    s.history.science_q8 = std::numeric_limits<Int>::max();
    s.ChangeScienceVictoryPoints(1);
    Check(reports.back() == std::numeric_limits<Int>::min(), "signed low word retained");
    std::vector<std::tuple<Int, Int, bool, Int>> signals;
    s.diplomatic_changed = [&](Int id, Int delta, bool flag) {
        signals.emplace_back(id, delta, flag, s.GetDiplomaticVictoryPoints());
    };
    const auto first = initialization::MakeHash("one");
    const auto second = initialization::MakeHash("two");
    s.history.diplomatic_steps = {{first, {96}}, {first, {32}}};
    s.ChangeDiplomaticVictoryPoints() = 128;
    s.ChangeDiplomaticVictoryPointsBasedOnTooltip("one", 3);
    s.ChangeDiplomaticVictoryPointsBasedOnTooltip("two", -1);
    s.ChangeDiplomaticVictoryPointsBasedOnTooltip("one", -2);
    s.ChangeDiplomaticVictoryPointsBasedOnTooltip("one", 0);
    s.SendDiploVPSignal(4, true);
    Check(signals == decltype(signals){{1, 3, false, 896}, {1, -1, false, 640}, {1, -2, false, 128},
                                       {1, 0, false, 128}, {1, 4, true, 128}}, "diplomatic signal order");
    Check(s.GetDiplomaticVictoryPoints() == f.congress.victory_points_q8 &&
          s.history.diplomatic_steps.size() == 2 && s.history.diplomatic_steps[0].source == second &&
          s.history.diplomatic_steps[1].source == first && s.history.diplomatic_steps[1].points.Value() == 384,
          "remove all matching sources then append the replacement");
}

void TestKnowledge() {
    Fixture f;
    auto& s = f.stats;
    Check(!s.GetPlayer() && !s.GetNumCivicsCulturevated(f.culture) && !s.GetNumTechsResearched() &&
          !s.GetNumCivicsCulturevatedPerEra(f.culture, 0) && !s.GetNumTechnologiesResearchedPerEra(f.techs, 0),
          "no owner");
    s.Initialize(f.owner, false);
    f.culture.definitions = {{10}, {10}, {10}};
    f.culture.nodes = {{0}, {1, false}, {2}};
    f.culture.eras = {{3, {1, 2}}, {1, {0, 2}}, {2, {}}};
    f.owner.culture.acquired = {true, true, true};
    f.owner.culture.repeated = 5;
    f.techs.nodes = {{0}, {1}, {2, false}};
    f.techs.eras = {{2, {1, 2}}, {0, {0, 0}}, {1, {}}};
    f.owner.techs.acquired = {true, false, true};
    f.owner.techs.repeated = 3;
    Check(s.GetNumCivicsCulturevated(f.culture) == 2 && s.GetNumCivicsCompleted(f.culture) == 2 &&
          s.GetNumTechsResearched() == 2, "base managers exclude repeats");
    Check(s.GetNumCivicsCulturevatedPerEra(f.culture, 0) == 1 &&
          s.GetNumCivicsCulturevatedPerEra(f.culture, 1) == 2 &&
          s.GetNumCivicsCulturevatedPerEra(f.culture, -1) == 0, "era references and active civics");
    Check(s.GetNumTechnologiesResearchedPerEra(f.techs, 0) == 0 &&
          s.GetNumTechnologiesResearchedPerEra(f.techs, 1) == 2 &&
          s.GetNumTechnologiesResearchedPerEra(f.techs, 2) == 0 &&
          s.GetNumTechnologiesResearchedPerEra(f.techs, 3) == 0, "repeated references and absent era");
}

void TestTraining() {
    Fixture f;
    auto& s = f.stats;
    UnitDefinition defs[]{{2}, {1}, {2, 1, true}, {0, 3, false, false}, {0, 3, false, true}};
    s.definitions = defs;
    s.Initialize(f.owner, false);
    Check(s.IsUnitAffectMaxStrengthStats(0) && !s.IsUnitAffectMaxStrengthStats(1) &&
          !s.IsUnitAffectMaxStrengthStats(2) && !s.IsUnitAffectMaxStrengthStats(3) &&
          s.IsUnitAffectMaxStrengthStats(4) && !s.IsUnitAffectMaxStrengthStats(-1) &&
          !s.IsUnitAffectMaxStrengthStats(5), "air, exclusion, missing and explicit formation flags");
    combat::MeleeUnit melee{};
    melee.combat = 20;
    melee.era = combat::Era{2, 1};
    melee.strength_per_era = 2;
    melee.formation = Formation::corps;
    melee.formation_adjustment = 3;
    Unit unit{melee, 0, 2, 12, 18, 2, -4};
    Check(unit.GetRangedCombat() == 31 && unit.GetBombardCombat() == 32,
          "ranged adds owner adjustment, bombard ignores it and negative modifiers");
    s.UnitConstructed(unit);
    Check(s.GetMaxMeleeStrengthTrained() == 37 && s.GetMaxRangedStrengthTrained(35) == 35 &&
          f.owner.max_ranged == 31 && s.GetMaxBombardStrengthTrained() == 32, "trained values and ranged floor");
    melee.formation = Formation::army;
    unit.ranged_modifier = -8;
    unit.bombard_modifier = 2;
    Check(unit.GetRangedCombat() == 36 && unit.GetBombardCombat() == 41, "army and positive bombard modifier");
    s.UnitUpgraded(unit);
    Check(s.GetNumUnitsConstructed(0) == 1 && s.GetMaxMeleeStrengthTrained() == 44 &&
          s.GetMaxRangedStrengthTrained(10) == 36 && s.GetMaxBombardStrengthTrained() == 41,
          "upgrade raises maxima without adding a construction");
    s.UpdateMaxBombardStrengthTrained(40);
    s.UnitConstructed({melee, 1, 1, 100, 100});
    s.UnitUpgraded({melee, 2, 2, 150, 150});
    Check(s.GetNumUnitsConstructed(1) == 1 && s.GetMaxBombardStrengthTrained() == 41 &&
          s.GetMaxRangedStrengthTrained(0) == 36, "excluded types still count on construction");
    unit.ranged = unit.bombard = unit.bombard_modifier = 0;
    Check(unit.GetRangedCombat() == 0 && unit.GetBombardCombat() == 0, "no formation or era bonus at zero");
    s.IncrementNumUnitsConstructed(0);
    s.IncrementNumUnitsConstructed(-1);
    s.IncrementNumUnitsConstructed(5);
    Check(s.GetNumUnitsConstructed(0) == 2 && !s.GetNumUnitsConstructed(-1) &&
          !s.GetNumUnitsConstructed(5), "definition and vector bounds");
}

void TestUnits() {
    Fixture f;
    auto& s = f.stats;
    UnitDefinition defs[]{{2, 3}, {0, 3}, {2}};
    s.definitions = defs;
    combat::MeleeUnit corps{}, army{}, dying{}, civilian{};
    corps.combat = 1;
    corps.formation = Formation::corps;
    army.formation = Formation::army;
    dying = corps;
    dying.delayed_death = true;
    Unit units[]{{corps, 0, 2}, {army, 0, 2, 0, 5}, {dying, 0, 2}, {corps, 1, 0},
                 {army, 1, 0, 6}, {civilian, 2, 2}, {civilian, 2, 2}, {civilian, 2, 2}};
    units[2].spread_charges = 4;
    units[5].spread_charges = units[5].heal_charges = 1;
    units[6].heal_charges = 2;
    units[6].levied = units[7].no_formation = true;
    s.units = units;
    Check(s.GetNumCombatUnits() == 4 && s.GetNumLandUnits() == 2 && s.GetNumNavalUnits() == 2,
          "skip delayed deaths and civilians but count bombard");
    Check(s.GetNumCorps() == 1 && s.GetNumArmy() == 1 && s.GetNumFleet() == 1 && s.GetNumArmada() == 1,
          "domain and formation both required");
    Check(s.GetNumReligiousUnits(false) == 1 && s.GetNumReligiousUnits(true) == 2,
          "charges, optional healing and no double count");
    Check(s.GetNumUnitsOfType(2, 0, false, false) == 2 && s.GetNumUnitsOfType(2, 0, true, false) == 3 &&
          s.GetNumUnitsOfType(2, -1, true, false) == 1 && s.GetNumUnitsOfType(0, 1, true, false) == 1,
          "standard accepts absent formations, levies optional, delayed deaths excluded");
    Check(s.GetNumUnitsOfPromotionClass(3) == 4 && s.GetNumUnitsOfPromotionClass(-1) == 0,
          "absent promotion reference never matches");
}

void TestHistory() {
    Fixture f;
    auto& s = f.stats;
    s.OnCityTransferred(1, 2, 0);
    s.OnCityTransferred(0, 2, 0xd3fb88ac);
    s.OnCityTransferred(1, 1, 0xd3fb88ac);
    s.OnCityTransferred(1, 2, 0xd3fb88ac);
    s.OnCityTransferred(2, 1, 0xd3fb88ac);
    Check(s.GetNumCitiesRevolted() == 2 && s.GetNumCitiesAnnexed() == 1 &&
          !s.GetTotalCitiesLostToDisloyalty() && !s.GetTotalCitiesGainedFromDisloyalty(),
          "transfer reason, owner precedence and independent totals");
    s.history.lost_disloyalty = 3;
    s.history.gained_disloyalty = 4;
    s.history.alliances = 5;
    s.history.emergency_alliances = 6;
    s.history.governors = 7;
    s.history.assignments = 8;
    Check(s.GetTotalCitiesLostToDisloyalty() == 3 && s.GetTotalCitiesGainedFromDisloyalty() == 4 &&
          s.GetTotalNumberOfAlliancesFormed() == 5 && s.GetTotalNumberOfEmergencyAlliancesFormed() == 6 &&
          s.GetTotalGovernorsAppointed() == 7 && s.GetTotalGovernorAssignments() == 8,
          "read independent historical counters");
    s.ChangeBarbariansKilled(4);
    s.ChangeBarbarianCampsCleared(2);
    s.ChangeNumPillagedTiles(5);
    s.ChangeGoldSpentLevying(50);
    s.ChangeGoldSpentLevying(-60);
    s.ChangeEmergenciesJoined(6);
    Check(s.GetBarbariansKilled() == 4 && s.GetBarbarianCampsCleared() == 2 &&
          f.score.GetNumtTilesPillaged() == 5 && s.GetGoldSpentLevying() == -10 &&
          s.GetEmergenciesJoined() == 6, "signed changes and shared pillage score");
    std::vector<Int> signals;
    s.city_hits_changed = [&](Int owner, Int hits) {
        Check(owner == 1 && hits == s.GetWMDCityHits(), "updated hit count dispatched");
        signals.push_back(hits);
    };
    s.ChangeWMDCityHits(3);
    s.ChangeWMDCityHits(0);
    s.ChangeWMDCityHits(-1);
    Check(signals == std::vector<Int>{3, 3, 2}, "hit signal includes zero delta");
    s.AddWonderLostPlot(15);
    s.AddWonderLostPlot(15);
    Check(s.IsWonderLostPlot(15) && !s.IsWonderLostPlot(16) && s.lost_plots.size() == 2,
          "plot history appends duplicates");
}

void TestObservations() {
    Fixture f;
    auto& s = f.stats;
    f.congress.met = {1, 63};
    combat::MeleeUnit unit{};
    for (Int id : {1, 2, 63}) {
        unit.owner = id;
        s.OnPlayerRemovedPlotFeature(id, 99);
        s.OnNationalParkConstructed(id, {0, 1});
        s.OnPlayerPlacedFeature(id, 8);
        s.OnPlayerPlacedForest(id, 7, 8);
        s.OnPlayerPlacedForest(id, 8, 8);
        s.OnPlayerBuiltWMD(id, 3);
        s.OnPlayerBuiltWMD(id, -1);
        s.OnPlayerClearedBanditCamp(-1, unit, -1);
        s.OnPlayerClearedBanditCamp(1, unit, 2);
        s.OnPlayerClearedBanditCamp(2, unit, 2);
        const auto n = id == 63 ? 1 : 0;
        Check(s.GetMetOtherPlayerPlotFeatureRemovedCount(id) == n &&
              s.GetMetOtherPlayerParkConstructedCount(id) == n &&
              s.GetMetOtherPlayerPlacedForestCount(id) == n &&
              s.GetOtherPlayerKnownWMDCount(id) == 2 * n &&
              s.GetMetOtherPlayerClearedBanditCampCount(id) == n, "self, unmet and met event filters");
    }
    s.ChangeMetCityStateWarCounts(2, 4);
    s.ChangeMetCityStateWarCounts(2, -1);
    s.ChangePlayerRevived(2, true);
    s.ChangePlayerRevived(2, true);
    Check(s.GetMetCityStateWarCounts(2) == 3 && s.GetHasRevivedPlayer(2), "direct counters bypass met filter");
    s.ChangePlayerRevived(2, false);
    Check(!s.GetHasRevivedPlayer(2), "revival is assigned");
}

void TestDisasters() {
    Fixture f;
    auto& s = f.stats;
    const Damage rows[]{{50, 51, 52, 53}, {1, 2, 3, 4}};
    s.scratch = true;
    s.OnRandomEventDamage(0x949223ba, {});
    s.scratch = false;
    s.ever_alive = false;
    s.OnRandomEventDamage(0x949223ba, {});
    s.ever_alive = true;
    s.OnRandomEventDamage({}, {});
    s.OnRandomEventDamage(0, {});
    for (Int i = 0; i < 4; ++i) {
        if (i == 0) s.OnRandomEventDamage(0x949223ba, rows);
        if (i < 2) s.OnRandomEventDamage(0x4916dab4, rows);
        if (i < 3) s.OnRandomEventDamage(0xf927ed0a, rows);
        s.OnRandomEventDamage(0x31fbdf53, rows);
    }
    Check(s.GetFertilityAddedByDroughts() == 1 && s.GetPopulationLostByDroughts() == 2 &&
          s.GetTilesDamagedByDroughts() == 3 && s.GetUnitsKilledByDroughts() == 4, "drought");
    Check(s.GetFertilityAddedByFloods() == 2 && s.GetPopulationLostByFloods() == 4 &&
          s.GetTilesDamagedByFloods() == 6 && s.GetUnitsKilledByFloods() == 8, "flood");
    Check(s.GetFertilityAddedByStorms() == 3 && s.GetPopulationLostByStorms() == 6 &&
          s.GetTilesDamagedByStorms() == 9 && s.GetUnitsKilledByStorms() == 12, "storm");
    Check(s.GetFertilityAddedByVolcanos() == 4 && s.GetPopulationLostByVolcanos() == 8 &&
          s.GetTilesDamagedByVolcanos() == 12 && s.GetUnitsKilledByVolcanos() == 16, "volcano");
}

void TestLifecycle() {
    Fixture f;
    auto fresh = Stats::Construct(f.owner, f.congress);
    Check(fresh.GetPlayer() == &f.owner && &fresh.treasury == &f.owner.treasury &&
          &fresh.congress == &f.congress && !fresh.history.military && !fresh.history.science_q8 &&
          fresh.constructed.empty() && fresh.projects.counts.empty() && fresh.lost_plots.empty() &&
          fresh.yields_q8.empty() && !fresh.subscription, "stats retain owner before allocating caches");
    auto& s = f.stats;
    UnitDefinition defs[2]{};
    s.definitions = defs;
    s.project_count = 3;
    s.yield_count = 1;
    s.history.current_favor = 10;
    s.ChangePlayerRevived(63, true);
    std::vector<std::pair<Signal, bool>> signals;
    s.subscription = [&](Signal signal, bool subscribe) {
        Check(s.GetPlayer() == &f.owner, "owner bound before subscriptions");
        if (subscribe) Check(!s.GetHasRevivedPlayer(63) && s.history.current_favor == 10,
                             "observations cleared before subscription, reset after");
        signals.emplace_back(signal, subscribe);
    };
    s.Initialize(f.owner, false);
    Check(s.history.current_favor == 0 && s.constructed.size() == 2 &&
          s.projects.counts.size() == 3 && s.yields_q8.size() == 1, "definition sizes after initialization");
    s.Uninitialize();
    Check(signals == decltype(signals){{Signal::transfer, true}, {Signal::damage, true},
          {Signal::transfer, false}, {Signal::damage, false}}, "subscription order");
    signals.clear();
    s.history.current_favor = 10;
    s.Initialize(f.owner, true);
    Check(s.scratch && signals == decltype(signals){{Signal::transfer, true}}, "scratch skips damage subscription");
    s.IncrementNumUnitsConstructed(1);
    s.projects.ProjectAdvanced(2);
    s.yields_q8[0] = 60;
    s.ChangeScienceVictoryPoints(3);
    s.ChangeDiplomaticVictoryPoints() = 18;
    s.ChangeNumPillagedTiles(2);
    s.ChangePlayerRevived(63, true);
    s.AddWonderLostPlot(6);
    f.owner.max_melee = f.owner.max_ranged = 22;
    f.congress.favor = 19;
    s.Reset();
    Check(s.GetPlayer() == &f.owner && s.GetNumUnitsConstructed(1) == 0 &&
          !s.projects.GetNumProjectsAdvanced(2) && !s.GetYield(0, true) && !s.GetScienceVictoryPoints() &&
          !s.GetDiplomaticVictoryPoints() && !s.GetHasRevivedPlayer(63) && !s.IsWonderLostPlot(6) &&
          !f.score.GetNumtTilesPillaged() && !f.owner.max_melee && !f.owner.max_ranged &&
          f.congress.favor == 19, "reset preserves unrelated state and owner");
}
} // namespace

int main() {
    try {
        TestDistrictCapacity();
        TestThemedBuildings();
        TestGameStats();
        TestActivation();
        TestYields();
        TestPlots();
        TestBestUnit();
        TestProgress();
        TestKnowledge();
        TestTraining();
        TestUnits();
        TestHistory();
        TestObservations();
        TestDisasters();
        TestLifecycle();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Player::Stats
// XP2 test 0x2b7f0e0
void test_0x2b7f0e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b7f0e0";
}
// XP2 test 0x2b80640
void test_0x2b80640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b80640";
}
// XP2 test 0x2b82050
void test_0x2b82050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b82050";
}
// XP2 test 0x2b828b0
void test_0x2b828b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b828b0";
}
// XP2 test 0x2b839e0
void test_0x2b839e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b839e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerScienceVPPerTurn
// XP2 test 0x2437fe0
void test_0x2437fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437fe0";
}
// XP2 test 0x2604150
void test_0x2604150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2604150";
}
// XP2 test 0x23d4c60
void test_0x23d4c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d4c60";
}
// XP2 test 0x23d4c70
void test_0x23d4c70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d4c70";
}
#endif // XP2 scaffold
